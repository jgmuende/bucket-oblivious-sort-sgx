import pandas as pd
import matplotlib.pyplot as plt
import os

# Ensure results/ figures directory exists
os.makedirs('results/figures', exist_ok=True)

csv_path = 'results/experiments.csv'
if not os.path.exists(csv_path):
    print(f"Error: {csv_path} not found.")
    exit(1)

df = pd.read_csv(csv_path)

# --- Plot 1: Runtime vs. N ---
# Filter Z=512, PayloadBytes=8
df_n = df[(df['Z'] == 512) & (df['PayloadBytes'] == 8)].copy()
# Group by N, taking the mean over trials
df_n_mean = df_n.groupby('N')[['ORP_ms', 'Sort_ms', 'Total_ms']].mean().reset_index()

plt.figure(figsize=(8, 5))
plt.plot(df_n_mean['N'], df_n_mean['ORP_ms'] / 1000, marker='o', label='ORP Phase')
plt.plot(df_n_mean['N'], df_n_mean['Sort_ms'] / 1000, marker='s', label='Local Sort Phase')
plt.plot(df_n_mean['N'], df_n_mean['Total_ms'] / 1000, marker='^', label='Total Runtime')
plt.xscale('log', base=2)
plt.yscale('log', base=10)
plt.xlabel('Number of Elements (N)')
plt.ylabel('Runtime (seconds)')
plt.title('BOS Runtime vs. Dataset Size (N)')
plt.legend()
plt.grid(True, which="both", ls="--", alpha=0.5)
plt.savefig('results/figures/runtime_vs_N.png', dpi=300, bbox_inches='tight')
plt.close()

# --- Plot 2: Total Runtime vs. Z ---
# Filter N=1048576, PayloadBytes=8
df_z = df[(df['N'] == 1048576) & (df['PayloadBytes'] == 8)].copy()
df_z_mean = df_z.groupby('Z')['Total_ms'].mean().reset_index()

plt.figure(figsize=(8, 5))
plt.plot(df_z_mean['Z'], df_z_mean['Total_ms'] / 1000, marker='o', color='purple')
plt.xscale('log', base=2)
plt.xlabel('Bucket Size (Z)')
plt.ylabel('Total Runtime (seconds)')
plt.title('BOS Runtime vs. Bucket Size (Z)')
plt.grid(True, ls="--", alpha=0.5)
plt.savefig('results/figures/runtime_vs_Z.png', dpi=300, bbox_inches='tight')
plt.close()

# --- Plot 3: Total Runtime vs. Payload Size ---
# Filter N=1048576, Z=512
df_p = df[(df['N'] == 1048576) & (df['Z'] == 512)].copy()
df_p_mean = df_p.groupby('PayloadBytes')['Total_ms'].mean().reset_index()

plt.figure(figsize=(8, 5))
plt.plot(df_p_mean['PayloadBytes'], df_p_mean['Total_ms'] / 1000, marker='o', color='green')
plt.xlabel('Payload Size (Bytes)')
plt.ylabel('Total Runtime (seconds)')
plt.title('BOS Runtime vs. Payload Size')
plt.grid(True, ls="--", alpha=0.5)
plt.savefig('results/figures/runtime_vs_Payload.png', dpi=300, bbox_inches='tight')
plt.close()

print("Plots generated successfully in results/figures/")
