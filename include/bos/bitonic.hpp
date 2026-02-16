#pragma once

#include "bos/util.hpp"
#include <algorithm>
#include <vector>

namespace bos {

// Key type for oblivious comparisons
struct Key2 {
  uint32_t a;
  uint32_t b;
};

inline bool lex_lt(const Key2 &k1, const Key2 &k2) {
  if (k1.a < k2.a)
    return true;
  if (k1.a > k2.a)
    return false;
  return k1.b < k2.b;
}

// Bitonic Sort Network
// a.size() MUST be power of two.
// KeyFn returns Key2 for comparison.
template <typename T, typename KeyFn>
void bitonic_sort_network(std::vector<T> &a, KeyFn keyfn) {
  size_t n = a.size();
  if (n <= 1)
    return;

  // Standard iterative bitonic sort
  // k is the size of the block we are merging
  for (size_t k = 2; k <= n; k *= 2) {
    // j is the distance of swap
    for (size_t j = k / 2; j > 0; j /= 2) {
      for (size_t i = 0; i < n; ++i) {
        size_t l = i ^ j;
        if (l > i) {
          // Check if we need to swap
          // direction depends on bit (i & k)
          // if (i & k) == 0, sort ascending
          // if (i & k) != 0, sort descending

          bool ascending = ((i & k) == 0);

          Key2 k_i = keyfn(a[i]);
          Key2 k_l = keyfn(a[l]);

          bool less = lex_lt(k_i, k_l);
          bool greater = lex_lt(k_l, k_i); // strictly greater

          bool swap = (ascending && greater) || (!ascending && less);

          conditional_swap_bytes(a[i], a[l], swap);
        }
      }
    }
  }
}

} // namespace bos
