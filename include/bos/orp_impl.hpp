#pragma once

#include "bos/bucket.hpp"
#include "bos/mergesplit.hpp"
#include "bos/orp.hpp"
#include "bos/util.hpp"
#include <algorithm>
#include <cmath>
#include <random>

namespace bos {

template <size_t PAYLOAD_BYTES>
std::vector<Element<PAYLOAD_BYTES>>
bucket_orp(const std::vector<Element<PAYLOAD_BYTES>> &input_real, size_t Z,
           uint64_t seed) {
  // 1) elems = input_real, set is_dummy=0 (already set in input?)
  //    The prompt says "input_real", we assume they are valid real elements.
  //    We copy them.
  std::vector<Element<PAYLOAD_BYTES>> elems = input_real;
  for (auto &e : elems)
    e.is_dummy = 0;

  size_t n = input_real.size();

  // 2) pad to 2n by adding n dummies
  // Actually the logic is: we need total size N such that N/Z = B is power of
  // two. The prompt says: "pad to 2n by adding n dummies" "ensure
  // elems.size()%Z==0 by adding dummies" "compute B = elems.size()/Z; if B not
  // power-of-two, pad elems with dummies..."

  // Step 2 from instructions:
  for (size_t i = 0; i < n; ++i) {
    elems.push_back(make_dummy<PAYLOAD_BYTES>());
  }

  // Step 3: ensure mulitple of Z
  while (elems.size() % Z != 0) {
    elems.push_back(make_dummy<PAYLOAD_BYTES>());
  }

  // Step 4: compute B, check power of two
  size_t B = elems.size() / Z;
  if (!is_power_of_two(B)) {
    size_t next_B = next_power_of_two(B);
    size_t needed = (next_B * Z) - elems.size();
    for (size_t i = 0; i < needed; ++i) {
      elems.push_back(make_dummy<PAYLOAD_BYTES>());
    }
    B = next_B;
  }

  // 5) assign random dest in [0, B-1] for all elems
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<uint32_t> dest_dist(0, (uint32_t)B - 1);

  for (auto &e : elems) {
    e.dest = dest_dist(rng);
  }

  // 6) layout into vector<Bucket> buckets(B) each of size Z
  std::vector<Bucket<PAYLOAD_BYTES>> buckets(B);
  for (size_t i = 0; i < B; ++i) {
    buckets[i].e.resize(Z);
    for (size_t j = 0; j < Z; ++j) {
      buckets[i].e[j] = elems[i * Z + j];
    }
  }

  // 7) Butterfly Network of MergeSplits
  // for stage=0..L-1 where L=log2(B)
  size_t L = std::countr_zero((unsigned long long)B);

  // We need a 'next' set of buckets for double buffering or just swap
  // The instructions say "mergesplit(buckets[i0], buckets[i1], next[i0],
  // next[i1]...)" then swap.
  std::vector<Bucket<PAYLOAD_BYTES>> next_buckets(B);
  for (auto &b : next_buckets)
    b.e.resize(Z);

  for (size_t stage = 0; stage < L; ++stage) {
    size_t distance = 1ULL << (L - 1 - stage);

    // pair buckets
    for (size_t base = 0; base < B; base += 2 * distance) {
      for (size_t off = 0; off < distance; ++off) {
        size_t i0 = base + off;
        size_t i1 = base + off + distance;

        mergesplit(buckets[i0], buckets[i1], next_buckets[i0], next_buckets[i1],
                   stage, B, Z);
      }
    }
    std::swap(buckets, next_buckets);
  }

  // 8) obliviously permute within each bucket
  std::uniform_int_distribution<uint32_t> key_dist;
  for (size_t i = 0; i < B; ++i) {
    for (auto &e : buckets[i].e) {
      e.perm_key = key_dist(rng);
    }
    bitonic_sort_network(buckets[i].e, [](const Element<PAYLOAD_BYTES> &el) {
      return Key2{el.perm_key, el.is_dummy};
    });
  }

  // 9) concatenate buckets into output vector
  std::vector<Element<PAYLOAD_BYTES>> output;
  output.reserve(B * Z);
  for (size_t i = 0; i < B; ++i) {
    output.insert(output.end(), buckets[i].e.begin(), buckets[i].e.end());
  }

  return output;
}

} // namespace bos
