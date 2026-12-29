import matplotlib

matplotlib.use("QtAgg")

import matplotlib.animation as anim
import matplotlib.pyplot as plt

from .io import load_positions


def main():
    positions = load_positions("positions.csv")

    fig, ax = plt.subplots()

    ax.set_xlim(-18, 18)
    ax.set_ylim(-10, 10)

    ax.set_xlabel("X")
    ax.set_ylabel("Y")
    ax.set_title("N-Body Simulation")

    ids = list(positions.keys())

    scatter = ax.scatter([], [], s=50)

    n_frames = len(positions[ids[0]][0])

    def update(frame):
        coords = [(positions[id][0][frame], positions[id][1][frame]) for id in ids]

        scatter.set_offsets(coords)
        return (scatter,)

    animation = anim.FuncAnimation(fig, update, frames=n_frames, interval=0, blit=True)

    plt.show()


if __name__ == "__main__":
    main()
