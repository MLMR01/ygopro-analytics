#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace protocol {

using Bytes = std::vector<uint8_t>;

class Reader {
public:
    Reader(const uint8_t* data, size_t size) : data_(data), size_(size) {}
    explicit Reader(const Bytes& bytes) : Reader(bytes.data(), bytes.size()) {}

    size_t offset() const { return offset_; }
    bool empty() const { return offset_ == size_; }
    void skip(size_t count);
    uint8_t u8();
    uint16_t u16();
    uint32_t u32();
    uint8_t seat();
    void finish() const;

private:
    const uint8_t* data_;
    size_t size_;
    size_t offset_{};
};

struct Candidate {
    uint32_t code{};
    uint32_t location{};
    bool forced{};
    uint8_t parameter{};
};

struct Event {
    uint8_t kind{};
    uint8_t player{};
    uint8_t minimum{};
    uint8_t maximum{};
    bool cancelable{};
    uint32_t value{};
    size_t begin{};
    size_t end{};
    std::vector<Candidate> choices[6];
};

bool is_prompt(uint8_t kind);
std::vector<Event> decode(const Bytes& bytes);

} // namespace protocol
