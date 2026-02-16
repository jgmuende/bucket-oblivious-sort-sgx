# Bucket Oblivious Sort (BOS) Algorithm Usage & Explanation

Bucket Oblivious Sort (BOS) is an algorithm designed to sort an array of elements while hiding the access patterns from an adversary who can observe memory accesses (e.g., a compromised operating system observing an SGX enclave).

Traditional sorting algorithms (like Quicksort or Heapsort) have data-dependent access patterns. By observing which elements are swapped or accessed, an attacker can infer the values of the keys. BOS prevents this.

## Core Implementation Concept

The BOS approach implemented in this project consists of two main phases:
1.  **Oblivious Random Permutation (ORP)**: Randomly permutes the input elements (real + dummies) so that their final positions are uniformly random.
2.  **Local Sort**: Since the data is now randomly mixed, we can simply sort it using a standard non-oblivious sort (like `std::sort` or `std::stable_sort`) without leaking information about the original order, provided we treat all elements uniformly during the ORP phase.

### Phase 1: Bucket Oblivious Random Permutation (ORP)

The goal of ORP is to move every element to a random destination bucket without revealing where any specific element is going.

**Key Parameters:**
*   $N$: Number of real elements.
*   $Z$: Capacity of each bucket (fixed size). All operations process full buckets.
*   $B$: Number of buckets, such that $B \times Z \ge N$. $B$ is a power of two.

**Steps:**

1.  **Initialization**:
    *   The input is padded with "dummy" elements until the total size fills $B$ buckets of size $Z$.
    *   Each element (real and dummy) is assigned a **random destination bucket** index $d \in [0, B-1]$.

2.  **Butterfly Routing Network**:
    *   The buckets are organized into a butterfly network (similar to a Fast Fourier Transform structure).
    *   The network has $\log_2 B$ stages.
    *   In each stage $s$, buckets are paired up based on the $s$-th bit of their indices.
    *   A **MergeSplit** operation is performed on each pair of buckets.

3.  **MergeSplit Operation**:
    *   **Input**: Two buckets, $Input_0$ and $Input_1$, each of size $Z$.
    *   **Merge**: Combine them into a temporary buffer $T$ of size $2Z$.
    *   **Sort (Oblivious)**: Sort $T$ using a **Bitonic Sort Network** based on a specific routing bit.
        *   At stage $s$ (going from MSB to LSB), we examine the $s$-th bit of an element's *assigned destination*.
        *   If the bit is 0, the element "wants" to go to the lower-indexed bucket.
        *   If the bit is 1, it "wants" to go to the higher-indexed bucket.
    *   **Split**: The first $Z$ elements of the sorted $T$ become $Output_0$, and the remaining $Z$ become $Output_1$.
    *   *Result*: Elements are routed closer to their random destinations.

4.  **Final Local Permutation**:
    *   After $\log_2 B$ stages of MergeSplit, every element has theoretically reached its random destination bucket (assuming no overflow, see below).
    *   A final oblivious shuffle (using Bitonic sort with random keys) is performed *within* each bucket to hide the order in which items arrived.

### Phase 2: Final Sort

After ORP, the array is a random permutation of the inputs.
*   We run `std::stable_sort` on the entire array.
*   The comparator places real elements before dummy elements, and then sorts by `Key`.
*   Since the input to `std::sort` is random, the memory access patterns of `std::sort` are uncorrelated with the original input values.
*   The final output is the top $N$ elements.

## Security Properties

1.  **Data Independence**:
    *   The **MergeSplit** logic uses Bitonic Sort, which is a sorting network. Its comparison sequence is fixed and does not depend on data values.
    *   Conditional swaps are implemented using arithmetic/logic operations (XOR masking) rather than branching `if` statements.

2.  **Access Pattern Hiding**:
    *   Global movements are determined by the random destinations, not the keys.
    *   Since destinations are chosen uniformly at random, the routing pattern reveals nothing about the keys.

## Overflow & Failure Probability

A critical constraint of Bucket Oblivious Sort is **bucket overflow**.
*   We assign destinations randomly.
*   Balls-into-bins theory suggests that some buckets might receive more than $Z$ elements.
*   In this baseline implementation, if a bucket receives more than $Z$ items destined for it, the extra items are effectively "stuck" in the wrong bucket (or evicted if we strictly dropped them).
*   However, the MergeSplit guarantees that *if* there is space, the element moves correctly.
*   To minimize failure, $Z$ is chosen to be sufficiently large (e.g., $Z \approx O(\log N)$ or satisfying a statistical security parameter).
