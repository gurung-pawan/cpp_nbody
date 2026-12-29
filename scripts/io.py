import csv
from collections import defaultdict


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
