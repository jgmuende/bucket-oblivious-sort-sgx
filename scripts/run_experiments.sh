#!/bin/bash

# Create a results directory
mkdir -p results
CSV_FILE="results/experiments.csv"

# Initialize CSV with headers
echo "N,Z,PayloadBytes,Trial,ORP_ms,Sort_ms,Total_ms" > "$CSV_FILE"

# Define the build executable path
BENCH="./build/bos_bench"

if [ ! -f "$BENCH" ]; then
    echo "Error: bos_bench not found. Please compile it first."
    exit 1
fi

echo "--- Running N Sweep ---"
# N from 2^16 to 2^22
for N in 65536 131072 262144 524288 1048576 2097152 4194304; do
    echo "N=$N, Z=512, Payload=8"
    trials=3
    if [ "$N" -ge 4194304 ]; then
        trials=1
    fi
    $BENCH --n $N --Z 512 --payload 8 --trials $trials --csv "$CSV_FILE"
done

echo "--- Running Z Sweep ---"
# N=2^20 (1048576), Z in 128, 256, 512, 1024
for Z in 128 256 512 1024; do
    # Skip Z=512 since we already did it in the N sweep
    if [ "$Z" -eq 512 ]; then
        continue
    fi
    echo "N=1048576, Z=$Z, Payload=8"
    $BENCH --n 1048576 --Z $Z --payload 8 --trials 3 --csv "$CSV_FILE"
done

echo "--- Running Payload Sweep ---"
# N=2^20 (1048576), Z=512, Payload in 8, 16, 64, 256
for P in 16 64 256; do
    echo "N=1048576, Z=512, Payload=$P"
    $BENCH --n 1048576 --Z 512 --payload $P --trials 3 --csv "$CSV_FILE"
done

echo "Experiments completed. Results saved to $CSV_FILE"
