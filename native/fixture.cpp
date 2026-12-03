#include "protocol.h"

#include "card_data.h"
#include "ocgapi.h"
#include <sqlite3.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

namespace {

using protocol::Bytes;
using protocol::Reader;
using protocol::Event;
namespace fs = std::filesystem;

constexpr uint32_t gargoyle = 15303296;
constexpr uint32_t axe = 40619825;
constexpr uint32_t ookazi = 19523799;
constexpr uint32_t sparks = 76103675;
constexpr uint32_t darkMagician = 46986414;
constexpr uint32_t blueEyes = 89631139;
constexpr uint32_t summonedSkull = 70781052;
const std::array<std::vector<uint32_t>, 2> decks{{
    {gargoyle, axe, ookazi, sparks, darkMagician},
    {blueEyes, summonedSkull},
}};
constexpr std::array<uint32_t, SEED_COUNT> seeds{1, 2, 3, 4, 5, 6, 7, 8};
constexpr uint32_t options = MASTER_RULE_2020 << 16;
constexpr size_t monsterSlots = 7;
constexpr size_t spellSlots = 8;

void require(bool condition, const std::string& message) {
    if (!condition)
        throw std::runtime_error(message);
}

struct Inputs {
    std::map<uint32_t, card_data> cards;
    std::map<std::string, Bytes, std::less<>> scripts;
    std::array<char, 256> diagnostic{};
};

Inputs* active = nullptr;

uint32_t cardReader(uint32_t code, card_data* output) {
    const auto found = active->cards.find(code);
    if (found != active->cards.end()) {
        *output = found->second;
    } else {
        output->clear();
        std::snprintf(active->diagnostic.data(), active->diagnostic.size(), "missing card %u", code);
    }
    return 0;
}

byte* scriptReader(const char* name, int* length) {
    const auto found = active->scripts.find(name);
    if (found == active->scripts.end()) {
        std::snprintf(active->diagnostic.data(), active->diagnostic.size(), "missing script %s", name);
        *length = 0;
        return nullptr;
    }
    *length = static_cast<int>(found->second.size());
    return found->second.data();
}

uint32_t messageHandler(intptr_t duel, uint32_t) {
    // Keep a missing-input diagnostic if Lua subsequently reports a missing function.
    if (!active->diagnostic[0])
        get_log_message(duel, active->diagnostic.data());
    return 0;
}

void loadScript(Inputs& inputs, const fs::path& root, const std::string& file) {
    const auto path = root / file;
    const auto size = fs::file_size(path);
    require(size > 0 && size < 1024 * 1024, "invalid Lua file size " + path.string());
    std::ifstream source(path, std::ios::binary);
    Bytes bytes(size);
    require(bool(source.read(reinterpret_cast<char*>(bytes.data()), bytes.size())),
            "cannot read " + path.string());
    inputs.scripts.emplace("./script/" + file, std::move(bytes));
}

Inputs loadInputs(const fs::path& database, const fs::path& scripts, std::ostream& report) {
    sqlite3* rawDb = nullptr;
    const int opened = sqlite3_open_v2(database.c_str(), &rawDb, SQLITE_OPEN_READONLY, nullptr);
    const std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(rawDb, sqlite3_close);
    require(opened == SQLITE_OK, "cannot open fixture database " + database.string());

    sqlite3_stmt* rawStatement = nullptr;
    const char* sql = "SELECT alias,setcode,type,level,attribute,race,atk,def "
                      "FROM datas WHERE id=?1";
    require(sqlite3_prepare_v2(db.get(), sql, -1, &rawStatement, nullptr) == SQLITE_OK,
            sqlite3_errmsg(db.get()));
    const std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> query(rawStatement, sqlite3_finalize);
    Inputs inputs;
    for (const auto* helper : {"constant.lua", "utility.lua", "procedure.lua"})
        loadScript(inputs, scripts, helper);
    for (const auto& deck : decks) {
        for (const auto code : deck) {
            if (inputs.cards.count(code))
                continue;
            require(sqlite3_reset(query.get()) == SQLITE_OK &&
                    sqlite3_bind_int64(query.get(), 1, code) == SQLITE_OK, "card query setup failed");
            require(sqlite3_step(query.get()) == SQLITE_ROW, "missing database row " + std::to_string(code));
            card_data data{};
            data.code = code;
            data.alias = sqlite3_column_int(query.get(), 0);
            require(data.alias == 0, "fixture expects original card codes");
            data.set_setcode(static_cast<uint64_t>(sqlite3_column_int64(query.get(), 1)));
            data.type = sqlite3_column_int(query.get(), 2);
            const auto level = static_cast<uint32_t>(sqlite3_column_int64(query.get(), 3));
            data.level = level & 0xff;
            data.lscale = (level >> 24) & 0xff;
            data.rscale = (level >> 16) & 0xff;
            data.attribute = sqlite3_column_int(query.get(), 4);
            data.race = sqlite3_column_int(query.get(), 5);
            data.attack = sqlite3_column_int(query.get(), 6);
            data.defense = sqlite3_column_int(query.get(), 7);
            require(!(data.type & TYPE_LINK), "fixture expects no Link monsters");
            if (!(data.type & TYPE_NORMAL) || (data.type & TYPE_PENDULUM)) {
                const auto name = "c" + std::to_string(code) + ".lua";
                loadScript(inputs, scripts, name);
                report << code << " script=" << name << '\n';
            } else {
                report << code << " script=normal-card-exemption\n";
            }
            inputs.cards.emplace(code, data);
        }
    }
    return inputs;
}

class Duel {
public:
    explicit Duel(Inputs& inputs) {
        require(active == nullptr, "only one active duel is supported");
        active = &inputs;
        set_card_reader(cardReader);
        set_script_reader(scriptReader);
        set_message_handler(messageHandler);
        auto seed = seeds;
        handle = create_duel_v2(seed.data());
    }

    ~Duel() {
        end_duel(handle);
        active = nullptr;
    }

    Duel(const Duel&) = delete;
    Duel& operator=(const Duel&) = delete;
    intptr_t handle{};
};

struct VisibleCard {
    uint8_t player{};
    uint8_t zone{};
    uint8_t slot{};
    uint8_t position{};
    uint32_t code{};
    uint32_t attack{};
};

struct Observation {
    std::array<uint8_t, 2> deckCounts{};
    std::array<uint8_t, 2> handCounts{};
    std::array<uint32_t, 2> life{};
    std::vector<VisibleCard> cards;
};

Observation observe(intptr_t duel, uint8_t viewer) {
    Observation result;
    // Rule 5 has seven monster and eight spell slots per side; chain count is one byte.
    std::array<byte, 4096> fieldBuffer{};
    const int fieldSize = query_field_info(duel, fieldBuffer.data());
    require(fieldSize > 0 && size_t(fieldSize) <= fieldBuffer.size(), "invalid field query length");
    Reader field(fieldBuffer.data(), fieldSize);
    require(field.u8() == MSG_RELOAD_FIELD && field.u8() == MASTER_RULE_2020, "invalid field query header");
    for (uint8_t player = 0; player < 2; ++player) {
        result.life[player] = field.u32();
        unsigned monsterCount = 0;
        unsigned spellCount = 0;
        for (const auto zone : {LOCATION_MZONE, LOCATION_SZONE}) {
            const size_t slots = zone == LOCATION_MZONE ? monsterSlots : spellSlots;
            for (uint8_t slot = 0; slot < slots; ++slot) {
                const auto occupied = field.u8();
                require(occupied <= 1, "invalid field occupancy");
                if (!occupied)
                    continue;
                const auto position = field.u8();
                require(position != 0, "occupied slot without position");
                if (zone == LOCATION_MZONE) {
                    field.skip(1); // overlay count
                    ++monsterCount;
                } else {
                    ++spellCount;
                }
                result.cards.push_back({player, static_cast<uint8_t>(zone), slot, position});
            }
        }
        result.deckCounts[player] = field.u8();
        result.handCounts[player] = field.u8();
        field.skip(4); // graveyard, banished, extra, face-up extra counts
        require(query_field_count(duel, player, LOCATION_MZONE) == int(monsterCount) &&
                query_field_count(duel, player, LOCATION_SZONE) == int(spellCount) &&
                query_field_count(duel, player, LOCATION_DECK) == result.deckCounts[player] &&
                query_field_count(duel, player, LOCATION_HAND) == result.handCounts[player],
                "field query and zone counts disagree");
    }
    field.skip(size_t(field.u8()) * 15);
    field.finish();

    // The engine only writes the requested fixed fields. Hidden cards are never queried here.
    const auto fillCard = [duel](VisibleCard& card) {
        const uint32_t flags = QUERY_CODE | QUERY_POSITION |
                               (card.zone == LOCATION_MZONE ? QUERY_ATTACK : 0);
        std::array<byte, 20> buffer{};
        const int size = query_card(duel, card.player, card.zone, card.slot, flags, buffer.data(), 0);
        require(size == (card.zone == LOCATION_MZONE ? 20 : 16), "invalid card query length");
        Reader info(buffer.data(), size);
        require(info.u32() == uint32_t(size) && info.u32() == flags, "invalid card query header");
        card.code = info.u32();
        const auto location = info.u32();
        require((location & 0xffffff) ==
                (uint32_t(card.player) | (uint32_t(card.zone) << 8) | (uint32_t(card.slot) << 16)),
                "card query location disagrees with requested slot");
        if (card.zone == LOCATION_MZONE)
            card.attack = info.u32();
        info.finish();
    };
    for (auto& card : result.cards)
        if (card.player == viewer || (card.position & POS_FACEUP))
            fillCard(card);
    for (uint8_t slot = 0; slot < result.handCounts[viewer]; ++slot) {
        VisibleCard card{viewer, LOCATION_HAND, slot};
        fillCard(card);
        result.cards.push_back(card);
    }
    return result;
}

bool contains(const Observation& observation, uint32_t code) {
    return std::any_of(observation.cards.begin(), observation.cards.end(),
                       [code](const auto& card) { return card.code == code; });
}

struct Response {
    int32_t integer{};
    Bytes bytes;
};

Response choose(const Event& prompt, const Observation& own) {
    switch (prompt.kind) {
    case MSG_SELECT_IDLECMD:
        // Pick the next available fixture action in order. Candidate indexes come from the prompt.
        require(prompt.player == 0, "unexpected idle player");
        for (const auto& action : {std::pair{4u, sparks}, {0u, gargoyle}, {5u, axe}, {5u, ookazi}}) {
            const auto& list = prompt.choices[action.first];
            if (!contains(own, action.second))
                continue;
            for (size_t index = 0; index < list.size(); ++index)
                if (list[index].code == action.second)
                    return {int32_t((index << 16) | action.first), {}};
        }
        throw std::runtime_error("fixture has no matching idle command");
    case MSG_SELECT_CARD:
        require(prompt.minimum == 1 && prompt.maximum == 1, "unexpected target selection range");
        for (size_t index = 0; index < prompt.choices[0].size(); ++index) {
            const auto& candidate = prompt.choices[0][index];
            if (candidate.code == gargoyle && (candidate.location & 0xffff) == (LOCATION_MZONE << 8)
                && contains(own, gargoyle))
                return {0, {1, static_cast<uint8_t>(index)}};
        }
        throw std::runtime_error("equip target is unavailable");
    case MSG_SELECT_PLACE:
        // A zero count permits canceling, but one legal placement is still accepted.
        require(prompt.minimum <= 1, "unexpected number of placements");
        for (const auto zone : {LOCATION_MZONE, LOCATION_SZONE}) {
            for (uint8_t slot = 0; slot < 5; ++slot) {
                const auto bit = slot + (zone == LOCATION_MZONE ? 0 : 8);
                if (!(prompt.value & (1u << bit)))
                    return {0, {prompt.player, static_cast<uint8_t>(zone), slot}};
            }
        }
        throw std::runtime_error("no available placement");
    case MSG_SELECT_POSITION:
        require((prompt.maximum & POS_FACEUP_ATTACK) != 0, "attack position unavailable");
        return {POS_FACEUP_ATTACK, {}};
    case MSG_SELECT_CHAIN:
        require(prompt.minimum == 0, "fixture encountered a mandatory chain response");
        return {-1, {}};
    default:
        throw std::runtime_error("fixture cannot answer prompt");
    }
}

std::string hex(const byte* bytes, size_t size) {
    std::ostringstream text;
    text << std::hex << std::setfill('0');
    for (size_t i = 0; i < size; ++i)
        text << std::setw(2) << unsigned(bytes[i]);
    return text.str();
}

std::string encode(const Event& prompt, const Response& response) {
    std::ostringstream record;
    record << unsigned(prompt.kind) << ' ' << unsigned(prompt.player) << ' ';
    if (response.bytes.empty())
        record << "int " << response.integer;
    else
        record << "bytes " << hex(response.bytes.data(), response.bytes.size());
    return record.str();
}

Response replayResponse(const Event& prompt, const Response& legal, std::istream& history) {
    std::string line;
    require(bool(std::getline(history, line)), "response history ended before the duel");
    // The single deterministic policy defines the supported legal response for this fixture.
    require(line == encode(prompt, legal), "response history does not match the live fixture prompt");
    std::istringstream record(line);
    unsigned kind = 0;
    unsigned player = 0;
    std::string type;
    record >> kind >> player >> type;
    Response response;
    if (type == "int") {
        record >> response.integer;
    } else {
        std::string payload;
        record >> payload;
        for (size_t i = 0; i < payload.size(); i += 2)
            response.bytes.push_back(static_cast<byte>(std::stoul(payload.substr(i, 2), nullptr, 16)));
    }
    return response;
}

void send(intptr_t duel, const Response& response) {
    if (response.bytes.empty()) {
        set_responsei(duel, response.integer);
    } else {
        std::array<byte, SIZE_RETURN_VALUE> padded{};
        require(response.bytes.size() <= padded.size(), "response exceeds engine buffer");
        std::copy(response.bytes.begin(), response.bytes.end(), padded.begin());
        set_responseb(duel, padded.data());
    }
}

void writeObservation(std::ostream& trace, uint8_t viewer, const Observation& obs) {
    trace << "view " << unsigned(viewer);
    for (size_t player = 0; player < 2; ++player)
        trace << " lp=" << obs.life[player] << " deck=" << unsigned(obs.deckCounts[player])
              << " hand=" << unsigned(obs.handCounts[player]);
    for (const auto& card : obs.cards)
        trace << " [" << unsigned(card.player) << ',' << unsigned(card.zone) << ','
              << unsigned(card.slot) << ',' << unsigned(card.position) << ','
              << card.code << ',' << card.attack << ']';
    trace << '\n';
}

struct Evidence {
    unsigned integers{};
    unsigned binary{};
    bool byteTarget{};
    bool opening{};
    bool hiddenSet{};
    bool baseAttack{};
    bool equipEvent{};
    bool equip{};
    bool ookaziActivated{};
    bool damage{};
};

void run(Inputs& inputs, std::ostream& trace, std::ostream& responses, std::istream* replay) {
    Duel duel(inputs);
    for (uint8_t player = 0; player < 2; ++player) {
        set_player_info(duel.handle, player, player == 0 ? 8000 : 800, player == 0 ? 4 : 1, 1);
        for (auto card = decks[player].rbegin(); card != decks[player].rend(); ++card)
            new_card(duel.handle, *card, player, player, LOCATION_DECK, SEQ_DECKTOP, POS_FACEDOWN_DEFENSE);
        require(query_field_count(duel.handle, player, LOCATION_DECK) == int(decks[player].size()),
                "incorrect initial deck size");
    }
    require(!inputs.diagnostic[0], inputs.diagnostic.data());
    start_duel(duel.handle, options);
    Evidence proof;
    for (unsigned tick = 0; tick < 1000; ++tick) {
        const auto result = process(duel.handle);
        require(!inputs.diagnostic[0], inputs.diagnostic.data());
        const auto flags = result & PROCESSOR_FLAG;
        require(flags == PROCESSOR_NONE || flags == PROCESSOR_WAITING || flags == PROCESSOR_END,
                "unknown processor status");
        const auto length = result & PROCESSOR_BUFFER_LEN;
        require(length <= 64 * 1024, "unexpected fixture message size");
        Bytes messages(length);
        if (length)
            require(get_message(duel.handle, messages.data()) == int(length), "message size mismatch");
        const auto events = protocol::decode(messages);
        const Event* prompt = nullptr;
        const Event* win = nullptr;
        for (const auto& event : events) {
            trace << "event " << unsigned(event.kind) << ' '
                  << hex(messages.data() + event.begin, event.end - event.begin) << '\n';
            require(event.kind != MSG_RETRY, "engine rejected fixture response");
            if (protocol::is_prompt(event.kind)) {
                require(!prompt, "multiple prompts in one batch");
                prompt = &event;
            }
            if (event.kind == MSG_EQUIP)
                proof.equipEvent = true;
            if (event.kind == MSG_CHAINING && event.value == ookazi)
                proof.ookaziActivated = true;
            if (event.kind == MSG_DAMAGE && event.player == 1 && event.value == 800)
                proof.damage = proof.ookaziActivated;
            if (event.kind == MSG_WIN) {
                require(!win, "multiple win messages");
                win = &event;
            }
        }
        if (win) {
            const auto final = observe(duel.handle, 0);
            require(win->player == 0 && win->value == 1 && final.life[1] == 0, "wrong terminal outcome");
            require(proof.opening && proof.hiddenSet && proof.equip && proof.damage &&
                    proof.byteTarget && proof.integers && proof.binary, "fixture evidence incomplete");
            std::string trailing;
            require(!replay || !std::getline(*replay, trailing), "response history has trailing input");
            writeObservation(trace, 0, final);
            trace << "winner=0 reason=1 opponent_lp=0\n";
            std::cout << "winner=0 reason=1 attack=2000 damage=800 integer_responses=" << proof.integers
                      << " byte_responses=" << proof.binary << " target_response=verified\n";
            return;
        }
        require(flags != PROCESSOR_END, "engine stopped without a win message");
        require((flags == PROCESSOR_WAITING) == (prompt != nullptr), "prompt/status disagreement");
        if (!prompt)
            continue;

        const auto seat0 = observe(duel.handle, 0);
        const auto seat1 = observe(duel.handle, 1);
        writeObservation(trace, 0, seat0);
        writeObservation(trace, 1, seat1);
        require(!contains(seat0, blueEyes) && !contains(seat0, summonedSkull) &&
                !contains(seat0, darkMagician) && !contains(seat1, summonedSkull) &&
                !contains(seat1, darkMagician), "hidden deck or hand leaked");
        if (prompt->kind == MSG_SELECT_IDLECMD && !proof.opening) {
            require(seat0.handCounts == std::array<uint8_t, 2>{4, 1} &&
                    seat0.deckCounts == std::array<uint8_t, 2>{1, 1} &&
                    contains(seat0, sparks) && contains(seat1, blueEyes) &&
                    !contains(seat1, sparks) && !contains(seat1, ookazi),
                    "opening visibility or counts mismatch");
            proof.opening = true;
        }
        for (const auto& card : seat0.cards) {
            if (card.zone == LOCATION_SZONE && card.code == sparks && (card.position & POS_FACEDOWN)) {
                require(!contains(seat1, sparks), "face-down card identity leaked");
                const auto hidden = std::find_if(seat1.cards.begin(), seat1.cards.end(), [&card](const auto& other) {
                    return other.player == card.player && other.zone == card.zone && other.slot == card.slot;
                });
                require(hidden != seat1.cards.end() && hidden->code == 0 && hidden->attack == 0,
                        "opponent face-down slot was not redacted");
                proof.hiddenSet = true;
            }
            if (card.zone == LOCATION_MZONE && card.code == gargoyle && card.attack == 1000)
                proof.baseAttack = true;
            if (card.zone == LOCATION_MZONE && card.code == gargoyle && card.attack == 2000) {
                require(contains(seat1, axe), "face-up equip card missing from opponent observation");
                proof.equip = proof.baseAttack && proof.equipEvent;
            }
        }
        // The prompt stays private to its acting seat. No raw events are part of an Observation.
        const auto legal = choose(*prompt, prompt->player == 0 ? seat0 : seat1);
        const auto response = replay ? replayResponse(*prompt, legal, *replay) : legal;
        responses << encode(*prompt, response) << '\n';
        if (response.bytes.empty())
            ++proof.integers;
        else
            ++proof.binary;
        if (prompt->kind == MSG_SELECT_CARD && !response.bytes.empty())
            proof.byteTarget = true;
        send(duel.handle, response);
    }
    throw std::runtime_error("fixture exceeded processor iteration limit");
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        require(argc == 6 || argc == 7,
                "usage: duel-fixture DATABASE SCRIPT_DIR PRIVATE_TRACE RESPONSES COMPATIBILITY [REPLAY]");
        const std::array outputs{fs::weakly_canonical(argv[3]), fs::weakly_canonical(argv[4]),
                                 fs::weakly_canonical(argv[5])};
        require(outputs[0] != outputs[1] && outputs[0] != outputs[2] && outputs[1] != outputs[2],
                "fixture outputs must have distinct paths");
        for (int index = 3; index <= 5; ++index)
            require(fs::symlink_status(argv[index]).type() == fs::file_type::not_found,
                    "fixture output already exists");
        std::ifstream replay;
        if (argc == 7) {
            replay.open(argv[6]);
            require(bool(replay), "cannot open replay input");
        }
        std::ofstream trace(argv[3]), responses(argv[4]), report(argv[5]);
        require(bool(trace) && bool(responses) && bool(report), "cannot open fixture outputs");
        auto inputs = loadInputs(argv[1], argv[2], report);
        trace << "private-trace-v1 rule=" << MASTER_RULE_2020 << " options=" << options << " seeds=";
        for (const auto seed : seeds)
            trace << seed << ',';
        trace << '\n';
        for (uint8_t player = 0; player < 2; ++player) {
            trace << "top-first " << unsigned(player);
            for (const auto code : decks[player])
                trace << ' ' << code;
            trace << '\n';
        }
        run(inputs, trace, responses, argc == 7 ? &replay : nullptr);
        trace.flush();
        responses.flush();
        report.flush();
        require(bool(trace) && bool(responses) && bool(report), "failed to write fixture outputs");
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "fixture error: " << error.what() << '\n';
        return 1;
    }
}
