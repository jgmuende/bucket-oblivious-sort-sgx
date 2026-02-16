#pragma once

#include "bos/bitonic.hpp"
#include "bos/bucket.hpp"
#include "bos/util.hpp"
#include <cassert>
#include <stdexcept>

namespace bos {

template <size_t PAYLOAD_BYTES>
void mergesplit(const Bucket<PAYLOAD_BYTES> &A0,
                const Bucket<PAYLOAD_BYTES> &A1, Bucket<PAYLOAD_BYTES> &Out0,
                Bucket<PAYLOAD_BYTES> &Out1, size_t stage, size_t B, size_t Z) {
  if (A0.e.size() != Z || A1.e.size() != Z) {
    throw std::runtime_error("Bucket size mismatch in mergesplit");
  }

  std::vector<Element<PAYLOAD_BYTES>> T;
  T.reserve(2 * Z);
  T.insert(T.end(), A0.e.begin(), A0.e.end());
  T.insert(T.end(), A1.e.begin(), A1.e.end());

  // Sort T obliviously by Key = (route_bit(dest), is_dummy)
  // We want 0-bit to go to Out0 (left), 1-bit to go to Out1 (right).
  // Within that, real elements (is_dummy=0) should usually precede dummies,
  // BUT the requirement says "sort T obliviously by key = (route_bit(dest,
  // stage, B), is_dummy)" So priority 1: route bit. priority 2: is_dummy.

  // Note: 'stage' and 'B' are captured.
  bitonic_sort_network(T, [&](const Element<PAYLOAD_BYTES> &el) -> Key2 {
    uint32_t rb = route_bit(el.dest, stage, B);
    return Key2{rb, el.is_dummy};
  });

  // Split back into Z and Z
  Out0.e.assign(T.begin(), T.begin() + Z);
  Out1.e.assign(T.begin() + Z, T.end());
}

} // namespace bos
