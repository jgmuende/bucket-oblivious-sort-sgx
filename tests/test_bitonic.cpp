#include "bos/bitonic.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace bos;

struct IntWrapper {
  uint32_t val;
};

// Simple Key comparison
Key2 int_key(const IntWrapper &w) { return Key2{w.val, 0}; }

int main() {
  // Test 1: Random permutation of 8 elements
  std::vector<IntWrapper> arr = {{5}, {2}, {8}, {1}, {3}, {7}, {4}, {6}};
  bitonic_sort_network(arr, int_key);

  for (size_t i = 0; i < arr.size() - 1; ++i) {
    assert(arr[i].val <= arr[i + 1].val);
  }

  // Test 2: Duplicates
  arr = {{5}, {2}, {5}, {1}, {2}, {7}, {4}, {6}};
  bitonic_sort_network(arr, int_key);
  for (size_t i = 0; i < arr.size() - 1; ++i) {
    assert(arr[i].val <= arr[i + 1].val);
  }

  std::cout << "test_bitonic passed" << std::endl;
  return 0;
}
