#pragma once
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

namespace host {

using protocol::Bytes;
using protocol::Reader;
using protocol::Event;
namespace fs = std::filesystem;
constexpr size_t monsterSlots = 7;
constexpr size_t spellSlots = 8;
constexpr uint32_t scapegoat = 73915051;
constexpr uint32_t firstSheepToken = 73915052;
constexpr uint32_t lastSheepToken = 73915055;

constexpr bool isSheepToken(uint32_t code) {
    return code >= firstSheepToken && code <= lastSheepToken;
}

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

Inputs loadInputs(const fs::path& database, const fs::path& scripts, std::ostream& report,
                 const std::array<std::vector<uint32_t>, 2>& decks) {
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
    auto pool = decks;
    // Generated-card dependencies of the pinned Scapegoat script, not duel deck entries.
    for (const auto& deck : decks)
        if (std::find(deck.begin(), deck.end(), scapegoat) != deck.end())
            for (uint32_t token = firstSheepToken; token <= lastSheepToken; ++token) pool[0].push_back(token);
    for (const auto& deck : pool) {
        for (const auto code : deck) {
            if (inputs.cards.count(code))
                continue;
            require(sqlite3_reset(query.get()) == SQLITE_OK &&
                    sqlite3_bind_int64(query.get(), 1, code) == SQLITE_OK, "card query setup failed");
            require(sqlite3_step(query.get()) == SQLITE_ROW, "missing database row " + std::to_string(code));
            card_data data{};
            data.code = code;
            data.alias = sqlite3_column_int(query.get(), 0);
            require(data.alias == 0 || (isSheepToken(code) && code != firstSheepToken && data.alias == firstSheepToken),
                    "fixture expects original card codes or qualified Sheep Token aliases");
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
    Duel(Inputs& inputs, std::array<uint32_t, SEED_COUNT> seed) {
        require(active == nullptr, "only one active duel is supported");
        active = &inputs;
        set_card_reader(cardReader);
        set_script_reader(scriptReader);
        set_message_handler(messageHandler);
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

struct Response {
    int32_t integer{};
    Bytes bytes;
};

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

}
