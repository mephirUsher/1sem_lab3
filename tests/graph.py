import numpy as np
import matplotlib.pyplot as plt

sizes, selection, quick = np.loadtxt("tests/time.txt", delimiter=",", unpack=True)

n = np.unique(sizes)
x = np.linspace(0, max(n), 501)

selection_avg = []
quick_avg = []

for size in n:
    selection_avg.append(np.mean(selection[sizes == size]) * 1000)
    quick_avg.append(np.mean(quick[sizes == size]) * 1000)

square = n ** 2
logarithm = n * np.log2(np.maximum(n, 1))

c1 = np.sum(square * selection_avg) / np.sum(square ** 2)
c2 = np.sum(logarithm * quick_avg) / np.sum(logarithm ** 2)

plt.figure(figsize=(11, 7))

plt.plot(x, c1 * x ** 2, "--", color="tab:blue", label="Теория: c₁·n²")
plt.plot(x, c2 * x * np.log2(np.maximum(x, 1)), "--",
         color="tab:red", label="Теория: c₂·n·log₂ n")

plt.scatter(n, selection_avg, color="tab:blue", s=46,
            label="Прямой выбор", zorder=3)
plt.scatter(n, quick_avg, color="tab:red", s=38,
            label="Быстрая сортировка", zorder=3)

plt.title("Прямой выбор и быстрая сортировка", fontsize=15)
plt.xlabel("Количество элементов", fontsize=12)
plt.ylabel("Время одной сортировки, мс", fontsize=12)
plt.xlim(left=0)
plt.ylim(bottom=0)
plt.grid(alpha=0.3)
plt.legend(loc="upper left", fontsize=11)
plt.tight_layout()
plt.show()
