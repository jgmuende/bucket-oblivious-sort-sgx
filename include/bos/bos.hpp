#pragma once

#include "bos/element.hpp"
#include <vector>

namespace bos {

// bucket_oblivious_sort(input_real, Z, seed)
// Returns exactly n real elements sorted by key.
template <size_t PAYLOAD_BYTES>
std::vector<Element<PAYLOAD_BYTES>>
bucket_oblivious_sort(const std::vector<Element<PAYLOAD_BYTES>> &input_real,
                      size_t Z, uint64_t seed);

} // namespace bos

#include "bos/bos_impl.hpp"
