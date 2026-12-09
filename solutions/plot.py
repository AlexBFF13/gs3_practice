# Solution plot: same as ../plot.py, plus asymptotic reference lines.
#   py plot.py sum.txt eager et loop --ref 1
#   py plot.py nested.txt lazy temp --ref 3 2
# --ref p1 p2 ...: dashed lines c * n^p; line k goes through the last point of
# method k (so the slope can be compared where n is large).

import sys

import matplotlib.pyplot as plt
import numpy as np

args = sys.argv[1:]
refs = []
if "--ref" in args:
    k = args.index("--ref")
    refs = [float(p) for p in args[k + 1:]]
    args = args[:k]

data = np.loadtxt(args[0])
names = args[1:]
n = data[:, 0]

for k, name in enumerate(names):
    plt.loglog(n, data[:, k + 1], "o-", label=name)

styles = ["k--", "k:", "k-."]
for k, p in enumerate(refs):
    col = 1 + min(k, len(names) - 1)
    c = data[-1, col] / n[-1] ** p
    plt.loglog(n, c * n ** p, styles[k % 3], label=f"O(n^{p:g})")

plt.xlabel("n")
plt.ylabel("time per evaluation (s)")
plt.legend()
plt.grid(True, which="both", alpha=0.3)
out = args[0].replace(".txt", ".png")
plt.savefig(out, dpi=110)
print("saved", out)
