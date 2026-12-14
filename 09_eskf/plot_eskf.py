#!/usr/bin/env python3
"""ESKF plots: path + GPS, position/attitude errors with ±3σ, bias estimates, |q|."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

d = load_csv(next((a for a in sys.argv[1:] if not a.startswith("--")), "out/09_eskf.csv"))
t = d["t"]
gps = d["has_gps"] > 0
outage = (t >= 60) & (t < 75)


def wrap(a):
    return (a + np.pi) % (2 * np.pi) - np.pi


fig = plt.figure(figsize=(16, 11))
ax = fig.add_subplot(3, 3, 1)
ax.plot(d["gps_x"][gps], d["gps_y"][gps], ".", ms=2, color="gray", label="GPS")
ax.plot(d["px_true"], d["py_true"], "k-", label="truth")
ax.plot(d["px_est"], d["py_est"], "-", lw=1, label="ESKF")
ax.plot(d["px_est"][outage], d["py_est"][outage], "r-", lw=2, label="during outage")
ax.set_aspect("equal")
ax.legend(fontsize=7)
ax.set_title("top view")

for i, c in enumerate("xyz"):
    a = fig.add_subplot(3, 3, 2 + i)
    e = d[f"p{c}_est"] - d[f"p{c}_true"]
    s = 3 * d[f"sig_p{c}"]
    a.plot(t, e, lw=0.8)
    a.plot(t, s, "r--", lw=0.8)
    a.plot(t, -s, "r--", lw=0.8)
    a.axvspan(60, 75, color="red", alpha=0.08)
    a.set_title(f"p{c} error [m] (±3σ)")

for i, ang in enumerate(("roll", "pitch", "yaw")):
    a = fig.add_subplot(3, 3, 5 + i)
    e = np.degrees(wrap(d[f"{ang}_est"] - d[f"{ang}_true"]))
    s = 3 * np.degrees(d[f"sig_{ang}"])
    a.plot(t, e, lw=0.8)
    a.plot(t, s, "r--", lw=0.8)
    a.plot(t, -s, "r--", lw=0.8)
    a.set_title(f"{ang} error [deg] (±3σ ~ local δθ)")

a = fig.add_subplot(3, 3, 8)
for c, col in zip("xyz", ("tab:blue", "tab:orange", "tab:green")):
    a.plot(t, d[f"ba{c}_true"], ":", color=col)
    a.plot(t, d[f"ba{c}_est"], "-", color=col, label=f"ba{c}")
a.set_title("accel bias (dotted = true)")
a.legend(fontsize=7)
a = fig.add_subplot(3, 3, 9)
for c, col in zip("xyz", ("tab:blue", "tab:orange", "tab:green")):
    a.plot(t, d[f"bg{c}_true"], ":", color=col)
    a.plot(t, d[f"bg{c}_est"], "-", color=col, label=f"bg{c}")
a.set_title(f"gyro bias (dotted = true)   max | |q|-1 | = {np.max(np.abs(d['qnorm'] - 1)):.1e}")
a.legend(fontsize=7)
for a in fig.axes:
    a.grid(alpha=0.3)
finish(fig, "out/09_eskf.png")
