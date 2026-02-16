#pragma once

#include "bos/bucket.hpp"

namespace bos {

// mergesplit(A0, A1, Out0, Out1, stage, B, Z)
// Merges buckets A0 and A1, obliviously sorts by routing bit, then splits into
// Out0 and Out1.
template <size_t PAYLOAD_BYTES>
void mergesplit(const Bucket<PAYLOAD_BYTES> &A0,
                const Bucket<PAYLOAD_BYTES> &A1, Bucket<PAYLOAD_BYTES> &Out0,
                Bucket<PAYLOAD_BYTES> &Out1, size_t stage, size_t B, size_t Z);

} // namespace bos

#include "bos/mergesplit_impl.hpp" // Template implementation
