# Bucket Oblivious Sort (BOS) in C++

This repository contains a baseline implementation of Bucket Oblivious Sort (BOS) designed for future SGX integration.

## Components

1.  **Bucket ORP**: Distributes elements into buckets using a Butterfly network of MergeSplit operations.
2.  **MergeSplit**: Obliviously sorts elements based on a routing bit to direct them to one of two output buckets.
3.  **Bitonic Sort**: Used as the underlying oblivious sorting network within buckets.
4.  **BOS**: Combines ORP with a final standard sort (since the output of ORP is a random permutation, a standard sort leaks only the element count, which is n).

## Build Instructions

Requires a C++20 compiler and CMake 3.16+.

```bash
mkdir build
cd build
cmake ..
make
```

## Running Tests

```bash
cd build
ctest --output-on-failure
```

Tests cover:
- `test_route_bit`: Bit manipulation logic.
- `test_bitonic`: Correctness of the bitonic sort network.
- `test_mergesplit`: Correctness of the MergeSplit logic.
- `test_orp`: Verifies output size and element preservation of the Oblivious Random Permutation.
- `test_bos`: Verifies the full Bucket Oblivious Sort.

## Benchmarking

The `bos_bench` executable allows sweeping parameters.

```bash
./bos_bench --n 65536 --Z 512 --payload 8 --trials 5 --csv results.csv
```

Supported `n`: Any integer (internally padded).
Supported `Z`: Powers of two.
Supported `payload`: 8, 16, 64, 256 (defaults to 8 if not matching).

## Implementation Details & Constraints

-   **Bucket Size (Z)**: Must be a power of two to simplify the bitonic sort and mergesplit logic in this baseline.
-   **Buckets (B)**: Automatically padded to the next power of two.
-   **Security**:
    -   This is a **baseline** implementation.
    -   Conditional swaps are implemented using XOR masking to avoid data-dependent branches, but compiler optimizations might still introduce side channels. For SGX, these must be verified or replaced with assembly/intrinsics (CMOV).
    -   RNG is `std::mt19937_64` for determinism in experiments; use a cryptographic RNG for real deployment.
-   **Overflow**: The implementation assumes Z is sufficient for the load factor. In a production ORP, one must analyze the failure probability or add a stash/restart mechanism. This baseline does not strictly enforce overflow checks beyond basic vector sizing.

## Future Work (SGX Port)

-   Replace `std::vector` with fixed-size arrays or SGX-friendly buffers to avoid heap allocations inside the enclave.
-   Use `sgx_read_rand`.
-   Verify constant-time execution for `conditional_swap_bytes`.
