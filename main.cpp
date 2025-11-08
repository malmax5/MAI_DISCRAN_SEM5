#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

int main()
{
    std::cout << std::fixed << std::setprecision(3);

    int n;
    std::cin >> n;
    
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++)
    {
        std::cin >> a[i];
    }

    std::sort(a.begin(), a.end(), std::greater<long long>());

    double maxArea = -1.0;
    std::vector<long long> bestTrip;

    for (int i = 0; i < n; ++i)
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

    if (maxArea < 0)
    {
        std::cout << "0" << "\n";
    }
    else
    {
        sort(bestTrip.begin(), bestTrip.end());
        std::cout << maxArea << "\n";
        std::cout << bestTrip[0] << " " << bestTrip[1] << " " << bestTrip[2] << "\n";
    }
}