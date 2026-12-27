#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
using namespace std;

typedef char TElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

struct BiTNode {
    TElemType data;
    BiTNode *lchild, *rchild;
};
using BiTree = BiTNode*;

struct SeqStack {
    BiTree *data;
    int top;
};

// 1. 先序第一个字符为根，在中序中找到根并划分左右子树
Status CreateBiTree(BiTree &T, const char *pre, const char *in, int n) {
    T = NULL;
    if (n == 0) return OK;
    int k = 0;
    while (k < n && in[k] != pre[0]) k++;
    if (k == n) return ERROR;
    T = (BiTree)malloc(sizeof(BiTNode));
    if (!T) return ERROR;
    T->data = pre[0];
    T->lchild = T->rchild = NULL;
    if (!CreateBiTree(T->lchild, pre+1, in, k)) return ERROR;
    return CreateBiTree(T->rchild, pre+k+1, in+k+1, n-k-1);
}

// 2. 非递归后序遍历，last 指向上一个访问过的结点
void PostOrderTraverse(BiTree T, int n) {
    SeqStack S = {new BiTree[n], 0};
    BiTree p = T, last = NULL;
    while (p || S.top) {
        if (p) {
            S.data[S.top++] = p;
            p = p->lchild;
        } else {
            BiTree q = S.data[S.top-1];
            if (q->rchild && q->rchild != last)
                p = q->rchild;
            else {
                cout << q->data;
                last = q;
                S.top--;
            }
        }
    }
    cout << endl;
    delete[] S.data;
}

// 3. 销毁二叉树
void DestroyBiTree(BiTree &T) {
    if (!T) return;
    DestroyBiTree(T->lchild);
    DestroyBiTree(T->rchild);
    free(T);
    T = NULL;
}

int main(int argc, char *argv[]) {
    ifstream fin(argc > 1 ? argv[1] : "2.1.txt");
    string pre, in;
    BiTree T = NULL;
    if (!(fin >> pre >> in) || pre.size() != in.size() ||
        !CreateBiTree(T, pre.c_str(), in.c_str(), pre.size())) {
        cerr << "Invalid input." << endl;
        DestroyBiTree(T);
        return 1;
    }
    PostOrderTraverse(T, pre.size());
    DestroyBiTree(T);
    return 0;
}
