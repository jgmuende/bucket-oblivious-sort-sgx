# Bucket Oblivious Sort (BOS) in C++

This repository contains a high-performance, concurrent C++20 implementation of **Bucket Oblivious Sort (BOS)**, designed for $O(N \log N)$ oblivious sorting within hardware enclaves like Intel SGX. 

## Overview

Oblivious sorting protects against side-channel attacks by ensuring that memory access patterns are strictly deterministic and independent of the input data. Traditional oblivious algorithms like Bitonic Sort achieve strong security but suffer from $O(N \log^2 N)$ complexity. 

This project explores a "doubly-oblivious" algorithm capable of processing massive arrays efficiently, by leveraging an Oblivious Random Permutation (ORP) network intertwined with localized oblivious sorting subroutines.

## Key Features

1.  **Concurrent Oblivious Random Permutation (ORP):** Distributes elements into buckets using a Butterfly network of `MergeSplit` operations. The routing logic is heavily parallelized using generalized thread pooling (`std::async`) to dispatch independent operations across cores.
2.  **Cryptographic Routing:** High-quality deterministic randomness is derived from the **OpenSSL cryptographic library (`RAND_bytes`)** to securely assign bucket routing destinations.
3.  **Localized Bitonic Sort:** Independent, side-channel resistant bitonic networks process elements within fixed-size buckets ($Z=512$).
4.  **Final Accumulation Sort:** A conventional data-independent merge sort reconstitutes the sorted contiguous output while masking boundary transitions among valid payloads and dummy variants.

## Build Instructions

Requires a C++20 compiler, CMake 3.16+, and OpenSSL.

```bash
mkdir build
cd build
cmake ..
make
```

## Running Tests

Comprehensive unit tests are included for all core primitives.

```bash
cd build
ctest --output-on-failure
```

Tests cover:
- `test_route_bit`: Bit manipulation logic.
- `test_bitonic`: Correctness of the bitonic sort network.
- `test_mergesplit`: Correctness of the MergeSplit logic.
- `test_orp`: Verifies output size and element preservation of the ORP.
- `test_bos`: Verifies the full Bucket Oblivious Sort.

## Benchmarking

The `bos_bench` executable allows sweeping parameters and testing empirical performance up to millions of records.

```bash
./bos_bench --n 65536 --Z 512 --payload 8 --trials 5 --csv results.csv
```

Supported `n`: Any integer (internally padded to a power of two).
Supported `Z`: Powers of two (optimal at 512).
Supported `payload`: Payload byte sizes (e.g., 8, 16, 64, 256).

## Security & Implementation Constraints

-   **Bucket Size (Z)**: Recommended $Z=512$. Provides optimal balance between network routing depth and localized $O(Z \log^2 Z)$ interior bitonic limits.
-   **Concurrency**: Single-enclave multi-threading relies on symmetric Butterfly boundaries which naturally support memory paging semantics found in SGX Enclave Page Caches (EPC).
-   **Constant-Time Execution**: Operations use arithmetic and XOR masking to avoid branch prediction side-channels. Advanced hardware deployment may further require assembly CMOV instructions.
