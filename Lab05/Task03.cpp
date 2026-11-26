#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <stack>
#include <cstring>
#include <vector>
#include <set>
#include <random>
using namespace std;

typedef int TElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

struct BiTNode {
    TElemType data;
    BiTNode* lchild, *rchild;
};

struct SeqQueue {
    BiTNode** data;
    int front, rear, maxSize;
};

Status InitQueue(SeqQueue& Q) {
    Q.maxSize = 100;
    Q.data = (BiTNode**)malloc(Q.maxSize * sizeof(BiTNode*));
    if (!Q.data) return ERROR;
    Q.front = Q.rear = 0;
    return OK;
}

Status QueueEmpty(SeqQueue Q) {
    return Q.front == Q.rear ? OK : ERROR;
}

Status EnQueue(SeqQueue& Q, BiTNode* e) {
    if ((Q.rear + 1) % Q.maxSize == Q.front) return ERROR;
    Q.data[Q.rear] = e;
    Q.rear = (Q.rear + 1) % Q.maxSize;
    return OK;
}

Status DeQueue(SeqQueue& Q, BiTNode*& e) {
    if (QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    Q.front = (Q.front + 1) % Q.maxSize;
    return OK;
}

Status DestroyQueue(SeqQueue& Q) {
    free(Q.data);
    Q.data = nullptr;
    Q.front = Q.rear = Q.maxSize = 0;
    return OK;
}

using BiTree = BiTNode*;

Status InitBiTree(BiTree& T) {
    if (T != nullptr) return ERROR;
    T = nullptr;
    return OK;
}

Status DestroyBiTree(BiTree& T) {
    if (T == nullptr) return OK;
    DestroyBiTree(T->lchild);
    DestroyBiTree(T->rchild);
    free(T);
    T = nullptr;
    return OK;
}

int BiTreeDepth(BiTree& T) {
    if(!T) return 0;
    return max(BiTreeDepth(T->lchild),BiTreeDepth(T->rchild))+1;
}

void PreOrderTraverse(BiTree& T) {
    if (!T) return;
    cout << T->data << ' ';
    PreOrderTraverse(T->lchild);
    PreOrderTraverse(T->rchild);
}

void InOrderTraverse(BiTree& T) {
    if (!T) return;
    InOrderTraverse(T->lchild);
    cout << T->data << ' ';
    InOrderTraverse(T->rchild);
}

void PostOrderTraverse(BiTree& T) {
    if (!T) return;
    PostOrderTraverse(T->lchild);
    PostOrderTraverse(T->rchild);
    cout << T->data << ' ';
}

void PreOrderTraverse_NonRecursion(BiTree& T) {
    stack<BiTree> S;
    BiTree p = T;
    while (p || !S.empty()) {
        while (p) {
            cout << p->data << ' ';
            S.push(p);
            p = p->lchild;
        }
        if (!S.empty()) {
            p = S.top(); S.pop();
            p = p->rchild;
        }
    }
}

void InOrderTraverse_NonRecursion(BiTree T) {
    stack<BiTree> S;
    BiTree p = T;
    while (p || !S.empty()) {
        while (p) {
            S.push(p);
            p = p->lchild;
        }
        if (!S.empty()) {
            p = S.top(); S.pop();
            cout << p->data << ' ';
            p = p->rchild;
        }
    }
}

void PostOrderTraverse_NonRecursion(BiTree T) {
    struct Frame { BiTree ptr; int tag; };
    stack<Frame> S;
    BiTree p = T;
    while (p || !S.empty()) {
        while (p) {
            S.push({p, 0});
            p = p->lchild;
        }
        if (S.top().tag == 0) {
            S.top().tag = 1;
            p = S.top().ptr->rchild;
        } else {
            cout << S.top().ptr->data << ' ';
            S.pop();
        }
    }
}

void TraverseBiTree_NonRecursion(BiTree T, const char order[]) {
    if (!T || !order) return;
    if (strlen(order) != 3) return;
    string check = order;
    sort(check.begin(), check.end());
    if (check != "LRr") return;

    struct Frame { BiTree ptr; int tagIndex; };
    stack<Frame> S;
    S.push({T, 0});
    while (!S.empty()) {
        Frame x = S.top(); S.pop();
        if (x.tagIndex + 1 < 3)
            S.push({x.ptr, x.tagIndex + 1});
        switch (order[x.tagIndex]) {
            case 'L':
                if (x.ptr->lchild) S.push({x.ptr->lchild, 0});
                break;
            case 'R':
                if (x.ptr->rchild) S.push({x.ptr->rchild, 0});
                break;
            case 'r':
                cout << x.ptr->data << ' ';
                break;
        }
    }
}

void LevelOrderTraverse(BiTree T) {
    if (!T) return;
    SeqQueue Q;
    if (!InitQueue(Q)) return;
    EnQueue(Q, T);
    BiTree p;
    while (!QueueEmpty(Q)) {
        DeQueue(Q, p);
        cout << p->data << ' ';
        if (p->lchild && !EnQueue(Q, p->lchild)) break;
        if (p->rchild && !EnQueue(Q, p->rchild)) break;
    }
    DestroyQueue(Q);
}


// ========== Task03: 基于 Task02 的二叉树操作 ==========

// 1. 深度：直接复用 Task02 中的 BiTreeDepth(T)

// 2. 统计叶子结点个数
int LeafCount(BiTree T) {
    if (!T) return 0;
    if (!T->lchild && !T->rchild) return 1;
    return LeafCount(T->lchild) + LeafCount(T->rchild);
}

// 辅助函数：先序遍历时统计每一层的实际结点数
void CountLevelNodes(BiTree T, int level, vector<int>& counts) {
    if (!T) return;
    if (level >= (int)counts.size()) counts.resize(level + 1, 0);
    ++counts[level];
    CountLevelNodes(T->lchild, level + 1, counts);
    CountLevelNodes(T->rchild, level + 1, counts);
}

// 最大层宽：各层结点数的最大值
int BiTreeWidth(BiTree T) {
    vector<int> counts;
    CountLevelNodes(T, 0, counts);
    return counts.empty() ? 0 : *max_element(counts.begin(), counts.end());
}

// 3. 繁茂度 = 树的深度 * 最大层宽
int BiTreeThrive(BiTree T) {
    return BiTreeDepth(T) * BiTreeWidth(T);
}

// 4. 输出从根结点到每个叶子结点的路径
void PrintLeafPaths(BiTree T, vector<TElemType>& path) {
    if (!T) return;
    path.push_back(T->data);
    if (!T->lchild && !T->rchild) {
        for (size_t i = 0; i < path.size(); ++i) {
            if (i > 0) cout << " -> ";
            cout << path[i];
        }
        cout << '\n';
    } else {
        PrintLeafPaths(T->lchild, path);
        PrintLeafPaths(T->rchild, path);
    }
    path.pop_back();  // 回溯，恢复到父结点的路径
}

void PrintLeafPaths(BiTree T) {
    if (!T) {
        cout << "(empty tree)\n";
        return;
    }
    vector<TElemType> path;
    PrintLeafPaths(T, path);
}

// 5. 原地交换所有结点的左、右子树
Status ExchangeChild(BiTree& T) {
    if (!T) return OK;
    swap(T->lchild, T->rchild);
    ExchangeChild(T->lchild);
    ExchangeChild(T->rchild);
    return OK;
}

// 测试辅助函数：建立 n 个互不相同随机整数构成的完全二叉树
// 固定 seed，使 C++20 的不同编译器都能生成相同测试数据
Status CreateRandomBiTree(BiTree& T, int n, unsigned seed = 2026) {
    if (T != nullptr || n <= 0 || n > 900) return ERROR;
    mt19937 rng(seed);
    set<int> used;
    vector<BiTree> nodes(n, nullptr);
    for (int i = 0; i < n; ++i) {
        int x;
        do { x = 100 + (int)(rng() % 900); }
        while (!used.insert(x).second);
        nodes[i] = (BiTree)malloc(sizeof(BiTNode));
        if (!nodes[i]) {
            for (int j = 0; j < i; ++j) free(nodes[j]);
            return ERROR;
        }
        nodes[i]->data = x;
        nodes[i]->lchild = nodes[i]->rchild = nullptr;
    }
    for (int i = 0; i < n; ++i) {
        int l = 2*i + 1, r = 2*i + 2;
        if (l < n) nodes[i]->lchild = nodes[l];
        if (r < n) nodes[i]->rchild = nodes[r];
    }
    T = nodes[0];
    return OK;
}

// 累计测试：调用 Task02 已有的四种遍历
void PrintFourTraversals(BiTree& T) {
    cout << "PreOrder:   "; PreOrderTraverse(T); cout << '\n';
    cout << "InOrder:    "; InOrderTraverse(T); cout << '\n';
    cout << "PostOrder:  "; PostOrderTraverse(T); cout << '\n';
    cout << "LevelOrder: "; LevelOrderTraverse(T); cout << '\n';
}

int main() {
    BiTree T = nullptr;
    cout << "Init: " << InitBiTree(T) << '\n';
    cout << "Empty depth: " << BiTreeDepth(T) << '\n';
    cout << "Empty leaves: " << LeafCount(T) << '\n';
    cout << "Empty thrive: " << BiTreeThrive(T) << '\n';

    // Task02 要求：不少于 30 个随机整数；这里取 35 个互异值
    cout << "\nCreate 35 nodes: " << CreateRandomBiTree(T, 35) << '\n';
    cout << "\n[Original four traversals]\n";
    PrintFourTraversals(T);

    // Task03: 依次测试深度、叶子结点、繁茂度和所有路径
    cout << "\nDepth: " << BiTreeDepth(T) << '\n';
    cout << "Leaf count: " << LeafCount(T) << '\n';
    cout << "Max width: " << BiTreeWidth(T) << '\n';
    cout << "Thrive: " << BiTreeThrive(T) << '\n';
    cout << "\n[Root-to-leaf paths]\n";
    PrintLeafPaths(T);

    // 交换后，重新遍历，验证四种遍历输出已改变
    cout << "\nExchange: " << ExchangeChild(T) << '\n';
    cout << "\n[Mirrored four traversals]\n";
    PrintFourTraversals(T);
    cout << "Depth after exchange: " << BiTreeDepth(T) << '\n';
    cout << "Leaf count after exchange: " << LeafCount(T) << '\n';
    cout << "Thrive after exchange: " << BiTreeThrive(T) << '\n';
    cout << "\n[Mirrored root-to-leaf paths]\n";
    PrintLeafPaths(T);

    // 再交换一次应恢复原树；最终销毁全部结点
    cout << "\nExchange again: " << ExchangeChild(T) << '\n';
    cout << "Restored PreOrder: "; PreOrderTraverse(T); cout << '\n';
    cout << "Destroy: " << DestroyBiTree(T) << '\n';
    cout << "Depth after destroy: " << BiTreeDepth(T) << '\n';
    return 0;
}
