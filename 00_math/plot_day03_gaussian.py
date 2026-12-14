#!/usr/bin/env python3
"""Day 3 plots: histogram vs pdf, and the Gaussian product (KF update)."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

s = load_csv("out/day03_samples.csv")["value"]
p = load_csv("out/day03_product.csv")

fig, (a1, a2) = plt.subplots(1, 2, figsize=(12, 4))
if len(s):
    a1.hist(s, bins=80, density=True, alpha=0.6, label="samples")
    mu, var = s.mean(), s.var(ddof=1)
    x = np.linspace(s.min(), s.max(), 300)
    a1.plot(x, np.exp(-(x - mu) ** 2 / (2 * var)) / np.sqrt(2 * np.pi * var), "r-", label="N(mean, var) fit")
    a1.legend()
else:
    a1.text(0.5, 0.5, "no samples yet (Exercise 1 TODO)", ha="center", transform=a1.transAxes)
a1.set_title("Samples vs Gaussian pdf")
a1.grid(alpha=0.3)

a2.plot(p["x"], p["prior"], label="prior N(10,4)")
a2.plot(p["x"], p["meas"], label="measurement N(12,1)")
dx = p["x"][1] - p["x"][0]
area = p["product_numeric"].sum() * dx
a2.plot(p["x"], p["product_numeric"] / area if area > 0 else p["product_numeric"], lw=3, alpha=0.5,
        label="product (numeric)")
a2.plot(p["x"], p["product_closed"], "k--", label="product (closed form)")
a2.set_title("Product of Gaussians = KF update")
a2.legend()
a2.grid(alpha=0.3)
finish(fig, "out/day03_gaussian.png")
