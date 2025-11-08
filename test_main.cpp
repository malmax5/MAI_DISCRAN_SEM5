#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <chrono>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

int main()
{
    auto start_time = std::chrono::high_resolution_clock::now();
    
    std::cout << std::fixed << std::setprecision(3);

    int n;
    std::cin >> n;
    
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++)
    {
        std::cin >> a[i];
    }

    auto sort_start = std::chrono::high_resolution_clock::now();
    std::sort(a.begin(), a.end(), std::greater<long long>());
    auto sort_end = std::chrono::high_resolution_clock::now();

    double maxArea = -1.0;
    std::vector<long long> bestTrip;

    auto search_start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n - 2; ++i)
    {
        long long x = a[i], y = a[i + 1], z = a[i + 2];

        if (y + z > x)
        {
            double p = (x + y + z) / 2.0;
            double area = std::sqrt(p * (p - x) * (p - y) * (p - z));

            if (area > maxArea)
            {
                maxArea = area;
                bestTrip = {x, y, z};
            }
        }
    }
    auto search_end = std::chrono::high_resolution_clock::now();

    if (maxArea < 0)
    {
        std::cout << "0" << "\n";
    }
    else
    {
        std::sort(bestTrip.begin(), bestTrip.end());
        std::cout << maxArea << "\n";
        std::cout << bestTrip[0] << " " << bestTrip[1] << " " << bestTrip[2] << "\n";
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    
    // Вывод времени выполнения
    auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    auto sort_duration = std::chrono::duration_cast<std::chrono::milliseconds>(sort_end - sort_start);
    auto search_duration = std::chrono::duration_cast<std::chrono::milliseconds>(search_end - search_start);
    
    std::cerr << "\n=== ВРЕМЯ ВЫПОЛНЕНИЯ ===" << std::endl;
    std::cerr << "Сортировка: " << sort_duration.count() << " мс" << std::endl;
    std::cerr << "Поиск треугольника: " << search_duration.count() << " мс" << std::endl;
    std::cerr << "Общее время: " << total_duration.count() << " мс" << std::endl;

    return 0;
}