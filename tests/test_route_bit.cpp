#include "bos/util.hpp"
#include <cassert>
#include <iostream>

using namespace bos;

int main() {
  // B=4, log2(B)=2. Stages 0, 1.
  // stage=0 -> MSB (bit 1)
  // stage=1 -> LSB (bit 0)

  // Test dest=0 (00)
  assert(route_bit(0, 0, 4) == 0);
  assert(route_bit(0, 1, 4) == 0);

  // Test dest=1 (01)
  assert(route_bit(1, 0, 4) == 0);
  assert(route_bit(1, 1, 4) == 1);

  // Test dest=2 (10)
  assert(route_bit(2, 0, 4) == 1);
  assert(route_bit(2, 1, 4) == 0);

  // Test dest=3 (11)
  assert(route_bit(3, 0, 4) == 1);
  assert(route_bit(3, 1, 4) == 1);

  std::cout << "test_route_bit passed" << std::endl;
  return 0;
}
