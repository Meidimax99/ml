
import sys
import pandas as pd
import matplotlib.pyplot as plt

if len(sys.argv) != 3:
    print(f"Usage: {sys.argv[0]} <datafile>")
    sys.exit(1)

filename = sys.argv[1]
N = int(sys.argv[2])
# Load data (whitespace-separated)
df = pd.read_csv(filename, sep=r"\s+")

df_ds = df.groupby(df.index // N).mean()

x = df_ds.iloc[:, 0]
ys = df_ds.iloc[:, 1:]
# x = df.iloc[:, 0]      # Pos
# ys = df.iloc[:, 1:]    # Other columns

plt.figure(figsize=(12, 6))

for col in ys.columns:
    plt.plot(x, ys[col], label=col, drawstyle="default")

plt.xlabel("Pos")
plt.ylabel("Value")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.show()
