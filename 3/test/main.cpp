#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>
#include <memory>
#include <chrono>

static auto _ = [](){std::ios::sync_with_stdio(false); std::cin.tie(nullptr); return nullptr;}();
#pragma GCC optimize("Ofast")

class PersistancePieceTree
{
    struct Node;

public:
    explicit PersistancePieceTree(const std::vector<std::tuple<int, int, int>>& pieces);

    int query(int x, int y) const;

private:
    struct Node
    {
        Node() : m_sum(0), m_left(nullptr), m_right(nullptr) {}
        Node(int s, std::shared_ptr<Node> l, std::shared_ptr<Node> r) 
            : m_sum(s), m_left(l), m_right(r) {}

        int sum() const { return m_sum; }
        std::shared_ptr<Node> leftNode() const { return m_left; }
        std::shared_ptr<Node> rightNode() const { return m_right; }
    
    private:
        int m_sum;
        std::shared_ptr<Node> m_left;
        std::shared_ptr<Node> m_right;

        friend class PersistancePieceTree;
    };

private:
    std::shared_ptr<Node> update(std::shared_ptr<Node> node, int l, int r, int pos, int val);
    int query(std::shared_ptr<Node> node, int l, int r, int ql, int qr) const;

private:
    std::vector<int> xCoords;
    std::vector<int> heights;
    std::vector<std::shared_ptr<Node>> roots;
};

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::tuple<int, int, int>> pieces;
    for (int i = 0; i < n; i++)
    {
        int l, r, h;
        std::cin >> l >> r >> h;
        pieces.emplace_back(l, r, h);
    }

    // Измеряем время построения дерева
    auto build_start = std::chrono::high_resolution_clock::now();
    PersistancePieceTree tree(pieces);
    auto build_end = std::chrono::high_resolution_clock::now();
    auto build_duration = std::chrono::duration_cast<std::chrono::milliseconds>(build_end - build_start);

    // Измеряем время обработки запросов
    auto query_start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < m; i++)
    {
        int x, y;
        std::cin >> x >> y;
        std::cout << tree.query(x, y) << "\n";
    }
    auto query_end = std::chrono::high_resolution_clock::now();
    auto query_duration = std::chrono::duration_cast<std::chrono::milliseconds>(query_end - query_start);

    // Выводим время выполнения
    std::cerr << "Время построения дерева: " << build_duration.count() << " ms" << std::endl;
    std::cerr << "Время обработки запросов: " << query_duration.count() << " ms" << std::endl;
    std::cerr << "Общее время: " << (build_duration + query_duration).count() << " ms" << std::endl;

    return 0;
}

PersistancePieceTree::PersistancePieceTree(const std::vector<std::tuple<int, int, int>>& pieces)
{
    for (const auto& piece : pieces)
    {
        int l = std::get<0>(piece);
        int r = std::get<1>(piece);
        xCoords.push_back(l);
        xCoords.push_back(r + 1);
        heights.push_back(std::get<2>(piece));
    }

    std::sort(xCoords.begin(), xCoords.end());
    xCoords.erase(std::unique(xCoords.begin(), xCoords.end()), xCoords.end());

    std::sort(heights.begin(), heights.end());
    heights.erase(std::unique(heights.begin(), heights.end()), heights.end());

    std::vector<std::tuple<int, int, int>> events;
    for (const auto& piece : pieces)
    {
        int l = std::get<0>(piece);
        int r = std::get<1>(piece);
        int h = std::get<2>(piece);
        events.emplace_back(l, 1, h);
        events.emplace_back(r + 1, -1, h);
    }
    std::sort(events.begin(), events.end());

    std::shared_ptr<Node> root = nullptr;
    roots.resize(xCoords.size());
    int j = 0;
    for (int i = 0; i < xCoords.size(); i++)
    {
        int x = xCoords[i];
        while (j < events.size() && std::get<0>(events[j]) <= x)
        {
            int type = std::get<1>(events[j]);
            int h = std::get<2>(events[j]);
            int pos = std::lower_bound(heights.begin(), heights.end(), h) - heights.begin();

            root = update(root, 0, heights.size() - 1, pos, type);

            j++;
        }

        roots[i] = root;
    }
}

int PersistancePieceTree::query(int x, int y) const
{
    auto itX = std::upper_bound(xCoords.begin(), xCoords.end(), x);
    if (itX == xCoords.begin())
    {
        return 0;
    }

    itX--;
    int posX = itX - xCoords.begin();

    auto itY = std::upper_bound(heights.begin(), heights.end(), y);
    if (itY == heights.end()) return 0;
    int posY = itY - heights.begin();

    return query(roots[posX], 0, heights.size() - 1, posY, heights.size() - 1);
}

std::shared_ptr<PersistancePieceTree::Node> PersistancePieceTree::update(std::shared_ptr<Node> node, int l, int r, int pos, int val)
{
    if (l == r)
    {
        int new_sum = (node ? node->sum() : 0) + val;
        return std::make_shared<Node>(new_sum, nullptr, nullptr);
    }

    int mid = (l + r) / 2;
    std::shared_ptr<Node> leftChild = node ? node->leftNode() : nullptr;
    std::shared_ptr<Node> rightChild = node ? node->rightNode() : nullptr;

    if (pos <= mid)
    {
        leftChild = update(leftChild, l, mid, pos, val);
    }
    else
    {
        rightChild = update(rightChild, mid + 1, r, pos, val);
    }

    int leftSum = leftChild ? leftChild->sum() : 0;
    int rightSum = rightChild ? rightChild->sum() : 0;

    return std::make_shared<Node>(leftSum + rightSum, leftChild, rightChild);
}

int PersistancePieceTree::query(std::shared_ptr<Node> node, int l, int r, int ql, int qr) const
{
    if (!node || qr < l || ql > r)
    {
        return 0;
    }

    if (ql <= l && qr >= r)
    {
        return node->sum();
    }

    int mid = (l + r) / 2;
    
    return query(node->leftNode(), l, mid, ql, qr) + 
           query(node->rightNode(), mid + 1, r, ql, qr);
}
