# Week 6 Progress Report

**Project Title:** Doubly-Obliviousness / Hardware Enclaves – Oblivious Sorting
**Team Members:** John Gmuender
**Date:** February 15, 2026

## 1. Problem Definition
The core problem addressed by this project is the efficient and secure sorting of large datasets within hardware enclaves like Intel SGX. Standard sorting algorithms (e.g., QuickSort) reveal data access patterns, which can leak sensitive information through side-channel attacks. Traditional oblivious sorting algorithms (e.g., Bitonic Sort) hide access patterns but scale poorly ($O(n \log^2 n)$), making them impractical for large datasets. This project aims to implement **Bucket Oblivious Sort (BOS)**, a doubly-oblivious algorithm that combines an Oblivious Random Permutation (ORP) with localized non-oblivious sorting to achieve better scalability ($O(n \log n)$) while maintaining strong security guarantees.

## 2. Progress Summary

### Literature Review & Analysis
We have completed a thorough review of the foundational papers: "Bucket Oblivious Sort" and "Distributed & Scalable Oblivious Sorting and Shuffling" (ePrint 2024/627). From the latter, we identified critical optimizations for the "DBUCKET" (Distributed Bucket) variant, specifically focusing on distributed oblivious shuffling and parallel bucketing, which are crucial for scaling beyond simple enclave limitations.

### Implementation Progress
We successfully implemented the baseline **Bucket Oblivious Sort (BOS)** pipeline in C++20. Key components include:
*   **Oblivious Random Permutation (ORP):** Implemented using a Butterfly Network of `MergeSplit` operations to randomly distribute elements into buckets.
*   **MergeSplit Primitive:** A verified building block for oblivious routing.
*   **Bitonic Sort Network:** Used for sorting within individual buckets ($Z=512$).
*   **Bucket Structure:** Designed to handle real and dummy elements securely.

### Preliminary Benchmarking
We developed a benchmarking harness (`bos_bench`) to evaluate the baseline performance.
*   **Test Case:** Sorting $N=65,536$ elements with bucket size $Z=512$.
*   **Results (Average over 5 trials):**
    *   **ORP Phase:** ~6,000 ms
    *   **Local Sort Phase:** ~130 ms
    *   **Total Time:** ~6.13 seconds
The results confirm the correctness of the implementation and highlight that the ORP phase is the current bottleneck, aligning with our plan to focus on optimizing the shuffle mechanism.

### Evaluation Against Timeline
We are **on track** with the proposed timeline. By Week 6, we planned to finish the baseline implementation and identify optimizations. Both objectives have been met. The codebase is stable, verified with unit tests, and ready for SGX integration.

## 3. Updated Timeline (Weeks 7-10)

*   **Week 7 (Feb 17 – Feb 23): SGX Integration**
    *   Port the verified C++ baseline into the Intel SGX Enclave environment (Simulation Mode).
    *   Measure enclave initialization overhead using the existing benchmark harness.
    *   Debug potential EPC (Enclave Page Cache) paging issues.

*   **Week 8 (Feb 24 – Mar 1): Optimization & Large-Scale Evaluation**
    *   Implement "DBUCKET" optimizations: Parallelize the `MergeSplit` stages to simulate multi-enclave processing.
    *   Implement the optimized oblivious shuffle to reduce the ORP bottleneck.
    *   Run scalability experiments with larger datasets ($N=2^{20}$ to $2^{22}$).

*   **Week 9 (Mar 2 – Mar 8): Analysis and Report Writing**
    *   Analyze experimental results, comparing baseline vs. optimized SGX performance.
    *   Generate performance graphs (Runtime vs. N, Overhead vs. N).
    *   Draft the final report on security guarantees and performance.

*   **Week 10 (Mar 9 – Mar 15): Finalization**
    *   Final code cleanup and documentation.
    *   Prepare final presentation.
    *   Submit final project deliverables.

## 4. TODO List
1.  **[High Priority]** Port `mergesplit` and `bucket_orp` to SGX trusted library.
2.  Implement multi-threaded support for `MergeSplit` stages (Simulating distributed execution).
3.  Optimize `Bucket` memory layout to minimize cache misses in SGX.
4.  Run full-scale experiments up to $N=4,194,304$ ($2^{22}$).

## 5. Challenges and Open Questions
*   **SGX EPC Paging:** Large datasets ($N \ge 2^{22}$) will likely exceed the Enclave Page Cache size, causing expensive paging. We need to verify if our "DBUCKET" locality optimizations sufficiently mitigate this or if further tuning is required.
*   **Random Number Generation inside SGX:** Ensuring cryptographic randomness (`sgx_read_rand`) without bottlenecking the ORP phase is a potential challenge we are investigating.
*   **Distributed Shuffle Complexity:** Implementing the fully optimized "Distributed Shuffle" logic from the 2024 paper is complex; we may need to fall back to a simplified parallel version if integration proves too time-consuming.

## 6. Git Repository
[https://github.com/jgmuende/bucket-oblivious-sort-sgx](https://github.com/jgmuende/bucket-oblivious-sort-sgx)
