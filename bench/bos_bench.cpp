#include "bos/bos.hpp"
#include "bos/orp.hpp"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace bos;

void print_help(const char *prog) {
  std::cout << "Usage: " << prog << " [options]\n"
            << "Options:\n"
            << "  --n <int>        Number of elements (default: 65536)\n"
            << "  --Z <int>        Bucket size (default: 512)\n"
            << "  --payload <int>  Payload bytes (default: 8)\n"
            << "  --seed <int>     Random seed (default: 42)\n"
            << "  --trials <int>   Number of trials (default: 5)\n"
            << "  --csv <path>     Append results to CSV file\n";
}

int main(int argc, char **argv) {
  size_t n = 65536;
  size_t Z = 512;
  size_t payload_bytes = 8;
  int seed = 42;
  int trials = 5;
  std::string csv_path = "";

  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "--n") == 0 && i + 1 < argc)
      n = std::stoull(argv[++i]);
    else if (strcmp(argv[i], "--Z") == 0 && i + 1 < argc)
      Z = std::stoull(argv[++i]);
    else if (strcmp(argv[i], "--payload") == 0 && i + 1 < argc)
      payload_bytes = std::stoull(argv[++i]);
    else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc)
      seed = std::stoi(argv[++i]);
    else if (strcmp(argv[i], "--trials") == 0 && i + 1 < argc)
      trials = std::stoi(argv[++i]);
    else if (strcmp(argv[i], "--csv") == 0 && i + 1 < argc)
      csv_path = argv[++i];
    else {
      print_help(argv[0]);
      return 1;
    }
  }

  std::cout << "Benchmarking BOS with:\n"
            << "  n = " << n << "\n"
            << "  Z = " << Z << "\n"
            << "  payload = " << payload_bytes << "\n"
            << "  seed = " << seed << "\n"
            << "  trials = " << trials << "\n";

  // Since Element is templated on PAYLOAD_BYTES, we have to handle the dynamic
  // payload somehow over templates. For this benchmark, we will use a fixed set
  // of common sizes or just use a macro/switch. To support arbitrary sizes
  // would require recursive template instantiation or similar. For the
  // assignment, let's support 8, 16, 64, 256. If not matched, default to 8.

  // Actually the logic is cleaner if we just assume 8 for now or handle it via
  // a helper. But the requirements say "sweep payload sizes". I'll implement a
  // helper dispatcher.

  auto run_bench = [&](auto dummy_tag) {
    constexpr size_t PL = decltype(dummy_tag)::value;

    using Elem = Element<PL>;

    // Warmup / verification
    std::cout << "Running with PAYLOAD_BYTES=" << PL << std::endl;

    std::mt19937_64 rng(seed);

    for (int t = 0; t < trials; ++t) {
      std::vector<Elem> input;
      input.reserve(n);
      for (size_t i = 0; i < n; ++i) {
        Elem e;
        e.key = rng();
        e.is_dummy = 0;
        // Only fill first few bytes of payload to save time generating
        std::memset(e.payload.data(), 0, PL);
        if (PL >= 4)
          *((uint32_t *)e.payload.data()) = (uint32_t)i;
        input.push_back(e);
      }

      auto start = std::chrono::high_resolution_clock::now();

      // We want to measure ORP and Sort separately if possible, but
      // bucket_oblivious_sort does both. We can just call
      // bucket_oblivious_sort. If we want detailed breakdown, we replicate
      // logic here.

      // 1. ORP
      auto start_orp = std::chrono::high_resolution_clock::now();
      auto permuted = bucket_orp(input, Z, seed + t);
      auto end_orp = std::chrono::high_resolution_clock::now();

      // 2. Local Sort
      auto start_sort = std::chrono::high_resolution_clock::now();
      std::stable_sort(permuted.begin(), permuted.end(),
                       [](const Elem &a, const Elem &b) {
                         if (a.is_dummy != b.is_dummy)
                           return a.is_dummy < b.is_dummy;
                         return a.key < b.key;
                       });
      auto end_sort = std::chrono::high_resolution_clock::now();

      double orp_ms =
          std::chrono::duration<double, std::milli>(end_orp - start_orp)
              .count();
      double sort_ms =
          std::chrono::duration<double, std::milli>(end_sort - start_sort)
              .count();
      double total_ms = orp_ms + sort_ms;

      std::cout << "Trial " << t << ": ORP=" << orp_ms << "ms, Sort=" << sort_ms
                << "ms, Total=" << total_ms << "ms" << std::endl;

      if (!csv_path.empty()) {
        std::ofstream f(csv_path, std::ios::app);
        f << n << "," << Z << "," << PL << "," << t << "," << orp_ms << ","
          << sort_ms << "," << total_ms << "\n";
      }
    }
  };

  // Dispatch
  if (payload_bytes == 8)
    run_bench(std::integral_constant<size_t, 8>{});
  else if (payload_bytes == 16)
    run_bench(std::integral_constant<size_t, 16>{});
  else if (payload_bytes == 64)
    run_bench(std::integral_constant<size_t, 64>{});
  else if (payload_bytes == 256)
    run_bench(std::integral_constant<size_t, 256>{});
  else {
    std::cout << "Falling back to 8 bytes payload (supported: 8, 16, 64, 256)"
              << std::endl;
    run_bench(std::integral_constant<size_t, 8>{});
  }

  return 0;
}
