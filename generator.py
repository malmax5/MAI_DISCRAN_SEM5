import random

def generate_test(filename, n):
    with open(filename, 'w') as f:
        f.write(f"{n}\n")
        for _ in range(n):
            # Генерируем отрезки разной длины для разных тестов
            if n <= 100:
                length = random.randint(1, 100)
            elif n <= 1000:
                length = random.randint(10, 1000)
            else:
                length = random.randint(100, 10000)
            f.write(f"{length}\n")

# Генерируем 5 тестовых файлов с увеличивающимся размером
test_sizes = [1000, 10000, 100000, 1000000, 10000000]

for i, size in enumerate(test_sizes, 1):
    filename = f"test_{i}.txt"
    generate_test(filename, size)
    print(f"Создан тестовый файл: {filename} с {size} отрезками")

print("\nВсе тестовые файлы созданы!")