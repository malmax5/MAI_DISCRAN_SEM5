#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

class SuffixArraySearcher {
private:
    std::string m_text;
    std::vector<int> m_suffix_array;

    void buildSuffixArray()
    {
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

    void processPatterns(const std::vector<std::string>& patterns) const
    {
        for (size_t i = 0; i < patterns.size(); i++)
        {
            std::vector<int> occ = findOccurrences(patterns[i]);
            if (!occ.empty())
            {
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
    }
};

int main()
{
    std::string text;
    if (!std::getline(std::cin, text))
    {
        return 0;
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

    SuffixArraySearcher searcher(text);
    searcher.processPatterns(patterns);

    return 0;
}