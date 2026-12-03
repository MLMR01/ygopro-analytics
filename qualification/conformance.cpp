#include "protocol.h"
#include "common.h"
#include <random>
#include <stdexcept>

// Generate complete valid batches and compare decoded fields with the source values.
int main() {
    std::mt19937 rng(17);
    for (unsigned i = 0; i < 100000; ++i) {
        protocol::Bytes frame;
        std::vector<protocol::Event> expected;
        const unsigned count = 1 + rng() % 8;
        for (unsigned j = 0; j < count; ++j) {
            protocol::Event event{};
            event.begin = frame.size();
            event.player = rng() % 2;
            switch (rng() % 3) {
            case 0:
                event.kind = MSG_DAMAGE;
                event.value = rng() % 8001;
                frame.insert(frame.end(), {event.kind, event.player});
                for (unsigned shift = 0; shift < 32; shift += 8)
                    frame.push_back(static_cast<uint8_t>(event.value >> shift));
                break;
            case 1:
                event.kind = MSG_NEW_TURN;
                frame.insert(frame.end(), {event.kind, event.player});
                break;
            default:
                event.kind = MSG_DRAW;
                const unsigned cards = 1 + rng() % 5;
                frame.insert(frame.end(), {event.kind, event.player, static_cast<uint8_t>(cards)});
                for (unsigned k = 0; k < 4 * cards; ++k)
                    frame.push_back(static_cast<uint8_t>(rng()));
                break;
            }
            event.end = frame.size();
            expected.push_back(event);
        }
        const auto actual = protocol::decode(frame);
        if (actual.size() != expected.size())
            throw std::runtime_error("batch count mismatch");
        for (size_t j = 0; j < actual.size(); ++j) {
            const auto& a = actual[j];
            const auto& e = expected[j];
            if (a.kind != e.kind || a.player != e.player || a.value != e.value ||
                a.begin != e.begin || a.end != e.end)
                throw std::runtime_error("record or boundary mismatch");
        }
    }
}
