import random
import string
import time
import subprocess
import os
from datetime import datetime

def generate_random_string(min_length, max_length, alphabet=None):
    """Генерация случайной строки"""
    if alphabet is None:
        alphabet = string.ascii_lowercase + string.digits
    length = random.randint(min_length, max_length)
    return ''.join(random.choice(alphabet) for _ in range(length))

def generate_test_case(text_length, num_patterns, max_pattern_length, output_file):
    """Генерация одного тестового случая"""
    
    # Генерация текста
    text = generate_random_string(text_length, text_length)
    
    # Генерация паттернов
    patterns = []
    for _ in range(num_patterns):
        pattern_length = random.randint(1, max_pattern_length)
        pattern = generate_random_string(pattern_length, pattern_length)
        patterns.append(pattern)
    
    # Запись в файл
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write(text + '\n')
        for pattern in patterns:
            f.write(pattern + '\n')
    
    return len(text), patterns

def run_program(executable, input_file, output_file):
    """Запуск программы и измерение времени"""
    start_time = time.time()
    
    try:
        with open(input_file, 'r', encoding='utf-8') as infile:
            with open(output_file, 'w', encoding='utf-8') as outfile:
                process = subprocess.run(
                    [executable],
                    stdin=infile,
                    stdout=outfile,
                    stderr=subprocess.PIPE,
                    text=True,
                    timeout=30  # 30 секунд таймаут
                )
        
        end_time = time.time()
        execution_time = (end_time - start_time) * 1000  # в миллисекундах
        
        if process.returncode != 0:
            return execution_time, False, f"Ошибка выполнения: {process.stderr}"
        else:
            return execution_time, True, "Успешно"
            
    except subprocess.TimeoutExpired:
        return 30000, False, "Таймаут"
    except Exception as e:
        return 0, False, f"Ошибка: {str(e)}"

def main():
    # Конфигурация тестов
    test_cases = [
        # (длина_текста, количество_паттернов, максимальная_длина_паттерна, описание)
        (1000, 10, 10, "Малый тест"),
        (10000, 50, 20, "Средний тест"),
        (100000, 100, 50, "Большой тест"),
        (500000, 200, 100, "Очень большой тест"),
        (1000000, 500, 200, "Экстремальный тест")
    ]
    
    executable = "./main"  # путь к скомпилированной программе
    results = []
    
    print("=" * 80)
    print("ГЕНЕРАТОР ТЕСТОВ ДЛЯ ПОИСКА ОБРАЗЦОВ В ТЕКСТЕ")
    print("=" * 80)
    
    for i, (text_len, num_pat, max_pat_len, description) in enumerate(test_cases, 1):
        print(f"\nТест {i}: {description}")
        print(f"Параметры: текст={text_len} симв., паттерны={num_pat} шт., макс.длина={max_pat_len}")
        
        # Генерация теста
        input_file = f"test_{i}.txt"
        output_file = f"result_{i}.txt"
        
        actual_text_len, patterns = generate_test_case(text_len, num_pat, max_pat_len, input_file)
        
        print(f"Сгенерирован текст длиной {actual_text_len} символов")
        print(f"Сгенерировано {len(patterns)} паттернов")
        
        # Проверка существования исполняемого файла
        if not os.path.exists(executable):
            print(f"Ошибка: исполняемый файл {executable} не найден!")
            continue
        
        # Запуск программы
        print("Запуск программы...")
        exec_time, success, message = run_program(executable, input_file, output_file)
        
        # Анализ результатов
        found_patterns = 0
        total_matches = 0
        
        if success and os.path.exists(output_file):
            with open(output_file, 'r', encoding='utf-8') as f:
                lines = f.readlines()
                found_patterns = len([line for line in lines if ':' in line])
                for line in lines:
                    if ':' in line:
                        matches = line.split(':')[1].strip()
                        if matches:
                            total_matches += len(matches.split(','))
        
        # Сохранение результатов
        result = {
            'test_id': i,
            'description': description,
            'text_length': actual_text_len,
            'patterns_count': len(patterns),
            'execution_time': exec_time,
            'success': success,
            'message': message,
            'found_patterns': found_patterns,
            'total_matches': total_matches
        }
        results.append(result)
        
        # Вывод результатов теста
        status = "✓ УСПЕХ" if success else "✗ ОШИБКА"
        print(f"Результат: {status}")
        print(f"Время выполнения: {exec_time:.2f} мс")
        if success:
            print(f"Найдено паттернов: {found_patterns}/{len(patterns)}")
            print(f"Всего вхождений: {total_matches}")
        else:
            print(f"Сообщение: {message}")
    
    # Сводный отчет
    print("\n" + "=" * 80)
    print("СВОДНЫЙ ОТЧЕТ О ТЕСТИРОВАНИИ")
    print("=" * 80)
    
    successful_tests = [r for r in results if r['success']]
    
    if successful_tests:
        avg_time = sum(r['execution_time'] for r in successful_tests) / len(successful_tests)
        max_time = max(r['execution_time'] for r in successful_tests)
        min_time = min(r['execution_time'] for r in successful_tests)
        
        print(f"Успешных тестов: {len(successful_tests)}/{len(test_cases)}")
        print(f"Среднее время: {avg_time:.2f} мс")
        print(f"Минимальное время: {min_time:.2f} мс")
        print(f"Максимальное время: {max_time:.2f} мс")
        
        # Детализация по тестам
        print("\nДетальная информация:")
        for result in results:
            status = "✓" if result['success'] else "✗"
            print(f"Тест {result['test_id']}: {status} {result['description']} - "
                  f"{result['execution_time']:.2f} мс")
    else:
        print("Нет успешных тестов!")
    
    # Сохранение отчета в файл
    report_file = "test_report.txt"
    with open(report_file, 'w', encoding='utf-8') as f:
        f.write("ОТЧЕТ О ТЕСТИРОВАНИИ\n")
        f.write(f"Дата: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n")
        f.write("=" * 50 + "\n\n")
        
        for result in results:
            f.write(f"Тест {result['test_id']}: {result['description']}\n")
            f.write(f"  Длина текста: {result['text_length']}\n")
            f.write(f"  Количество паттернов: {result['patterns_count']}\n")
            f.write(f"  Время выполнения: {result['execution_time']:.2f} мс\n")
            f.write(f"  Статус: {'Успех' if result['success'] else 'Ошибка'}\n")
            if result['success']:
                f.write(f"  Найдено паттернов: {result['found_patterns']}\n")
                f.write(f"  Всего вхождений: {result['total_matches']}\n")
            else:
                f.write(f"  Сообщение: {result['message']}\n")
            f.write("\n")
    
    print(f"\nПодробный отчет сохранен в: {report_file}")

if __name__ == "__main__":
    main()