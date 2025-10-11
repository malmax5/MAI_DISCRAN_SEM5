#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

//TRIE
class SuffixTrie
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

    State go(State st, int l, int r);
    int split(State st);
    int get_link(int v);
    void tree_extend(int pos);
    void build_tree();

public:
    SuffixTrie(const std::string& text);
    std::vector<int> get_suffix_array();
};

SuffixTrie::SuffixTrie(const std::string& text)
    : ptr(0, 0)
{
    original_size = text.size();
    s = text + "$";
    n = s.size();
    t.resize(2 * n + 2);
    sz = 1;
    t[0] = Node(0, 0, -1);
    build_tree();
}

SuffixTrie::State SuffixTrie::go(State st, int l, int r)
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

int SuffixTrie::split(State st)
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

int SuffixTrie::get_link(int v)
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

void SuffixTrie::tree_extend(int pos)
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

void SuffixTrie::build_tree()
{
    for (int i = 0; i < n; ++i)
    {
        tree_extend(i);
    }
}

std::vector<int> SuffixTrie::get_suffix_array()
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
//END TRIE

//MASS
class SuffixArraySearcher
{
private:
    std::string m_text;
    std::vector<int> m_suffix_array;

    void buildSuffixArray()
    {
        int n = m_text.size();
        m_suffix_array.resize(n);

        SuffixTrie st(m_text);
        m_suffix_array = st.get_suffix_array();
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
//END MASS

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
