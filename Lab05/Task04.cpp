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

int DeleteXSubTree(BiTree& T, TElemType x) {
    if (T == nullptr) return 0;
    if (T->data == x) {
        DestroyBiTree(T);
        return 1;
    }
    int left = DeleteXSubTree(T->lchild, x);
    int right = DeleteXSubTree(T->rchild, x);
    return left + right;
}

BiTree NewNode(int value, BiTree left = nullptr, BiTree right = nullptr) {
    BiTree node = (BiTree)malloc(sizeof(BiTNode));
    if (!node) return nullptr;
    node->data = value;
    node->lchild = left;
    node->rchild = right;
    return node;
}


// 测试辅助：由 n 个互异随机整数建立完全二叉树（层序分配结点）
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

int CountNodes(BiTree T) {
    return T ? 1 + CountNodes(T->lchild) + CountNodes(T->rchild) : 0;
}

void PrintFourTraversals(BiTree& T) {
    cout << "PreOrder: "; PreOrderTraverse(T); cout << '\n';
    cout << "InOrder: "; InOrderTraverse(T); cout << '\n';
    cout << "PostOrder: "; PostOrderTraverse(T); cout << '\n';
    cout << "LevelOrder: "; LevelOrderTraverse(T); cout << '\n';
}

int main() {
    BiTree T = nullptr;
    cout << "Init: " << InitBiTree(T) << '\n';
    cout << "Delete empty (30): " << DeleteXSubTree(T, 30) << '\n';

    // 固定示例共有 16 个结点；两个独立子树根值为 30。
    // 其中左侧的 30 内部还有一个值为 30 的后代结点。
    T = NewNode(50,
        NewNode(20,
            NewNode(30, NewNode(30, NewNode(4)), NewNode(5)),
            NewNode(40, NewNode(7), NewNode(8))),
        NewNode(70,
            NewNode(30, NewNode(6), NewNode(12)),
            NewNode(90, NewNode(11), NewNode(13))));

    cout << "\n[Original 16-node tree]\n";
    cout << "Node count: " << CountNodes(T) << '\n';
    PrintFourTraversals(T);
    cout << "Delete x=30 (matched subtree roots): " << DeleteXSubTree(T, 30) << '\n';
    cout << "After delete count: " << CountNodes(T) << '\n';
    PrintFourTraversals(T);
    cout << "Delete absent x=999: " << DeleteXSubTree(T, 999) << '\n';
    cout << "Delete x=20: " << DeleteXSubTree(T, 20) << '\n';
    cout << "After delete 20 preorder: "; PreOrderTraverse(T); cout << '\n';
    cout << "Delete root x=50: " << DeleteXSubTree(T, 50) << '\n';
    cout << "Tree empty: " << (T == nullptr) << '\n';
    cout << "Destroy empty: " << DestroyBiTree(T) << '\n';

    // 35 个随机值，再主动制造重复的 -1：两个分支匹配、祖孙嵌套匹配
    cout << "\n[35 random nodes with repeated target values]\n";
    cout << "Create random 35: " << CreateRandomBiTree(T, 35) << '\n';
    cout << "Count before: " << CountNodes(T) << '\n';
    // 按完全二叉树的下标：1、7（在 1 的子树内）、5、29
    T->lchild->data = -1;                    // 下标 1
    T->lchild->lchild->lchild->data = -1;  // 下标 7，随下标 1 一起删除
    T->rchild->lchild->data = -1;           // 下标 5
    T->rchild->rchild->rchild->lchild->data = -1; // 下标 29，叶子
    cout << "Delete x=-1 (matched subtree roots): " << DeleteXSubTree(T, -1) << '\n';
    cout << "Count after: " << CountNodes(T) << '\n';
    cout << "Remaining preorder: "; PreOrderTraverse(T); cout << '\n';
    cout << "Destroy: " << DestroyBiTree(T) << '\n';
    cout << "Final count: " << CountNodes(T) << '\n';
    return 0;
}
