#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

class SuffixArraySearcher {
private:
    std::string m_text;
    std::vector<int> m_suffix_array;
    std::chrono::milliseconds m_build_time{0};

    void buildSuffixArray()
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        int n = m_text.size();
        m_suffix_array.resize(n);

        std::vector<int> rank(n);
        std::vector<int> new_rank(n);

        for (int i = 0; i < n; i++)
        {
            m_suffix_array[i] = i;
            rank[i] = m_text[i];
        }

        for (int k = 1; k < n; k *= 2)
        {
            auto cmp = [&](int i, int j)
            {
                if (rank[i] != rank[j]) 
                {
                    return rank[i] < rank[j];
                }
                
                int ri = -1;
                int rj = -1;

                if (i + k < n)
                {
                    ri = rank[i + k];
                }

                if (j + k < n)
                {
                    rj = rank[j + k];
                }

                return ri < rj;
            };

            std::sort(m_suffix_array.begin(), m_suffix_array.end(), cmp);

            new_rank[m_suffix_array[0]] = 0;
            int classes = 1;

            for (int i = 1; i < n; i++)
            {
                int cur = m_suffix_array[i];
                int prev = m_suffix_array[i - 1];
                
                if (rank[cur] != rank[prev])
                {
                    new_rank[cur] = classes;
                    classes += 1;
                }
                else
                {
                    int r_cur = -1;
                    int r_prev = -1;

                    if (cur + k < n)
                    {
                        r_cur = rank[cur + k];
                    }

                    if (prev + k < n)
                    {
                        r_prev = rank[prev + k];
                    }

                    if (r_cur == r_prev)
                    {
                        new_rank[cur] = new_rank[prev];
                    }
                    else
                    {
                        new_rank[cur] = classes;
                        classes += 1;
                    }
                }
            }

            rank = new_rank;
            if (classes == n)
            {
                break;
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        m_build_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    }

public:
    explicit SuffixArraySearcher(const std::string& text)
        : m_text(text)
    {
        buildSuffixArray();
    }

    int compare(const std::string& pattern, int pos) const
    {
        int n = m_text.size();
        int m = pattern.size();

        for (int i = 0; i < m; i++)
        {
            if (pos + i >= n)
            {
                return -1;
            }
            
            if (m_text[pos + i] < pattern[i])
            {
                return -1;
            }

            if (m_text[pos + i] > pattern[i])
            {
                return 1;
            }
        }

        return 0;
    }

    std::vector<int> findOccurrences(const std::string& pattern) const
    {
        if (pattern.empty() || m_suffix_array.empty())
        {
            return {};
        }

        int n = m_text.size();
        int left = -1;
        int right = -1;

        int start = 0;
        int end = n - 1;
        while (start <= end)
        {
            int mid = (start + end) / 2;
            int res = compare(pattern, m_suffix_array[mid]);

            if (res >= 0)
            {
                left = mid;
                end = mid - 1;
            }
            else
            {
                start = mid + 1;
            }
        }

        if (left == -1 || compare(pattern, m_suffix_array[left]) != 0)
        {
            return {};
        }

        start = left;
        end = n - 1;
        right = left;
        while (start <= end)
        {
            int mid = (start + end) / 2;
            int res = compare(pattern, m_suffix_array[mid]);

            if (res <= 0)
            {
                right = mid;
                start = mid + 1;
            }
            else
            {
                end = mid - 1;
            }
        }

        std::vector<int> positions;
        positions.reserve(right - left + 1);
        for (int i = left; i <= right; i++)
        {
            positions.push_back(m_suffix_array[i] + 1);
        }

        std::sort(positions.begin(), positions.end());

        return positions;
    }

    void processPatterns(const std::vector<std::string>& patterns, bool verbose = false) const
    {
        auto search_start = std::chrono::high_resolution_clock::now();
        int total_matches = 0;
        int found_patterns = 0;

        for (size_t i = 0; i < patterns.size(); i++)
        {
            std::vector<int> occ = findOccurrences(patterns[i]);
            if (!occ.empty())
            {
                found_patterns++;
                total_matches += occ.size();
                std::cout << (i + 1) << ":";
                for (size_t j = 0; j < occ.size(); j++)
                {
                    if (j == 0)
                    {
                        std::cout << " " << occ[j];
                    }
                    else
                    {
                        std::cout << ", " << occ[j];
                    }
                }
                std::cout << "\n";
            }
        }

        auto search_end = std::chrono::high_resolution_clock::now();
        auto search_time = std::chrono::duration_cast<std::chrono::milliseconds>(search_end - search_start);

        if (verbose)
        {
            std::cerr << "=== ИНФОРМАЦИЯ О ВЫПОЛНЕНИИ ===" << std::endl;
            std::cerr << "Длина текста: " << m_text.size() << " символов" << std::endl;
            std::cerr << "Количество паттернов: " << patterns.size() << std::endl;
            std::cerr << "Время построения суффиксного массива: " << m_build_time.count() << " мс" << std::endl;
            std::cerr << "Время поиска: " << search_time.count() << " мс" << std::endl;
            std::cerr << "Общее время: " << (m_build_time + search_time).count() << " мс" << std::endl;
            std::cerr << "Найдено паттернов: " << found_patterns << "/" << patterns.size() << std::endl;
            std::cerr << "Всего вхождений: " << total_matches << std::endl;
            std::cerr << "===============================" << std::endl;
        }
    }

    long getBuildTime() const { return m_build_time.count(); }
};

int main(int argc, char* argv[])
{
    bool verbose = (argc > 1 && std::string(argv[1]) == "-v");
    
    std::string text;
    if (!std::getline(std::cin, text))
    {
        if (verbose) std::cerr << "Ошибка: пустой ввод" << std::endl;
        return 0;
    }

    if (verbose) 
    {
        std::cerr << "Чтение текста завершено (" << text.size() << " символов)" << std::endl;
    }

    std::vector<std::string> patterns;
    std::string line;
    while (std::getline(std::cin, line))
    {
        if (!line.empty())
        {
            patterns.push_back(line);
        }
    }

    if (verbose)
    {
        std::cerr << "Чтение паттернов завершено (" << patterns.size() << " паттернов)" << std::endl;
        std::cerr << "Построение суффиксного массива..." << std::endl;
    }

    SuffixArraySearcher searcher(text);
    searcher.processPatterns(patterns, verbose);

    return 0;
}