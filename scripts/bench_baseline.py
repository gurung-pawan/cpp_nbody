import statistics
import subprocess
from pathlib import Path

import matplotlib.pyplot as plt

STEPS = 100

test_N = [x for x in range(100, 4000, 500)]
binary = Path("build") / "release" / "nbody"
save_file_dir = Path("data")
save_png_dir = Path("plots")
data_per_n = {}


def save_to_png():
    save_png_dir.mkdir(parents=True, exist_ok=True)

    n = list(data_per_n.keys())
    f = [data["median_ms_per_step"] for data in data_per_n.values()]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5), sharex=True)
    ax1.plot(n, f, "o-", label="Data")
    ax1.set_xlabel("n")
    ax1.set_ylabel("median time per step (ms)")
    ax1.set_title("Linear Scale")
    ax1.grid(True, alpha=0.3)
    ax1.legend()

    ax2.loglog(n, f, "o-", label="Data")
    ax2.set_xlabel("n")
    ax2.set_ylabel("median time per step (ms)")
    ax2.set_title("Log-Log Scale")
    ax2.grid(True, which="both", alpha=0.3)
    ax2.legend()

    plt.tight_layout()
    fig.savefig(save_png_dir / "baseline_n2.png", dpi=150, bbox_inches="tight")
    plt.close(fig)


def save_to_file():
    save_file_dir.mkdir(parents=True, exist_ok=True)
    with open(save_file_dir / "baseline_n2.csv", "w") as file:
        file.write("n,steps,median_ms_per_step,min_ms,max_ms\n")
        for n, data in data_per_n.items():
            steps = data["steps"]
            mmps = data["median_ms_per_step"]
            min_ms = data["min_ms"]
            max_ms = data["max_ms"]
            file.write(f"{n},{steps},{mmps},{min_ms},{max_ms}\n")


def run_once(n: int, steps: int) -> float:
    proc = subprocess.run(
        [binary, "--no-csv", "--timed", "--steps", str(steps), "--n", str(n)],
        capture_output=True,
        text=True,
        check=True,
    )

    line = proc.stdout.strip().splitlines()[-1]
    kv = dict(item.split("=") for item in line.split(","))
    return float(kv["ms_per_step"])


def run_all() -> None:
    for n in test_N:
        run_once(n, STEPS)  # dummy run
        times = []
        for _ in range(3):
            times.append(run_once(n, STEPS))

        mmps = statistics.median(times)
        min_ms = min(times)
        max_ms = max(times)

        data_per_n[n] = {
            "steps": STEPS,
            "median_ms_per_step": mmps,
            "min_ms": min_ms,
            "max_ms": max_ms,
        }
        print(f"=== Success N: {n} ===")
        print(f"\tSteps: {STEPS}")
        print(f"\tMedian per step (ms): {mmps}")
        print(f"\tMinumum per step (ms): {min_ms}")
        print(f"\tMaximum per step (ms): {max_ms}")


def print_all() -> None:
    for n, data in data_per_n.items():
        print(f"N={n},median_ms_per_step={data['median_ms_per_step']}")


def main():
    run_all()
    print_all()
    save_to_file()
    save_to_png()


if __name__ == "__main__":
    main()
