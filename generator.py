import random
import os

def generate_test(test_num, n, m, start, finish, min_weight=-100, max_weight=100):
    """Генерация тестового файла"""
    filename = f"test_{test_num}.txt"
    
    with open(filename, 'w') as f:
        # Записываем первую строку: n m start finish
        f.write(f"{n} {m} {start} {finish}\n")
        
        edges_set = set()
        
        # Создаем связный граф сначала (гарантируем, что есть путь)
        for i in range(2, n + 1):
            u = random.randint(1, i - 1)
            v = i
            w = random.randint(min_weight, max_weight)
            f.write(f"{u} {v} {w}\n")
            edges_set.add((min(u, v), max(u, v)))
        
        # Добавляем оставшиеся ребра
        remaining_edges = m - (n - 1)
        for _ in range(remaining_edges):
            while True:
                u = random.randint(1, n)
                v = random.randint(1, n)
                if u != v and (min(u, v), max(u, v)) not in edges_set:
                    edges_set.add((min(u, v), max(u, v)))
                    w = random.randint(min_weight, max_weight)
                    f.write(f"{u} {v} {w}\n")
                    break
    
    print(f"Создан тест {test_num}: n={n}, m={m}, start={start}, finish={finish}")

def main():
    # Создаем тестовые файлы разных размеров
    tests = [
        (10, 15, 1, 10),           # Маленький граф
        (100, 200, 1, 100),        # Небольшой граф
        (1000, 1500, 1, 1000),     # Средний граф
        (5000, 8000, 1, 5000),     # Большой граф
        (10000, 20000, 1, 10000)   # Очень большой граф
    ]
    
    for i, (n, m, start, finish) in enumerate(tests, 1):
        generate_test(i, n, m, start, finish)
    
    print("\nВсе тестовые файлы созданы!")
    print("Запустите программу с каждым тестом для проверки производительности.")

if __name__ == "__main__":
    main()