#include "protocol.h"

#include "common.h"
#include <string>
#include <utility>

namespace protocol {

void Reader::skip(size_t count) {
    if (count > size_ - offset_)
        throw std::runtime_error("truncated engine record at byte " + std::to_string(offset_));
    offset_ += count;
}

uint8_t Reader::u8() {
    skip(1);
    return data_[offset_ - 1];
}

uint16_t Reader::u16() {
    const uint16_t low = u8();
    return low | (uint16_t(u8()) << 8);
}

uint32_t Reader::u32() {
    const uint32_t low = u16();
    return low | (uint32_t(u16()) << 16);
}

uint8_t Reader::seat() {
    const auto value = u8();
    if (value > 1)
        throw std::runtime_error("invalid seat in engine record");
    return value;
}

void Reader::finish() const {
    if (!empty())
        throw std::runtime_error("unexpected trailing bytes");
}

bool is_prompt(uint8_t kind) {
    switch (kind) {
    case MSG_SELECT_IDLECMD:
    case MSG_SELECT_CARD:
    case MSG_SELECT_PLACE:
    case MSG_SELECT_CHAIN:
    case MSG_SELECT_POSITION:
        return true;
    default:
        return false;
    }
}

std::vector<Event> decode(const Bytes& bytes) {
    Reader reader(bytes);
    std::vector<Event> result;
    while (!reader.empty()) {
        Event event{};
        event.begin = reader.offset();
        event.kind = reader.u8();
        switch (event.kind) {
        case MSG_HINT:
            reader.skip(6);
            break;
        case MSG_WIN:
            event.player = reader.u8();
            event.value = reader.u8();
            if (event.player > 2)
                throw std::runtime_error("invalid winner");
            break;
        case MSG_NEW_TURN:
            event.player = reader.seat();
            break;
        case MSG_NEW_PHASE:
            event.value = reader.u16();
            break;
        case MSG_CONFIRM_CARDS: {
            event.player = reader.seat();
            reader.skip(1);
            const auto count = reader.u8();
            for (unsigned i = 0; i < count; ++i) {
                const auto code = reader.u32();
                const uint32_t seat = reader.seat();
                const uint32_t zone = reader.u8();
                const uint32_t slot = reader.u8();
                event.choices[0].push_back({code, seat | (zone << 8) | (slot << 16)});
            }
            break;
        }
        case MSG_DRAW:
        case MSG_SHUFFLE_HAND:
            event.player = reader.seat();
            reader.skip(size_t(reader.u8()) * 4);
            break;
        case MSG_DAMAGE:
            event.player = reader.seat();
            event.value = reader.u32();
            break;
        case MSG_MOVE:
            reader.skip(16);
            break;
        case MSG_SET:
        case MSG_SUMMONING:
        case MSG_EQUIP:
            reader.skip(8);
            break;
        case MSG_CHAINING:
            event.value = reader.u32();
            reader.skip(12);
            break;
        case MSG_CHAINED:
        case MSG_CHAIN_SOLVING:
        case MSG_CHAIN_SOLVED:
            event.value = reader.u8();
            break;
        case MSG_SUMMONED:
        case MSG_CHAIN_END:
        case MSG_RETRY:
            break;
        case MSG_BECOME_TARGET:
            reader.skip(size_t(reader.u8()) * 4);
            break;
        case MSG_SELECT_IDLECMD:
            event.player = reader.seat();
            for (size_t group = 0; group < 6; ++group) {
                const auto count = reader.u8();
                for (unsigned i = 0; i < count; ++i) {
                    const auto code = reader.u32();
                    const uint32_t player = reader.seat();
                    const uint32_t location = reader.u8();
                    const uint32_t sequence = reader.u8();
                    event.choices[group].push_back({code, player | (location << 8) | (sequence << 16)});
                    if (group == 5)
                        reader.skip(4);
                }
            }
            for (int flag = 0; flag < 3; ++flag) {
                const auto enabled = reader.u8();
                event.value |= uint32_t(enabled) << flag;
                if (enabled > 1)
                    throw std::runtime_error("invalid idle command flag");
            }
            break;
        case MSG_SELECT_CARD: {
            event.player = reader.seat();
            const auto cancel = reader.u8();
            event.cancelable = cancel != 0;
            if (cancel > 1)
                throw std::runtime_error("invalid cancellation flag");
            event.minimum = reader.u8();
            event.maximum = reader.u8();
            const auto count = reader.u8();
            if (event.minimum > event.maximum || event.maximum > count)
                throw std::runtime_error("invalid card selection range");
            for (unsigned i = 0; i < count; ++i)
                event.choices[0].push_back({reader.u32(), reader.u32()});
            break;
        }
        case MSG_SELECT_PLACE:
            event.player = reader.seat();
            event.minimum = reader.u8();
            event.value = reader.u32();
            break;
        case MSG_SELECT_POSITION:
            event.player = reader.seat();
            event.value = reader.u32();
            event.maximum = reader.u8();
            break;
        case MSG_SELECT_CHAIN: {
            event.player = reader.seat();
            const auto count = reader.u8();
            reader.skip(9); // special count and two timing masks
            for (unsigned i = 0; i < count; ++i) {
                reader.skip(1); // description mode
                const bool forced = reader.u8() != 0;
                event.minimum |= forced;
                event.choices[0].push_back({reader.u32(), reader.u32()});
                event.choices[0].back().forced = forced;
                reader.skip(4); // description
            }
            break;
        }
        default:
            throw std::runtime_error("unsupported engine message " + std::to_string(event.kind)
                                     + " at byte " + std::to_string(event.begin));
        }
        event.end = reader.offset();
        result.push_back(std::move(event));
    }
    return result;
}

} // namespace protocol
