#include "bos/bos.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

using namespace bos;

int main() {
  constexpr size_t Z = 4;
  constexpr size_t N = 100;
  constexpr size_t PL = 8;

  std::vector<Element<PL>> input;
  for (uint32_t i = 0; i < N; ++i) {
    Element<PL> e;
    e.key = (N - 1) - i; // Reverse order
    e.is_dummy = 0;
    input.push_back(e);
  }

  auto output = bucket_oblivious_sort(input, Z, 12345);

  assert(output.size() == N);

  // Verify sorted
  for (size_t i = 0; i < N - 1; ++i) {
    assert(output[i].key <= output[i + 1].key);
  }

  // Verify content (simple check sum of keys)
  uint64_t sum_in = 0;
  for (auto &e : input)
    sum_in += e.key;
  uint64_t sum_out = 0;
  for (auto &e : output)
    sum_out += e.key;

  assert(sum_in == sum_out);

  std::cout << "test_bos passed" << std::endl;
  return 0;
}
