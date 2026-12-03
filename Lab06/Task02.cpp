#include <iostream>
#include <cstdlib>
#include <sstream>
using namespace std;

typedef char TElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

struct TreeNode {
    TElemType data;
    TreeNode *firstchild, *nextbrother;
};
using Tree = TreeNode*;

struct SeqQueue {
    Tree *data;
    int front, rear, maxSize;
};

Status InitQueue(SeqQueue &Q) {
    Q.maxSize = 100;
    Q.data = (Tree*)malloc(Q.maxSize * sizeof(Tree));
    if (!Q.data) return ERROR;
    Q.front = Q.rear = 0;
    return OK;
}

Status QueueEmpty(SeqQueue Q) {
    return Q.front == Q.rear ? OK : ERROR;
}

Status EnQueue(SeqQueue &Q, Tree e) {
    if ((Q.rear + 1) % Q.maxSize == Q.front) return ERROR;
    Q.data[Q.rear] = e;
    Q.rear = (Q.rear + 1) % Q.maxSize;
    return OK;
}

Status DeQueue(SeqQueue &Q, Tree &e) {
    if (QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    Q.front = (Q.front + 1) % Q.maxSize;
    return OK;
}

Status GetHead(SeqQueue Q, Tree &e) {
    if (QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    return OK;
}

Status DestroyQueue(SeqQueue &Q) {
    free(Q.data);
    Q.data = nullptr;
    Q.front = Q.rear = 0;
    Q.maxSize = 0;
    return OK;
}

Tree GetTreeNode(TElemType ch) {
    Tree p = (Tree)malloc(sizeof(TreeNode));
    if (!p) return nullptr;
    p->data = ch;
    p->firstchild = p->nextbrother = nullptr;
    return p;
}

Status CreateTree(Tree &T) {
    T = nullptr;
    SeqQueue Q;
    if (!InitQueue(Q)) return ERROR;
    Tree p, s, r = nullptr;
    char fa, ch;
    for (cin >> fa >> ch; ch != '#'; cin >> fa >> ch) {
        p = GetTreeNode(ch);              // 创建结点
        EnQueue(Q, p);                    // 结点指针入队
        if (fa == '#') {
            T = p;                        // 所建结点为根结点
        } else {                          // 非根结点情况
            GetHead(Q, s);                // 取队头元素
            while (s->data != fa) {       // 查询双亲结点
                DeQueue(Q, s);
                GetHead(Q, s);
            }
            if (!s->firstchild) {
                s->firstchild = p; r = p; // 链接第一个孩子结点
            } else {
                r->nextbrother = p; r = p;// 链接其他兄弟结点
            }
        }
    }
    DestroyQueue(Q);
    return OK;
}

int TreeDepth(Tree T) {
    if (!T) return 0;
    int h1 = TreeDepth(T->firstchild);
    int h2 = TreeDepth(T->nextbrother);
    return max(h1 + 1, h2);
}

void PreOrderTree(Tree T) {
    if (!T) return;
    cout << T->data << ' ';
    PreOrderTree(T->firstchild);
    PreOrderTree(T->nextbrother);
}

Status DestroyTree(Tree &T) {
    if (!T) return OK;
    DestroyTree(T->firstchild);
    DestroyTree(T->nextbrother);
    free(T);
    T = nullptr;
    return OK;
}

int PrintLevel(Tree T, int i, int level = 1) {
    if (!T || i < level) return 0;
    int cnt = 0;
    while (T) {
        if (level == i) {
            cout << T->data << ' ';
            ++cnt;
        } else {
            cnt += PrintLevel(T->firstchild, i, level + 1);
        }
        T = T->nextbrother;
    }
    return cnt;
}

int PrintLevel_NonRecursion(Tree &T, int i) {
    if (!T || i < 1) return 0;
    SeqQueue Q;
    if (!InitQueue(Q)) return 0;
    EnQueue(Q, T);
    int level = 1, cnt = 1;
    while (!QueueEmpty(Q) && level <= i) {
        int len = cnt;
        cnt = 0;
        for (int k = 0; k < len; k++) {
            TreeNode *p;
            DeQueue(Q, p);
            while (p) {
                if (level == i) {
                    cout << p->data << ' ';
                    cnt++;
                } else if (p->firstchild) {
                    EnQueue(Q, p->firstchild);
                    cnt++;
                }
                p = p->nextbrother;  // 必须向后移动兄弟指针
            }
        }
        ++level;
    }
    DestroyQueue(Q);
    return cnt;
}

int main() {
    istringstream input("# A A B A C A D B E B F D G D H D I F J # #");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());

    Tree T = nullptr;
    cout << "CreateTree: " << CreateTree(T) << '\n';
    cout << "PreOrder: "; PreOrderTree(T); cout << '\n';
    int depth = TreeDepth(T);
    cout << "Depth: " << depth << '\n';

    for (int i = 0; i <= depth + 1; ++i) {
        cout << "\nLevel " << i << " (recursive): ";
        int c1 = PrintLevel(T, i);
        cout << ", total " << c1;
        cout << "\nLevel " << i << " (non-recursive): ";
        int c2 = PrintLevel_NonRecursion(T, i);
        cout << ", total " << c2;
    }
    cout << '\n';

    Tree E = nullptr;
    cout << "\nEmpty tree, level 1: ";
    cout << "total " << PrintLevel(E, 1) << '\n';

    DestroyTree(T);
    cin.rdbuf(oldBuf);
    return 0;
}

