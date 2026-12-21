import matplotlib.pyplot as plt

sizes = []
selection_times = []
quick_times = []

with open("tests/time.txt", "r") as file:
    for line in file:
        size, selection, quick = line.strip().split(",")
        sizes.append(int(size))
        selection_times.append(float(selection))
        quick_times.append(float(quick))

plt.plot(sizes, selection_times, marker="o", label="SelectionSort")
plt.plot(sizes, quick_times, marker="o", label="QuickSort")

plt.xlabel("Количество элементов")
plt.ylabel("Время выполнения (с)")
plt.title("Сравнение методов сортировки")

plt.legend()
plt.grid(True)
plt.show()