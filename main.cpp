#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

class ZeroRectangleSolver
{
private:
    int n, m;
    std::vector<std::vector<char>> grid;
    std::vector<std::vector<int>> heights;

    int largestRectangleInHistogram(const std::vector<int>& hist)
    {
        std::stack<int> s;
        int maxArea = 0;
        int idx = 0;
        
        while (idx < m)
        {
            if (s.empty() || hist[s.top()] <= hist[idx])
            {
                s.push(idx++);
            }
            else
            {
                int top = s.top();
                s.pop();

                int width = s.empty() ? idx : idx - s.top() - 1;

                maxArea = std::max(maxArea, hist[top] * width);
            }
        }
        
        while (!s.empty())
        {
            int top = s.top();
            s.pop();

            int width = s.empty() ? m : m - s.top() - 1;

            maxArea = std::max(maxArea, hist[top] * width);
        }
        
        return maxArea;
    }

public:
    void readInput()
    {
        std::cin >> n;
        std::cin >> m;

        grid.resize(n, std::vector<char>(m));
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                std::cin >> grid[i][j];
            }
        }
    }

    int solve()
    {
        heights.resize(n, std::vector<int>(m, 0));

        for (int j = 0; j < m; ++j)
        {
            heights[0][j] = ((grid[0][j] == '0') ? 1 : 0);
        }
        
        for (int i = 1; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                heights[i][j] = ((grid[i][j] == '0') ? heights[i-1][j] + 1 : 0);
            }
        }

        int maxArea = 0;
        for (int i = 0; i < n; ++i)
        {
            maxArea = std::max(maxArea, largestRectangleInHistogram(heights[i]));
        }
        
        return maxArea;
    }
};

int main()
{
    ZeroRectangleSolver solver;

    solver.readInput();

    std::cout << solver.solve() << "\n";

    return 0;
}