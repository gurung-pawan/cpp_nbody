import statistics
import subprocess

STEPS = 100

test_N = [200, 500, 1000, 2000, 4000]
binary = "build/release/nbody"
time_per_n = {}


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
        for i in range(3):
            times.append(run_once(n, STEPS))
        time_per_n[n] = statistics.median(times)


def print_all() -> None:
    for n, time in time_per_n.items():
        print(f"N={n},time={time}")


def main():
    run_all()
    print_all()


if __name__ == "__main__":
    main()
