#include "bos/mergesplit.hpp"
#include <cassert>
#include <iostream>

using namespace bos;

int main() {
  // PAYLOAD=4, Z=2, B=4, stage=0.
  // stage=0 means we sort based on MSB (bit 1 since B=4).
  // range of dest is 0..3 (00, 01, 10, 11).
  // bit 1 is 0 for dest=0,1. bit 1 is 1 for dest=2,3.
  // So Out0 should get dest 0,1. Out1 should get dest 2,3.

  Bucket<4> A0, A1, Out0, Out1;

  // Create inputs
  // A0: {dest=3 (11), dest=0 (00)}
  A0.e.push_back({10, {0}, 3, 0, 0});
  A0.e.push_back({20, {0}, 0, 1, 0});

  // A1: {dest=2 (10), dest=1 (01)}
  A1.e.push_back({30, {0}, 2, 2, 0});
  A1.e.push_back({40, {0}, 1, 3, 0});

  mergesplit(A0, A1, Out0, Out1, 0, 4, 2);

  // Verify Out0 has elements with dest 0 and 1
  // Verify Out1 has elements with dest 2 and 3

  // Check sizes
  assert(Out0.e.size() == 2);
  assert(Out1.e.size() == 2);

  for (const auto &e : Out0.e) {
    uint32_t rb = route_bit(e.dest, 0, 4);
    assert(rb == 0);
  }
  for (const auto &e : Out1.e) {
    uint32_t rb = route_bit(e.dest, 0, 4);
    assert(rb == 1);
  }

  std::cout << "test_mergesplit passed" << std::endl;
  return 0;
}
