import random
import os

def generate_large_test_files():
    """
    Создает 5 больших тестовых файлов для проверки производительности
    """
    test_cases = [
        (1000, 1000),      # data_1.txt - небольшой тест
        (10000, 10000),    # data_2.txt - средний тест
        (50000, 50000),    # data_3.txt - большой тест
        (80000, 80000),    # data_4.txt - очень большой тест
        (100000, 100000)   # data_5.txt - максимальный по условию
    ]
    
    print("Генерация тестовых файлов для производительности...")
    
    for i, (n_segments, n_points) in enumerate(test_cases, 1):
        filename = f"data_{i}.txt"
        print(f"\nСоздание {filename}:")
        print(f"  Отрезков: {n_segments}, Точек: {n_points}")
        
        with open(filename, 'w') as f:
            # Первая строка: количество отрезков и точек
            f.write(f"{n_segments} {n_points}\n")
            
            # Генерируем отрезки
            for _ in range(n_segments):
                l = random.randint(-10**9, 10**9 - 1000)
                r = l + random.randint(1, 10000)
                h = random.randint(-10**9, 10**9)
                f.write(f"{l} {r} {h}\n")
            
            # Генерируем точки
            for _ in range(n_points):
                x = random.randint(-10**9, 10**9)
                y = random.randint(-10**9, 10**9)
                f.write(f"{x} {y}\n")
        
        # Показываем размер файла
        size_mb = os.path.getsize(filename) / (1024 * 1024)
        print(f"  Размер файла: {size_mb:.2f} MB")
    
    print("\n✅ Все тестовые файлы созданы!")
    print("\nСписок созданных файлов:")
    for i in range(1, 6):
        filename = f"data_{i}.txt"
        size_mb = os.path.getsize(filename) / (1024 * 1024)
        print(f"  {filename}: {size_mb:.2f} MB")

# Дополнительная функция для создания специальных тестов
def create_special_test_cases():
    """
    Создает специальные тестовые случаи (опционально)
    """
    # Тест с пересекающимися отрезками
    with open("data_special_1.txt", 'w') as f:
        f.write("5 3\n")
        # Отрезки на разных высотах
        f.write("0 10 5\n")
        f.write("2 8 3\n") 
        f.write("4 12 7\n")
        f.write("1 6 1\n")
        f.write("3 9 9\n")
        # Точки для проверки
        f.write("5 2\n")
        f.write("5 4\n")
        f.write("5 8\n")
    
    # Тест с граничными значениями
    with open("data_special_2.txt", 'w') as f:
        f.write("3 2\n")
        f.write(f"{-10**9} {10**9} 0\n")
        f.write(f"{-10**9} {10**9} {10**9}\n")
        f.write(f"{-10**9} {10**9} {-10**9}\n")
        f.write(f"0 0\n")
        f.write(f"{10**9} {10**9}\n")
    
    print("Специальные тестовые файлы созданы!")

if __name__ == "__main__":
    # Создаем основные тестовые файлы
    generate_large_test_files()
    
    # Опционально: создаем специальные тесты
    # create_special_test_cases()
    
    print("\n🎯 Теперь вы можете протестировать производительность:")
    print("   g++ -std=c++17 -O2 -o main main.cpp")
    print("   ./main < data_1.txt > result_1.txt")
    print("   time ./main < data_5.txt  # для замера времени")