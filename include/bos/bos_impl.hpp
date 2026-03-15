#pragma once

#include "bos/bos.hpp"
#include "bos/orp.hpp"
#include <algorithm>
#include <future>
#include <thread>
#include <vector>

namespace bos {

template <size_t PAYLOAD_BYTES>
std::vector<Element<PAYLOAD_BYTES>>
bucket_oblivious_sort(const std::vector<Element<PAYLOAD_BYTES>> &input_real,
                      size_t Z, uint64_t seed) {
  // 1) permuted = bucket_orp(...)
  std::vector<Element<PAYLOAD_BYTES>> permuted =
      bucket_orp(input_real, Z, seed);

  auto comp = [](const Element<PAYLOAD_BYTES> &a, const Element<PAYLOAD_BYTES> &b) {
    if (a.is_dummy != b.is_dummy) {
      return a.is_dummy < b.is_dummy;
    }
    return a.key < b.key;
  };

  unsigned int num_workers = std::thread::hardware_concurrency();
  if (num_workers == 0) num_workers = 8;
  size_t chunk_size = (permuted.size() + num_workers - 1) / num_workers;

  std::vector<std::future<void>> futures;
  for (size_t w = 0; w < num_workers; ++w) {
    size_t start = w * chunk_size;
    size_t end = std::min(start + chunk_size, permuted.size());
    if (start < end) {
      futures.push_back(std::async(std::launch::async, [&permuted, start, end, &comp]() {
        std::sort(permuted.begin() + start, permuted.begin() + end, comp);
      }));
    }
  }
  for (auto &f : futures) f.get();

  size_t current_chunk = chunk_size;
  while (current_chunk < permuted.size()) {
    for (size_t i = 0; i < permuted.size(); i += 2 * current_chunk) {
      size_t mid = std::min(i + current_chunk, permuted.size());
      size_t end = std::min(i + 2 * current_chunk, permuted.size());
      if (mid < end) {
        std::inplace_merge(permuted.begin() + i, permuted.begin() + mid, permuted.begin() + end, comp);
      }
    }
    current_chunk *= 2;
  }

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
