"""Plot helpers for the 2-D landmark robot (EIF, EKF, UKF, MCL).

Expects the column set from common/robot2d_sim.hpp::robot2d_csv_header():
  t, x_true, y_true, th_true, x_est, y_est, th_est, var_x, cov_xy, var_y, var_th, nees
"""
import numpy as np


def wrap(a):
    return (a + np.pi) % (2 * np.pi) - np.pi


def cov_ellipse(mx, my, vxx, vxy, vyy, k=3.0, n=60):
    """Points of the k-sigma ellipse of a 2x2 covariance."""
    S = np.array([[vxx, vxy], [vxy, vyy]])
    vals, vecs = np.linalg.eigh(S)
    vals = np.clip(vals, 0, None)
    t = np.linspace(0, 2 * np.pi, n)
    circle = np.stack([np.cos(t), np.sin(t)])
    pts = vecs @ (k * np.sqrt(vals)[:, None] * circle)
    return mx + pts[0], my + pts[1]


def errors(d):
    return d["x_est"] - d["x_true"], d["y_est"] - d["y_true"], wrap(d["th_est"] - d["th_true"])


def rmse(d):
    ex, ey, eth = errors(d)
    return np.sqrt(np.mean(ex**2 + ey**2)), np.sqrt(np.mean(eth**2))


def plot_trajectory(ax, d, landmarks=None, label="estimate", ellipse_every=50, color=None):
    ax.plot(d["x_true"], d["y_true"], "k-", lw=1, label="truth")
    line, = ax.plot(d["x_est"], d["y_est"], "-", lw=1.2, label=label, color=color)
    if ellipse_every:
        for i in range(0, len(d["t"]), ellipse_every):
            ex, ey = cov_ellipse(d["x_est"][i], d["y_est"][i], d["var_x"][i], d["cov_xy"][i], d["var_y"][i])
            ax.plot(ex, ey, "-", lw=0.6, color=line.get_color(), alpha=0.6)
    if landmarks is not None:
        ax.plot(landmarks["x"], landmarks["y"], "r^", ms=8, label="landmarks")
    ax.set_aspect("equal")
    ax.set_xlabel("x [m]")
    ax.set_ylabel("y [m]")
    ax.grid(alpha=0.3)
    ax.legend(loc="upper right", fontsize=8)


def plot_errors(axes, d, label="", color=None):
    """axes: 3 axes for x, y, theta error with +/-3 sigma bounds."""
    t = d["t"]
    for ax, e, var, name in zip(axes, errors(d), (d["var_x"], d["var_y"], d["var_th"]),
                                ("x err [m]", "y err [m]", "θ err [rad]")):
        line, = ax.plot(t, e, lw=1, label=label or None, color=color)
        s = 3 * np.sqrt(np.clip(var, 0, None))
        ax.plot(t, s, "--", lw=0.8, color=line.get_color())
        ax.plot(t, -s, "--", lw=0.8, color=line.get_color())
        ax.set_ylabel(name)
        ax.grid(alpha=0.3)
    axes[-1].set_xlabel("t [s]")
