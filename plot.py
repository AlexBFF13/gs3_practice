# Log-log plot of timing files.
#   py plot.py sum.txt  eager et loop      (Linux: python3 plot.py ...)
#   py plot.py nested.txt lazy temp
# First argument: data file (first column n, then one column per method).
# Other arguments: the names of the methods, in column order.
# Saves <file>.png next to the data file.

import sys

import matplotlib.pyplot as plt
import numpy as np

data = np.loadtxt(sys.argv[1])
names = sys.argv[2:]
n = data[:, 0]

for k, name in enumerate(names):
    plt.loglog(n, data[:, k + 1], "o-", label=name)

# Asymptotic reference line O(n), dashed, through the last point of the last method.
last = data[-1, len(names)]
plt.loglog(n, last * n / n[-1], "k--", label="O(n)")

plt.xlabel("n")
plt.ylabel("time per evaluation (s)")
plt.legend()
plt.grid(True, which="both", alpha=0.3)
plt.savefig(sys.argv[1].replace(".txt", ".png"), dpi=150)
print("saved", sys.argv[1].replace(".txt", ".png"))
