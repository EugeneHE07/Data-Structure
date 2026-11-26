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

Status InitQueue(SeqQueue& Q, int capacity = 100) {
    Q.maxSize = capacity;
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

int CountNodes(BiTree T);

bool IsCompleteBiTree(BiTree T) {
    if (!T) return true;
    SeqQueue Q;
    if (!InitQueue(Q, CountNodes(T) + 1)) return false;
    if (!EnQueue(Q, T)) { DestroyQueue(Q); return false; }
    bool foundGap = false;
    BiTree p = nullptr;
    while (!QueueEmpty(Q)) {
        DeQueue(Q, p);
        if (p->lchild) {
            if (foundGap) { DestroyQueue(Q); return false; }
            EnQueue(Q, p->lchild);
        } else {
            foundGap = true;
        }
        if (p->rchild) {
            if (foundGap) { DestroyQueue(Q); return false; }
            EnQueue(Q, p->rchild);
        } else {
            foundGap = true;
        }
    }
    DestroyQueue(Q);
    return true;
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
    cout << "Empty tree complete: " << IsCompleteBiTree(T) << '\n';

    T = NewNode(1);
    cout << "Single node complete: " << IsCompleteBiTree(T) << '\n';
    T->lchild = NewNode(2);
    cout << "Only left child complete: " << IsCompleteBiTree(T) << '\n';
    T->rchild = NewNode(3);
    cout << "Three nodes complete: " << IsCompleteBiTree(T) << '\n';
    T->lchild->lchild = NewNode(4);
    T->lchild->rchild = NewNode(5);
    T->rchild->lchild = NewNode(6);
    cout << "Six nodes complete: " << IsCompleteBiTree(T) << '\n';
    T->rchild->rchild = NewNode(7);
    cout << "Perfect 7 nodes complete: " << IsCompleteBiTree(T) << '\n';
    cout << "Perfect tree traversals:\n";
    PrintFourTraversals(T);
    cout << "Destroy small tree: " << DestroyBiTree(T) << '\n';

    T = NewNode(1, nullptr, NewNode(2));
    cout << "Only right child complete: " << IsCompleteBiTree(T) << '\n';
    cout << "Destroy right-only tree: " << DestroyBiTree(T) << '\n';

    cout << "\n[35 random node complete tree]\n";
    cout << "Create random 35: " << CreateRandomBiTree(T, 35) << '\n';
    cout << "Node count: " << CountNodes(T) << '\n';
    cout << "Depth: " << BiTreeDepth(T) << '\n';
    cout << "Complete: " << IsCompleteBiTree(T) << '\n';
    PrintFourTraversals(T);

    // 删除完全二叉树的最后一个结点，下标 34；仍是完全二叉树
    BiTree& last = T->lchild->lchild->lchild->rchild->rchild;
    cout << "Delete last leaf: " << DestroyBiTree(last) << '\n';
    cout << "Count after last leaf: " << CountNodes(T) << '\n';
    cout << "Complete after deleting last leaf: " << IsCompleteBiTree(T) << '\n';

    // 删除下标 31，造成空位；后面下标 32、33 的结点还存在
    BiTree& hole = T->lchild->lchild->lchild->lchild->lchild;
    cout << "Delete leaf at index 31: " << DestroyBiTree(hole) << '\n';
    cout << "Count after gap: " << CountNodes(T) << '\n';
    cout << "Complete after making gap: " << IsCompleteBiTree(T) << '\n';
    cout << "LevelOrder after gap: "; LevelOrderTraverse(T); cout << '\n';

    cout << "Destroy: " << DestroyBiTree(T) << '\n';
    cout << "Final empty complete: " << IsCompleteBiTree(T) << '\n';
    return 0;
}
