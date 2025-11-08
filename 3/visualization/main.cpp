#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>
#include <memory>

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QMap>
#include <QSet>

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

    friend class TreeVisualizer;
    friend class QtNodeInfo;
};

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

struct QtNodeInfo {
    std::shared_ptr<PersistancePieceTree::Node> node;
    qreal x, y;
    int version;

    QtNodeInfo(std::shared_ptr<PersistancePieceTree::Node> n, qreal x, qreal y, int v)
        : node(n), x(x), y(y), version(v) {}
};

class TreeVisualizer : public QGraphicsScene
{
public:
    void visualize(const PersistancePieceTree& tree)
    {
        const auto& roots = tree.roots;
        int versions = static_cast<int>(roots.size());
        if (versions == 0) return;

        qreal versionSpacing = 250.0;
        qreal nodeRadius = 20.0;
        qreal levelSpacing = 70.0;

        QMap<std::shared_ptr<PersistancePieceTree::Node>, QtNodeInfo> drawnNodes;

        for (int ver = 0; ver < versions; ++ver) {
            qreal startX = ver * versionSpacing;
            drawTreeRecursive(
                roots[ver], startX, 0, 0,
                static_cast<int>(tree.heights.size()) - 1,
                0, nodeRadius, levelSpacing, versionSpacing,
                drawnNodes, ver, tree
            );
        }
    }

private:
    void drawTreeRecursive(
    std::shared_ptr<PersistancePieceTree::Node> node,
    qreal baseX,
    qreal y,
    int segL,
    int segR,
    int depth,
    qreal nodeRadius,
    qreal levelSpacing,
    qreal versionSpacing,
    QMap<std::shared_ptr<PersistancePieceTree::Node>, QtNodeInfo>& drawnNodes,
    int version,
    const PersistancePieceTree& tree)
{
    if (!node) return;

    auto it = drawnNodes.find(node);
    if (it != drawnNodes.end()) {
        return;
    }

    qreal x = baseX;

    auto ellipse = new QGraphicsEllipseItem(x - nodeRadius, y - nodeRadius, 2 * nodeRadius, 2 * nodeRadius);
    ellipse->setBrush(Qt::lightGray);
    ellipse->setPen(QPen(Qt::black));
    addItem(ellipse);

    auto text = new QGraphicsTextItem(QString::number(node->sum()));
    text->setPos(x - text->boundingRect().width() / 2, y - text->boundingRect().height() / 2);
    addItem(text);

    QString segLabel = QString("[%1,%2]").arg(tree.heights[segL]).arg(tree.heights[segR]);
    auto label = new QGraphicsTextItem(segLabel);
    label->setPos(x - label->boundingRect().width() / 2, y + nodeRadius + 5);
    label->setDefaultTextColor(Qt::blue);
    addItem(label);

    drawnNodes.insert(node, QtNodeInfo(node, x, y, version));

    if (segL != segR) {
        int mid = (segL + segR) / 2;
        qreal childY = y + levelSpacing;
        qreal offset = versionSpacing / (1 << (depth + 2));
        qreal leftX = x - offset;
        qreal rightX = x + offset;

        drawTreeRecursive(node->leftNode(), leftX, childY, segL, mid, depth + 1,
                          nodeRadius, levelSpacing, versionSpacing, drawnNodes, version, tree);
        drawTreeRecursive(node->rightNode(), rightX, childY, mid + 1, segR, depth + 1,
                          nodeRadius, levelSpacing, versionSpacing, drawnNodes, version, tree);

        if (node->leftNode()) {
            auto leftIt = drawnNodes.find(node->leftNode());
            if (leftIt != drawnNodes.end()) {
                auto line = new QGraphicsLineItem(x, y, leftIt->x, leftIt->y);
                line->setPen(QPen(Qt::black, 1));
                addItem(line);
            }
        }

        if (node->rightNode()) {
            auto rightIt = drawnNodes.find(node->rightNode());
            if (rightIt != drawnNodes.end()) {
                auto line = new QGraphicsLineItem(x, y, rightIt->x, rightIt->y);
                line->setPen(QPen(Qt::black, 1));
                addItem(line);
            }
        }
    }
}
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    std::vector<std::tuple<int, int, int>> pieces = {
        {0, 5, 2},
        {1, 3, 1},
        {1, 8, 5},
        {-2, 0, 3},
        {-1, 6, -1}
    };

    PersistancePieceTree tree(pieces);

    TreeVisualizer scene;
    scene.visualize(tree);

    QGraphicsView view(&scene);
    view.setRenderHint(QPainter::Antialiasing);
    view.setResizeAnchor(QGraphicsView::AnchorViewCenter);
    view.setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    view.setWindowTitle("Персистентное дерево отрезков");
    view.resize(1200, 800);
    view.show();

    return app.exec();
}
