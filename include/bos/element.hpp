#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace bos {

template<size_t PAYLOAD_BYTES>
struct Element {
    uint32_t key;
    std::array<uint8_t, PAYLOAD_BYTES> payload;
    uint32_t dest;
    uint32_t perm_key;
    uint8_t is_dummy;
};

template<size_t PAYLOAD_BYTES>
Element<PAYLOAD_BYTES> make_dummy() {
    Element<PAYLOAD_BYTES> e;
    e.key = 0xFFFFFFFF; // Max key for dummy, usually sorted to end
    e.payload.fill(0);
    e.dest = 0xFFFFFFFF;
    e.perm_key = 0xFFFFFFFF;
    e.is_dummy = 1;
    return e;
}

} // namespace bos
