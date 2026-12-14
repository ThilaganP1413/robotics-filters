#!/usr/bin/env python3
"""Day 5 plots: correlated samples with 1/2/3-sigma ellipses, and the transformed cloud."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

s = load_csv("out/day05_samples.csv")
e = load_csv("out/day05_ellipse.csv")

fig, (a1, a2) = plt.subplots(1, 2, figsize=(12, 5))
a1.plot(s["x"], s["y"], ".", ms=2, alpha=0.4, label="x = mu + L z")
for k in (1, 2, 3):
    m = e["k"] == k
    a1.plot(e["x"][m], e["y"][m], "-", lw=2, label=f"{k}σ")
a1.set_title("N(mu, Sigma) samples and ellipses")
a2.plot(s["tx"], s["ty"], ".", ms=2, alpha=0.4, color="tab:green", label="y = A x")
a2.set_title("After linear transform A")
for ax in (a1, a2):
    ax.set_aspect("equal")
    ax.grid(alpha=0.3)
    ax.legend()
finish(fig, "out/day05_mvn.png")
