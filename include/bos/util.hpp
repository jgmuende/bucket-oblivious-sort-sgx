#pragma once

#include <bit>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace bos {

inline bool is_power_of_two(size_t n) {
  return (n > 0) && ((n & (n - 1)) == 0);
}

inline size_t next_power_of_two(size_t n) { return std::bit_ceil(n); }

inline uint8_t mask8(bool cond) { return cond ? 0xFF : 0x00; }

// Constant-time conditional swap.
// Basic implementation for standard types. For structs, it iterates bytes.
template <typename T> void conditional_swap_bytes(T &a, T &b, bool swap) {
  // Reinterpret as bytes to do the swap obliviously
  // Note: In a real SGX enclave, we'd be very careful about compiler
  // optimizations here. This is a baseline "functional" oblivious swap.

  unsigned char *pa = reinterpret_cast<unsigned char *>(&a);
  unsigned char *pb = reinterpret_cast<unsigned char *>(&b);
  uint8_t mask = mask8(swap);

  for (size_t i = 0; i < sizeof(T); ++i) {
    uint8_t va = pa[i];
    uint8_t vb = pb[i];
    uint8_t diff = (va ^ vb) & mask;
    pa[i] = va ^ diff;
    pb[i] = vb ^ diff;
  }
}

// route_bit(dest, stage, B)
// stage 0 is MSB, stage L-1 is LSB where L = log2(B)
// We assume B is a power of two.
inline uint32_t route_bit(uint32_t dest, size_t stage, size_t B) {
  // L = log2(B)
  // stage runs from 0 to L-1
  // if stage = 0, we want MSB (bit L-1 of dest)
  // if stage = L-1, we want LSB (bit 0 of dest)

  // number of bits to represent B is log2(B).
  // Let bits = countr_zero(B) since B is power of two.
  int bits = std::countr_zero((unsigned long long)B);

  // bit_index we want: (bits - 1) - stage
  int bit_idx = (bits - 1) - static_cast<int>(stage);

  if (bit_idx < 0)
    return 0; // Should not happen if called correctly

  return (dest >> bit_idx) & 1;
}

} // namespace bos
