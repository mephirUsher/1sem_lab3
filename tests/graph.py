import numpy as np
import matplotlib.pyplot as plt

sizes, selection, quick = np.loadtxt("tests/time.txt", delimiter=",", unpack=True)

n = np.unique(sizes)
x = np.linspace(min(n), max(n), 500)


def draw(times, color, name, model, curve, formula):
    avg = []
    errors = []

    for size in n:
        values = times[sizes == size] * 1000
        avg.append(np.mean(values))

        if len(values) > 1:
            error = np.std(values, ddof=1) / np.sqrt(len(values))
        else:
            error = np.nan

        errors.append(error)

    c = np.sum(model * avg) / np.sum(model ** 2)
    plt.plot(x, c * curve, "--", color=color, label=formula)

    A = np.column_stack((model, n, np.ones(len(n))))
    a, b, d = np.linalg.lstsq(A, avg, rcond=None)[0]

    y = a * curve + b * x + d

    plt.plot(x, y, color=color,
        label=name + " — по замерам")

    plt.errorbar(n, avg, yerr=np.array(errors), fmt="o", capsize=4,
                 color=color, label=name)


plt.figure(figsize=(11, 7))

draw(selection, "tab:blue", "Прямой выбор",
     n ** 2, x ** 2, "Теория: c₁·n²")

draw(quick, "tab:red", "Быстрая сортировка",
     n * np.log2(n), x * np.log2(x), "Теория: c₂·n·log₂ n")

plt.title("Случайный ряд: прямой выбор и быстрая сортировка")
plt.xlabel("Количество элементов")
plt.ylabel("Время одной сортировки, мс")
plt.xlim(left=0)
plt.ylim(bottom=0)
plt.grid(alpha=0.3)
plt.legend(loc="upper left")
plt.tight_layout()
plt.show()
