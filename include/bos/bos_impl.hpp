#pragma once

#include "bos/bos.hpp"
#include "bos/orp.hpp"
#include <algorithm>
#include <vector>

namespace bos {

template <size_t PAYLOAD_BYTES>
std::vector<Element<PAYLOAD_BYTES>>
bucket_oblivious_sort(const std::vector<Element<PAYLOAD_BYTES>> &input_real,
                      size_t Z, uint64_t seed) {
  // 1) permuted = bucket_orp(...)
  std::vector<Element<PAYLOAD_BYTES>> permuted =
      bucket_orp(input_real, Z, seed);

  // 2) std::stable_sort(permuted.begin(), permuted.end(), comparator...)
  // Comparator:
  // - real before dummy (is_dummy ascending: 0 < 1)
  // - key ascending
  std::stable_sort(
      permuted.begin(), permuted.end(),
      [](const Element<PAYLOAD_BYTES> &a, const Element<PAYLOAD_BYTES> &b) {
        if (a.is_dummy != b.is_dummy) {
          return a.is_dummy < b.is_dummy;
        }
        return a.key < b.key;
      });

  // 3) collect first n elements with is_dummy==0 into output
  // The instructions say "collect first n elements".
  // Since we sorted real before dummy, the first input_real.size() elements
  // should be the real ones.

  std::vector<Element<PAYLOAD_BYTES>> output;
  size_t n = input_real.size();
  output.reserve(n);

  size_t count = 0;
  for (const auto &e : permuted) {
    if (e.is_dummy == 0) {
      output.push_back(e);
      count++;
      if (count == n)
        break;
    }
  }

  return output;
}

} // namespace bos
