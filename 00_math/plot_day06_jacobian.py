#!/usr/bin/env python3
"""Day 6 plot: sin(x) vs its 1st/2nd-order Taylor approximations around x0 = 0.5."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

d = load_csv("out/day06_taylor.csv")
fig, (a1, a2) = plt.subplots(1, 2, figsize=(12, 4))
a1.plot(d["x"], d["f"], "k-", lw=2, label="sin(x)")
a1.plot(d["x"], d["taylor1"], "--", label="1st order (linearization)")
a1.plot(d["x"], d["taylor2"], ":", label="2nd order")
a1.axvline(0.5, color="gray", lw=0.8)
a1.set_ylim(-1.5, 1.5)
a1.legend()
a1.set_title("Taylor approximations around x0 = 0.5")
a2.semilogy(d["x"], abs(d["f"] - d["taylor1"]) + 1e-16, label="|error| 1st")
a2.semilogy(d["x"], abs(d["f"] - d["taylor2"]) + 1e-16, label="|error| 2nd")
a2.axvline(0.5, color="gray", lw=0.8)
a2.legend()
a2.set_title("Error grows away from x0")
for ax in (a1, a2):
    ax.grid(alpha=0.3)
finish(fig, "out/day06_taylor.png")
