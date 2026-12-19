import random
import subprocess
import matplotlib.pyplot as plt

sizes = [5, 10, 1000, 5000, 7500, 10000, 15000, 30000]

for n in sizes:
    filename = f"test_{n}.txt"
    nums = [str(random.randint(-100000, 100000)) for _ in range(n)]
    with open(filename, "w", encoding="utf-8") as f:
        f.write(" ".join(nums) + "\n")

subprocess.run(["cc", "benchmark.c", "stack.c", "sorting.c", "file_work.c", "-o", "benchmark.out"], check=True)
subprocess.run(["./benchmark.out"], check=True)

x_sizes = []
y_insertion = []
y_merge = []

with open("results.txt", "r", encoding="utf-8") as f:
    for line in f:
        parts = line.split()
        if len(parts) == 3:
            x_sizes.append(int(parts[0]))
            y_insertion.append(float(parts[1]))
            y_merge.append(float(parts[2]))

plt.figure(figsize=(9, 5))
plt.plot(x_sizes, y_insertion, marker="o", linewidth=2, label="Прямым включением O(n^2)")
plt.plot(x_sizes, y_merge, marker="s", linewidth=2, label="Слиянием O(n log n)")

plt.title("Сравнение времени сортировки стека")
plt.xlabel("Количество элементов в стеке (n)")
plt.ylabel("Время выполнения (секунды)")
plt.grid(True, linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("benchmark.png", dpi=150)
plt.show()