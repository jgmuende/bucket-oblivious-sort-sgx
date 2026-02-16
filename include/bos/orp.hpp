#pragma once

#include "bos/element.hpp"
#include <vector>

namespace bos {

// bucket_orp(input_real, Z, seed)
// Returns vector<Element> containing real+dummy elements permuted.
template <size_t PAYLOAD_BYTES>
std::vector<Element<PAYLOAD_BYTES>>
bucket_orp(const std::vector<Element<PAYLOAD_BYTES>> &input_real, size_t Z,
           uint64_t seed);

} // namespace bos

#include "bos/orp_impl.hpp"
