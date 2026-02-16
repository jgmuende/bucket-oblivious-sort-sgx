#include "bos/orp.hpp"
#include <cassert>
#include <iostream>
#include <set>

using namespace bos;

int main() {
  constexpr size_t Z = 4;
  constexpr size_t N = 8;
  constexpr size_t PL = 4;

  std::vector<Element<PL>> input;
  for (uint32_t i = 0; i < N; ++i) {
    Element<PL> e;
    e.key = i * 10;
    e.payload = {0, 0, 0, 0};
    *((uint32_t *)e.payload.data()) = i; // Store ID in payload
    e.dest = 0;                          // ORP overwrites this
    e.is_dummy = 0;
    input.push_back(e);
  }

  uint64_t seed = 42;
  auto output = bucket_orp(input, Z, seed);

  // Verify output size
  // N=8, Z=4 -> B=2. Power of two. Total size 8.
  assert(output.size() >= N);
  assert(output.size() % Z == 0);

  // Verify we have N real elements
  int real_count = 0;
  std::set<uint32_t> real_ids;
  for (const auto &e : output) {
    if (!e.is_dummy) {
      real_count++;
      uint32_t id = *((uint32_t *)e.payload.data());
      real_ids.insert(id);
    }
  }

  assert(real_count == N);
  assert(real_ids.size() == N);

  std::cout << "test_orp passed" << std::endl;
  return 0;
}
