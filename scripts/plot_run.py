import csv
from collections import defaultdict
from pathlib import Path

import matplotlib.pyplot as plt


def load_positions(path: str):
    """Group (x, y) history by body id."""
    trails = defaultdict(lambda: ([], []))  # id -> (xs, ys)
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            body_id = int(row["id"])
            xs, ys = trails[body_id]
            xs.append(float(row["x"]))
            ys.append(float(row["y"]))
    return trails


def load_energy(path: str):
    steps, energies = [], []
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            steps.append(int(row["step"]))
            energies.append(float(row["energy"]))
    return steps, energies


def plot_trails(trails, out_path: Path, highlight_id: int = 0):
    fig, ax = plt.subplots(figsize=(8, 8))

    for body_id, (xs, ys) in trails.items():
        if body_id == highlight_id:
            ax.plot(
                xs,
                ys,
                color="crimson",
                linewidth=1.8,
                label=f"Body {highlight_id} (ejected)",
                zorder=4,
            )
            ax.scatter(xs[0], ys[0], color="crimson", marker="o", s=45, zorder=5)
            ax.scatter(xs[-1], ys[-1], color="crimson", marker="x", s=70, zorder=5)
        else:
            ax.plot(xs, ys, color="steelblue", alpha=0.25, linewidth=0.8)
            ax.scatter(xs[0], ys[0], color="green", s=12, alpha=0.6)
            ax.scatter(xs[-1], ys[-1], color="navy", s=14, alpha=0.8)

    # Dummy points for clean legend
    ax.scatter([], [], color="green", s=18, label="Start (step 0)")
    ax.scatter([], [], color="navy", s=18, label="End (final step)")

    ax.set_title("50-Body Gravitational Collapse (Trails)")
    ax.set_xlabel("x")
    ax.set_ylabel("y")
    ax.set_aspect("equal", adjustable="box")  # keeps orbits circular, not stretched
    ax.grid(True, alpha=0.3)
    ax.legend()

    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def plot_energy(steps, energies, out_path: Path):
    e0 = energies[0]
    rel_drift = [abs(e - e0) / abs(e0) for e in energies]

    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 6), sharex=True)

    ax1.plot(steps, energies, color="darkorange", linewidth=1.0, label="Total Energy E")
    ax1.axhline(
        e0, color="black", linestyle="--", linewidth=0.9, label=f"Initial E0 = {e0:.4f}"
    )
    ax1.set_ylabel("Energy E")
    ax1.set_title("Energy Conservation Over Time")
    ax1.grid(True, alpha=0.3)
    ax1.legend()

    ax2.plot(steps, rel_drift, color="purple", linewidth=1.0)
    ax2.set_xlabel("Step")
    ax2.set_ylabel("|E - E0| / |E0|")
    ax2.set_title("Relative Energy Drift")
    ax2.grid(True, alpha=0.3)

    fig.tight_layout()
    fig.savefig(out_path, dpi=150)
    plt.close(fig)


def main():
    out_dir = Path("plots")
    out_dir.mkdir(exist_ok=True)

    trails = load_positions("positions.csv")
    steps, energies = load_energy("energy.csv")

    plot_trails(trails, out_dir / "trails.png", highlight_id=49)
    plot_energy(steps, energies, out_dir / "energy.png")
    print(f"Saved {out_dir / 'trails.png'} and {out_dir / 'energy.png'}")


if __name__ == "__main__":
    main()
