#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <chrono>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

// SUFFIX TREE (Ukkonen's algorithm)
class SuffixTree
{
private:
    struct Node
    {
        int l, r, par, link;
        std::map<char, int> next;

        Node(int l = 0, int r = 0, int par = -1)
            : l(l), r(r), par(par), link(-1)
        {}

        int len()
        {
            return r - l;
        }

        int& get(char c)
        {
            if (!next.count(c))
            {
                next[c] = -1;
            }
            return next[c];
        }
    };

    std::string s;
    std::vector<Node> t;
    int n;
    int sz;
    int original_size;

    struct State
    {
        int v;
        int pos;
        State(int v, int pos)
            : v(v), pos(pos)
        {}
    };

    State ptr;
    std::chrono::milliseconds m_build_time{0};

    State go(State st, int l, int r);
    int split(State st);
    int get_link(int v);
    void tree_extend(int pos);
    void build_tree();

public:
    SuffixTree(const std::string& text);
    std::vector<int> get_suffix_array();
    long getBuildTime() const { return m_build_time.count(); }
};

SuffixTree::SuffixTree(const std::string& text)
    : ptr(0, 0)
{
    auto start = std::chrono::high_resolution_clock::now();
    
    original_size = text.size();
    s = text + "$";
    n = s.size();
    t.resize(2 * n + 2);
    sz = 1;
    t[0] = Node(0, 0, -1);
    build_tree();
    
    auto end = std::chrono::high_resolution_clock::now();
    m_build_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
}

SuffixTree::State SuffixTree::go(State st, int l, int r)
{
    while (l < r)
    {
        if (st.pos == t[st.v].len())
        {
            st = State(t[st.v].get(s[l]), 0);
            if (st.v == -1) 
            {
                return st;
            }
        }
        else
        {
            if (s[t[st.v].l + st.pos] != s[l])
            {
                return State(-1, -1);
            }

            if (r - l < t[st.v].len() - st.pos)
            {
                return State(st.v, st.pos + r - l);
            }

            l += t[st.v].len() - st.pos;
            st.pos = t[st.v].len();
        }
    }
    return st;
}

int SuffixTree::split(State st)
{
    if (st.pos == t[st.v].len())
    {
        return st.v;
    }

    if (st.pos == 0)
    {
        return t[st.v].par;
    }

    Node v = t[st.v];
    int id = sz++;
    t[id] = Node(v.l, v.l + st.pos, v.par);
    t[v.par].get(s[v.l]) = id;
    t[id].get(s[v.l + st.pos]) = st.v;
    t[st.v].par = id;
    t[st.v].l += st.pos;

    return id;
}

int SuffixTree::get_link(int v)
{
    if (t[v].link != -1) 
    {
        return t[v].link;
    }

    if (t[v].par == -1)
    {
        return 0;
    }

    int to = get_link(t[v].par);
    return t[v].link = split(go(State(to, t[to].len()), t[v].l + (t[v].par == 0), t[v].r));
}

void SuffixTree::tree_extend(int pos)
{
    for (;;)
    {
        State nptr = go(ptr, pos, pos + 1);

        if (nptr.v != -1)
        {
            ptr = nptr;
            return;
        }

        int mid = split(ptr);
        int leaf = sz++;
        t[leaf] = Node(pos, n, mid);
        t[mid].get(s[pos]) = leaf;
        ptr.v = get_link(mid);
        ptr.pos = t[ptr.v].len();

        if (!mid) break;
    }
}

void SuffixTree::build_tree()
{
    for (int i = 0; i < n; ++i)
    {
        tree_extend(i);
    }
}

std::vector<int> SuffixTree::get_suffix_array()
{
    std::vector<int> sa;
    auto dfs = [&](auto&& self, int u, int path_len) -> void
    {
        path_len += t[u].len();
        if (t[u].next.empty())
        {
            int start = n - path_len;
            if (start < original_size)
            {
                sa.push_back(start);
            }
            return;
        }

        for (const auto& pr : t[u].next)
        {
            self(self, pr.second, path_len);
        }
    };

    dfs(dfs, 0, 0);
    return sa;
}
// END SUFFIX TREE

// SUFFIX ARRAY SEARCHER
class SuffixArraySearcher
{
private:
    std::string m_text;
    std::vector<int> m_suffix_array;
    std::chrono::milliseconds m_build_time{0};

    void buildSuffixArray()
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        SuffixTree st(m_text);
        m_suffix_array = st.get_suffix_array();
        m_build_time = std::chrono::milliseconds(st.getBuildTime());
        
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

        for (int i = 0; i < m; i++) {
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

        // Find left boundary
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
            } else
            {
                start = mid + 1;
            }
        }

        if (left == -1 || compare(pattern, m_suffix_array[left]) != 0)
        {
            return {};
        }

        // Find right boundary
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
            std::cerr << "Время построения суффиксного дерева: " << m_build_time.count() << " мс" << std::endl;
            std::cerr << "Время поиска: " << search_time.count() << " мс" << std::endl;
            std::cerr << "Общее время: " << (m_build_time + search_time).count() << " мс" << std::endl;
            std::cerr << "Найдено паттернов: " << found_patterns << "/" << patterns.size() << std::endl;
            std::cerr << "Всего вхождений: " << total_matches << std::endl;
            std::cerr << "Размер суффиксного массива: " << m_suffix_array.size() << std::endl;
            std::cerr << "===============================" << std::endl;
        }
    }

    long getBuildTime() const { return m_build_time.count(); }
};
// END SUFFIX ARRAY SEARCHER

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
        std::cerr << "Построение суффиксного дерева..." << std::endl;
    }

    SuffixArraySearcher searcher(text);
    searcher.processPatterns(patterns, verbose);

    return 0;
}