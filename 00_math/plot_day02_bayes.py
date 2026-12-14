#!/usr/bin/env python3
"""Day 2 plots: door belief over repeated readings, and the corridor posterior."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

door = load_csv("out/day02_door.csv")
cor = load_csv("out/day02_corridor.csv")

fig, (a1, a2) = plt.subplots(1, 2, figsize=(12, 4))
a1.plot(door["k"], door["bel_open"], "o-")
a1.set_ylim(0, 1.05)
a1.set_xlabel("number of 'open' readings")
a1.set_ylabel("bel(open)")
a1.set_title("Door belief: repeated evidence")
a1.grid(alpha=0.3)

w = 0.27
a2.bar(cor["cell"] - w, cor["prior"], w, label="prior")
a2.bar(cor["cell"], cor["likelihood"] / max(cor["likelihood"].sum(), 1e-12), w, label="likelihood (scaled)")
a2.bar(cor["cell"] + w, cor["posterior"], w, label="posterior")
a2.set_xlabel("cell")
a2.set_title("Corridor after seeing a door")
a2.legend()
a2.grid(alpha=0.3)
finish(fig, "out/day02_bayes.png")
