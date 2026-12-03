#include "protocol.h"
#include "common.h"

#include <iostream>
#include <stdexcept>

using protocol::Bytes;

void rejects(const Bytes& input) {
    try {
        protocol::decode(input);
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::runtime_error("malformed engine record accepted");
}

int main() {
    const Bytes batch{MSG_DRAW, 0, 1, 1, 2, 3, 4, MSG_DAMAGE, 1, 0x20, 3, 0, 0, MSG_WIN, 0, 1};
    const auto events = protocol::decode(batch);
    if (events.size() != 3 || events[0].end != 7 || events[1].player != 1 ||
        events[1].value != 800 || events[2].kind != MSG_WIN || events[2].end != batch.size())
        throw std::runtime_error("multi-record decoding failed");

    rejects({0xff});
    rejects({MSG_DRAW, 0, 2, 1, 2, 3, 4});
    rejects({MSG_DAMAGE, 2, 0, 0, 0, 0});
    rejects({MSG_WIN, 0});
    rejects({MSG_SELECT_CARD, 0, 0, 2, 1, 1});
    rejects({MSG_SELECT_IDLECMD, 0, 255});
    rejects({MSG_SELECT_CHAIN, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0});
    std::cout << "protocol: multi-record decoding and malformed-record rejection passed\n";
}
