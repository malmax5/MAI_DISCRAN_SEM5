#include <iostream>
#include <vector>
#include <climits>
#include <chrono>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

class BellmanFordAlgorithm
{
    const long long INF = 1e18;

public:
    BellmanFordAlgorithm(int num_vertices)
        : n(num_vertices)
    {

    }
    
    void addEdge(int u, int v, long long w)
    {
        edges.push_back({u, v, w});
    }
    
    std::pair<bool, std::vector<long long>> findShortestPaths(int start)
    {
        std::vector<long long> dist(n, INF);
        dist[start] = 0;
        
        bool updated = false;
        for (int i = 0; i < n - 1; i++)
        {
            updated = false;
            for (const Edge& e : edges)
            {
                if (dist[e.u] != INF && dist[e.v] > dist[e.u] + e.w)
                {
                    dist[e.v] = dist[e.u] + e.w;
                    updated = true;
                }
            }
            if (!updated) break;
        }
        
        if (updated)
        {
            for (const Edge& e : edges)
            {
                if (dist[e.u] != INF && dist[e.v] > dist[e.u] + e.w)
                {
                    return {false, {}};
                }
            }
        }
        
        return {true, dist};
    }
    
    std::pair<bool, long long> findShortestPath(int start, int finish)
    {
        auto [success, dist] = findShortestPaths(start);

        if (!success || dist[finish] == INF)
        {
            return {false, INF};
        }

        return {true, dist[finish]};
    }

    struct Edge
    {
        int u, v;
        long long w;
    };

private:
    int n;
    std::vector<Edge> edges;
};

int main()
{
    auto start_time = std::chrono::high_resolution_clock::now();
    
    int n;
    int m;
    int start;
    int finish;
    std::cin >> n >> m >> start >> finish;
    
    start--;
    finish--;
    
    BellmanFordAlgorithm bf(n);
    
    for (int i = 0; i < m; i++)
    {
        int u;
        int v;
        long long w;

        std::cin >> u >> v >> w;

        u--;
        v--;

        bf.addEdge(u, v, w);
    }
    
    auto algorithm_start = std::chrono::high_resolution_clock::now();
    
    auto [success, distance] = bf.findShortestPath(start, finish);
    
    auto algorithm_end = std::chrono::high_resolution_clock::now();
    
    if (!success)
    {
        std::cout << "No solution\n";
    }
    else
    {
        std::cout << distance << '\n';
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    
    auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    auto algorithm_duration = std::chrono::duration_cast<std::chrono::milliseconds>(algorithm_end - algorithm_start);
    
    std::cerr << "Время выполнения (общее): " << total_duration.count() << " мс\n";
    std::cerr << "Время выполнения (алгоритм): " << algorithm_duration.count() << " мс\n";
    std::cerr << "Количество вершин: " << n << "\n";
    std::cerr << "Количество ребер: " << m << "\n";
    
    return 0;
}