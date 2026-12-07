// Linux pipe interface. Only the trusted supervisor opens the database and config.
#include "host.h"
#include <charconv>
#include <optional>

#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>

namespace {
using namespace host;

struct Config {
    unsigned rules{};
    bool fieldTargets{};
    std::array<uint32_t, SEED_COUNT> seed{};
    std::array<std::vector<uint32_t>, 2> main, extra, pool;
    std::array<unsigned, 2> lp{}, opening{}, draw{};
};

Config config(std::istream& in) {
    Config c;
    std::string version, trailing;
    require(bool(in >> version >> c.rules) && (version == "host-v1" || version == "host-v1.2") &&
            c.rules == (MASTER_RULE_2020 << 16), "CONFIG");
    c.fieldTargets = version == "host-v1.2";
    for (auto& word : c.seed)
        require(bool(in >> word), "CONFIG");
    for (unsigned seat = 0; seat < 2; ++seat) {
        require(bool(in >> c.lp[seat] >> c.opening[seat] >> c.draw[seat]) &&
                c.lp[seat] > 0 && c.lp[seat] <= 100000 && c.draw[seat] <= 60, "CONFIG");
        for (auto* zone : {&c.main[seat], &c.extra[seat]}) {
            unsigned count;
            require(bool(in >> count) && count <= (zone == &c.main[seat] ? 60u : 15u), "CONFIG");
            zone->resize(count);
            for (auto& code : *zone) {
                require(bool(in >> code) && code > 0, "CONFIG");
                require(!isSheepToken(code), "CONFIG generated token in initial deck");
                c.pool[seat].push_back(code);
            }
        }
        require(c.opening[seat] <= c.main[seat].size(), "CONFIG");
    }
    require(!(in >> trailing), "CONFIG");
    return c;
}

Observation project(intptr_t duel, unsigned viewer, const std::array<unsigned, 2>& lp) {
    Observation obs;
    obs.life = lp;
    for (uint8_t seat = 0; seat < 2; ++seat) {
        obs.deckCounts[seat] = query_field_count(duel, seat, LOCATION_DECK);
        obs.handCounts[seat] = query_field_count(duel, seat, LOCATION_HAND);
        for (unsigned zone : {LOCATION_HAND, LOCATION_MZONE, LOCATION_SZONE, LOCATION_GRAVE, LOCATION_REMOVED}) {
            if (zone == LOCATION_HAND && seat != viewer)
                continue;
            unsigned count = query_field_count(duel, seat, zone);
            if (zone == LOCATION_MZONE) count = monsterSlots;
            if (zone == LOCATION_SZONE) count = spellSlots;
            for (unsigned slot = 0; slot < count; ++slot) {
                // Only three fixed-width scalar fields plus the two-word header can be written.
                std::array<byte, 20> bytes{};
                constexpr auto flags = QUERY_CODE | QUERY_POSITION | QUERY_ATTACK;
                int size = query_card(duel, seat, zone, slot, flags, bytes.data(), 0);
                if (size == LEN_EMPTY) continue;
                require(size == 20, "QUERY");
                Reader r(bytes.data(), size);
                require(r.u32() == 20 && r.u32() == flags, "QUERY");
                auto code = r.u32();
                uint32_t location = r.u32();
                auto position = static_cast<uint8_t>(location >> 24);
                auto attack = r.u32();
                const bool visible = seat == viewer || zone == LOCATION_GRAVE || (position & POS_FACEUP);
                obs.cards.push_back({seat, uint8_t(zone), uint8_t(slot), position,
                                     visible ? code : 0, visible && zone == LOCATION_MZONE ? attack : 0});
            }
        }
    }
    return obs;
}

bool matchesLocation(const VisibleCard& card, uint32_t location) {
    return card.player == (location & 0xff) &&
           card.zone == ((location >> 8) & 0xff) &&
           card.slot == ((location >> 16) & 0xff);
}

void prompt(std::ostream& out, unsigned token, const Event& e, const Observation& obs,
            bool fieldTargets) {
    writeObservation(out, e.player, obs);
    if (e.kind == MSG_SELECT_TRIBUTE || e.kind == MSG_SELECT_BATTLECMD)
        for (unsigned group = 0; group < 6; ++group)
            for (unsigned i = 0; i < e.choices[group].size(); ++i)
                out << "constraint " << token << ' ' << group << ' ' << i << ' '
                    << unsigned(e.choices[group][i].parameter) << '\n';
    if (fieldTargets && (e.kind == MSG_SELECT_CARD || e.kind == MSG_SELECT_TRIBUTE)) {
        const auto& candidates = e.choices[0];
        for (size_t index = 0; index < candidates.size(); ++index) {
            // Only associate candidates with monster slots present in this seat's view.
            // A face-down slot is public, even when the occupying card's code is private.
            for (const auto& card : obs.cards) {
                if (card.zone == LOCATION_MZONE && matchesLocation(card, candidates[index].location)) {
                    out << "target " << token << ' ' << index << ' ' << unsigned(card.player)
                        << ' ' << unsigned(card.zone) << ' ' << unsigned(card.slot) << '\n';
                    break;
                }
            }
        }
    }
    out << "prompt " << token << ' ' << unsigned(e.player) << ' ' << unsigned(e.kind)
        << ' ' << unsigned(e.minimum) << ' ' << unsigned(e.maximum) << ' ' << e.cancelable
        << ' ' << (e.kind == MSG_SELECT_POSITION ? 0 : e.value);
    for (unsigned group = 0; group < 6; ++group) {
        unsigned index = 0;
        for (const auto& candidate : e.choices[group]) {
            // Resolve identity only from the seat projection. Hidden choices retain opaque indexes.
            uint32_t identity = 0;
            for (const auto& card : obs.cards) {
                if (matchesLocation(card, candidate.location) && card.code == candidate.code)
                    identity = card.code;
            }
            // A deck-search selection authorizes these candidates for the choosing seat only.
            if (e.kind == MSG_SELECT_CARD && (candidate.location & 0xff) == e.player &&
                ((candidate.location >> 8) & 0xff) == LOCATION_DECK)
                identity = candidate.code;
            out << " [" << group << ',' << index++ << ',' << identity << ',' << candidate.forced << ']';
        }
    }
    out << std::endl;
}

Response parse(std::istream& in, unsigned token, const Event& e, std::ostream* history) {
    char line[1200];
    require(bool(in.getline(line, sizeof line)), "INPUT");
    std::istringstream fields(line);
    unsigned id, seat, kind;
    std::string type, payload, trailing;
    require(bool(fields >> id >> seat >> kind >> type >> payload) && !(fields >> trailing), "FORMAT");
    require(id == token && seat == e.player && kind == e.kind, "ASSOCIATION");
    Response response;
    if (type == "int") {
        auto end = payload.data() + payload.size();
        auto parsed = std::from_chars(payload.data(), end, response.integer);
        require(parsed.ec == std::errc{} && parsed.ptr == end, "FORMAT");
        require(e.kind != MSG_SELECT_PLACE &&
                ((e.kind != MSG_SELECT_CARD && e.kind != MSG_SELECT_TRIBUTE) || (e.cancelable && response.integer == -1)), "TYPE");
    } else {
        require(type == "bytes" && !payload.empty() && payload.size() % 2 == 0 &&
                payload.size() <= 2 * SIZE_RETURN_VALUE, "FORMAT");
        for (size_t i = 0; i < payload.size(); i += 2) {
            uint8_t value;
            const char* begin = payload.data() + i;
            auto parsed = std::from_chars(begin, begin + 2, value, 16);
            require(parsed.ec == std::errc{} && parsed.ptr == begin + 2, "FORMAT");
            response.bytes.push_back(value);
        }
        const auto& b = response.bytes;
        if (e.kind == MSG_SELECT_CARD || e.kind == MSG_SELECT_TRIBUTE) {
            require(b.size() == size_t(b[0]) + 1, "SHAPE");
        } else {
            require(e.kind == MSG_SELECT_PLACE && b.size() == 3u * std::max(1u,unsigned(e.minimum)), "SHAPE");
            for (size_t i = 0; i < b.size(); i += 3)
                require(b[i] < 2 && ((e.minimum == 0 && b[i+1] == 0) || b[i+1] == LOCATION_MZONE || b[i+1] == LOCATION_SZONE) &&
                        b[i+2] < 8, "SHAPE");
        }
    }
    if (history) {
        *history << line << std::endl;
        require(bool(*history), "JOURNAL");
    }
    return response;
}

void execute(Config& c, Inputs& inputs, std::array<std::istream*,2> in,
             std::array<std::ostream*,2> out, std::ostream* diagnostic, std::array<std::ofstream,2>& history) {
    Duel duel(inputs, c.seed);
    for (uint8_t seat = 0; seat < 2; ++seat) {
        set_player_info(duel.handle, seat, c.lp[seat], c.opening[seat], c.draw[seat]);
        for (auto zone : {LOCATION_DECK, LOCATION_EXTRA}) {
            const auto& cards = zone == LOCATION_DECK ? c.main[seat] : c.extra[seat];
            for (auto it = cards.rbegin(); it != cards.rend(); ++it)
                new_card(duel.handle, *it, seat, seat, zone, SEQ_DECKTOP, POS_FACEDOWN_DEFENSE);
        }
    }
    start_duel(duel.handle, c.rules);
    unsigned token = 0;
    std::optional<Event> current;
    bool confirmationPending = false;
    for (unsigned tick = 0; tick < 10000; ++tick) {
        auto status = process(duel.handle);
        require(!inputs.diagnostic[0], "ENGINE");
        size_t len = status & PROCESSOR_BUFFER_LEN;
        require(len <= 65536, "CAPACITY");
        Bytes bytes(len);
        if (len) require(get_message(duel.handle, bytes.data()) == int(len), "ENGINE");
        if (diagnostic && len) {
            for (auto b : bytes) *diagnostic << std::hex << std::setw(2) << std::setfill('0') << unsigned(b);
            *diagnostic << '\n';
            require(bool(*diagnostic), "DIAGNOSTIC");
        }
        std::vector<Event> events;
        try { events = protocol::decode(bytes); }
        catch (const std::runtime_error&) { throw std::runtime_error("PROTOCOL"); }
        bool waiting = false;
        for (const auto& e : events) {
            if (e.kind == MSG_WIN) {
                for (unsigned seat=0; seat<2; ++seat) {
                    writeObservation(*out[seat], seat, project(duel.handle,seat,c.lp));
                    *out[seat] << "win " << unsigned(e.player) << ' ' << e.value << std::endl;
                }
                return;
            }
            if (e.kind == MSG_DAMAGE)
                c.lp[e.player] -= std::min(c.lp[e.player], e.value);
            if (e.kind == MSG_DAMAGE || e.kind == MSG_NEW_TURN || e.kind == MSG_NEW_PHASE)
                for (auto* channel : out)
                    *channel << "event " << unsigned(e.kind) << ' ' << unsigned(e.player) << ' ' << e.value << std::endl;
            if (e.kind == MSG_CONFIRM_CARDS) {
                confirmationPending = true;
                for (const auto& card : e.choices[0])
                    *out[e.player] << "reveal " << card.code << std::endl;
            }
            if (e.kind == MSG_RETRY || protocol::is_prompt(e.kind)) {
                require(!waiting, "PROTOCOL");
                waiting = true;
                if (e.kind == MSG_RETRY) {
                    require(current.has_value(), "PROTOCOL");
                    *out[current->player] << "rejected " << token << std::endl;
                } else current = e;
            }
        }
        auto flags = status & PROCESSOR_FLAG;
        if (confirmationPending && !waiting && flags == PROCESSOR_WAITING) {
            confirmationPending = false;
            continue;
        }
        require(flags == (waiting ? PROCESSOR_WAITING : PROCESSOR_NONE), "PROTOCOL");
        if (waiting) {
            const auto& e = *current;
            prompt(*out[e.player], ++token, e, project(duel.handle,e.player,c.lp), c.fieldTargets);
            send(duel.handle, parse(*in[e.player], token, e, diagnostic ? &history[e.player] : nullptr));
        }
    }
    throw std::runtime_error("LIMIT");
}
}

int main(int argc, char** argv) {
    // stdin/stdout belong to seat zero. The supervisor passes separate pipes for seat one.
    try {
        if (argc == 2 && std::string(argv[1]) == "--interface-version") {
            std::cout << "native-worker/1.1\n";
            return 0;
        }
        if (argc == 2 && std::string(argv[1]) == "--interface-versions") {
            std::cout << "native-worker/1.1 native-worker/1.2\n";
            return 0;
        }
        require(argc == 6 || argc == 7, "CONFIG");
        std::ifstream profile(argv[3]), seat1in(argv[4]);
        std::ofstream seat1out(argv[5]);
        require(profile && seat1in && seat1out, "CHANNEL");
        auto c = config(profile);
        std::ostringstream report;
        auto inputs = loadInputs(argv[1],argv[2],report,c.pool);
        std::ofstream diagnostic;
        std::array<std::ofstream,2> history;
        if (argc == 7) {
            require(::mkdir(argv[6], 0700) == 0, "DIAGNOSTIC");
            fs::path directory(argv[6]);
            for (unsigned seat = 0; seat < 2; ++seat) {
                history[seat].open(directory / ("seat" + std::to_string(seat) + ".responses"));
                require(bool(history[seat]), "JOURNAL");
            }
            diagnostic.open(directory / "raw.hex");
            require(bool(diagnostic), "DIAGNOSTIC");
        }
        alarm(60);
        execute(c,inputs,{&std::cin,&seat1in},{&std::cout,&seat1out},argc == 7 ? &diagnostic : nullptr, history);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "worker-error " << e.what() << '\n';
        return 2;
    }
}
