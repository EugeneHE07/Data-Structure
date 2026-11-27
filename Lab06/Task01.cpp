#include <iostream>
#include <cstdlib>
#include <sstream>
using namespace std;

typedef char TElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

struct SeqStack {
    TElemType* data;
    int top, maxSize;
};

Status InitStack(SeqStack& S) {
    S.maxSize = 100;
    S.data = (TElemType*)malloc(S.maxSize * sizeof(TElemType));
    if (!S.data) return ERROR;
    S.top = 0;
    return OK;
}

Status Push(SeqStack &S, TElemType &e) {
    if(S.top == S.maxSize) return ERROR;
    S.data[S.top++] = e;
    return OK;
}

Status Pop(SeqStack &S, TElemType &e) {
    if (S.top == 0) return ERROR;
    e = S.data[--S.top];
    return OK;
}

void PrintStack (SeqStack &S) {
    for (int i = 0; i < S.top; i ++) {
        if(i > 0) {
            cout << " -> ";
        }
        cout << S.data[i];
    }
    cout << endl;
}

Status DestroyStack (SeqStack &S) {
    free(S.data);
    S.data = nullptr;
    S.top = S.maxSize = 0;
    return OK;
}

struct BiTNode {
    TElemType data;
    BiTNode *lchild, *rchild;
};
using BiTree = BiTNode*;

// 1.先序创建二叉树
Status CreateBiTree(BiTree &T) {
    char ch;
    cin >> ch;
    if(ch == '#') {
        T = nullptr;
    } else {
        T = (BiTree)malloc(sizeof(BiTNode));
        if (!T) return ERROR;
        T->data = ch;
        T->lchild = T->rchild = nullptr;
        CreateBiTree(T->lchild);
        CreateBiTree(T->rchild);
    }
    return OK;
}

// 2.销毁二叉树
Status DestroyBiTree(BiTree &T) {
    if(!T) return OK;
    DestroyBiTree(T->lchild);
    DestroyBiTree(T->rchild);
    free(T);
    T = nullptr;
    return OK;
}

void PreOrderTraverse(BiTree &T) {
    if(!T) return ;
    cout << T->data << ' ';
    PreOrderTraverse(T->lchild);
    PreOrderTraverse(T->rchild);
}

void BiTreeAllPath(BiTree T, SeqStack &S) {
    if(!T) return;
    Push(S, T->data);
    if(!T->lchild && !T->rchild) {
        PrintStack(S);
    }else {
        BiTreeAllPath(T->lchild, S);
        BiTreeAllPath(T->rchild, S);
    }
    TElemType e;
    Pop(S, e);
}

// ===================== 树（孩子-兄弟二叉链表） =====================
struct TreeNode {
    TElemType data;
    TreeNode *firstchild, *nextbrother;
};
using Tree = TreeNode*;

struct TreeQueue {
    Tree *data;
    int front, rear, maxSize;
};

Status InitQueue(TreeQueue &Q) {
    Q.maxSize = 100;
    Q.data = (Tree*)malloc(Q.maxSize * sizeof(TreeNode));
    if (!Q.data) return ERROR;
    Q.front = Q.rear = 0;
    return OK;
}

Status QueueEmpty(TreeQueue &Q) {
    return Q.front == Q.rear ? OK : ERROR;
}

Status EnQueue(TreeQueue &Q, Tree e){
    if((Q.rear + 1) % Q.maxSize == Q.front) return ERROR;
    Q.data[Q.rear] = e;
    Q.rear = (Q.rear + 1) % Q.maxSize;
    return OK;
}

Status DeQueue(TreeQueue &Q, Tree &e) {
    if(QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    Q.front = (Q.front + 1) % Q.maxSize;
    return OK;
}

Status GetHead(TreeQueue &Q, Tree &e) {
    if (QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    return OK;
}

Status DestroyQueue(TreeQueue &Q) {
    free(Q.data);
    Q.data = nullptr;
    Q.front = Q.rear = Q.maxSize = 0;
    return OK;
}

// 1.创建树结点
Tree GetTreeNode(TElemType e) {
    Tree p = (Tree)malloc(sizeof(TreeNode));
    if(!p) return nullptr;
    p->data = e;
    p->firstchild = p->nextbrother = nullptr;
    return p;        
}

// 2.创建树
Status CreateTree(Tree &T) {
    T = nullptr;
    TreeQueue Q;
    if(!InitQueue(Q)) return ERROR;
    Tree p, s ,r = nullptr;
    char fa, ch;
    for(cin >> fa >> ch; ch != '#'; cin >> fa >> ch) {
        p = GetTreeNode(ch);
        EnQueue(Q, p);
        if(fa == '#') {
            T = p;
        }else {
            GetHead(Q, s);
            while (s->data != fa) {
                DeQueue(Q, s);
                GetHead(Q, s);
            }
            if(!s->firstchild) {
                s->firstchild = p;
                r = p;
            }else {
                r->nextbrother = p;
                r = p;
            }
        }
    }
    DestroyQueue(Q);
    return OK;
}

// 3.销毁树
Status DestroyTree(Tree &T) {
    if(!T) return OK;
    DestroyTree(T->firstchild);
    DestroyTree(T->nextbrother);
    free(T);
    T = nullptr;
    return OK;
}

// 4.树的先根遍历
void PreOrderTree(Tree &T) {
    if(!T) return;
    cout << T->data << ' ';
    PreOrderTree(T->firstchild);
    PreOrderTree(T->nextbrother);
}

void TreeAllPath(Tree T, SeqStack &S) {
    TElemType e;
    if(!T) return;
    while(T) {
        Push(S, T->data);
        if(!T->firstchild) PrintStack(S);
        else TreeAllPath(T->firstchild, S);
        Pop(S, e);
        T = T->nextbrother;
    }
}

int main() {
    istringstream input(
        "ABD##EG###C#F## "
        "# A A B A C A E C D # # "
        "# A A B A C A D B E B F D G D H D I F J # #");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());

    SeqStack S;
    InitStack(S);

    // 1. 二叉树形式
    BiTree BT = nullptr;
    cout << "CreateBiTree: " << CreateBiTree(BT) << '\n';
    cout << "PreOrder: "; PreOrderTraverse(BT); cout << '\n';
    cout << "BiTreeAllPath\n";
    BiTreeAllPath(BT, S);

    // 2. 树形式（孩子-兄弟链表）
    Tree T1 = nullptr;
    cout << "\nCreateTree: " << CreateTree(T1) << '\n';
    cout << "PreOrder: "; PreOrderTree(T1); cout << '\n';
    cout << "TreeAllPath\n";
    TreeAllPath(T1, S);

    Tree T2 = nullptr;
    cout << "\nCreateTree: " << CreateTree(T2) << '\n';
    cout << "PreOrder"; PreOrderTree(T2); cout << '\n';
    cout << "TreeAllPath\n";
    TreeAllPath(T2, S);

    // 3. 空树测试
    BiTree emptyBT = nullptr;
    Tree emptyT = nullptr;
    cout << "\nEmptyTreePath"; BiTreeAllPath(emptyBT, S); cout << "None\n";
    cout << "EmptyTreePath"; TreeAllPath(emptyT, S); cout << "None\n";

    DestroyBiTree(BT);
    DestroyTree(T1);
    DestroyTree(T2);
    DestroyStack(S);
    cin.rdbuf(oldBuf);
    return 0;
}
