#include <iostream>
#include <cstdlib>
using namespace std;

typedef int KeyType;

typedef struct node {
    KeyType key;                
    struct node *left, *right; 
} BSTNode;

BSTNode *BSTSearch(BSTNode *T, KeyType key) {
    if (!T) return NULL;                     
    else if (T->key == key) return T;        
    else if (T->key < key)
        return BSTSearch(T->right, key);     
    else
        return BSTSearch(T->left, key);     
}

BSTNode *BSTInsert(BSTNode *T, KeyType key) {
    if (T == NULL) {                         
        T = (BSTNode *)malloc(sizeof(BSTNode));
        T->key = key;
        T->left = T->right = NULL;          
        return T;
    } else if (T->key == key)
        return T;                         
    else if (T->key > key)
        T->left = BSTInsert(T->left, key);  
    else
        T->right = BSTInsert(T->right, key); 
    return T;
}

// 算法7.8 二叉排序树的删除算法
// 根据待删除结点 p 的度分四种情况处理
BSTNode *BSTDelete(BSTNode *T, KeyType key) {
    BSTNode *p = T, *pa = NULL;   // p 指向待删除结点，pa 是其父结点

    // 第 1 步：查找 key 所在结点，确定待删除结点 p 及其父结点 pa
    while (p) {
        if (p->key == key) break;
        else if (p->key < key) { pa = p; p = p->right; }  // 进入右分支
        else { pa = p; p = p->left; }                     // 进入左分支
    }
    if (!p) return T;             // 查找不成功，直接返回根结点

    // 第 2 步：删除结点 p
    // 2.1 第 1 种情况：待删除结点 p 为叶子结点
    if (!p->left && !p->right) {
        if (pa) {                                    // 待删除结点非根结点
            if (pa->left == p) pa->left = NULL;      // p 是父结点的左孩子
            else pa->right = NULL;                   // p 是父结点的右孩子
        } else {
            T = NULL;                                // p 是根结点，删除后树为空
        }
        free(p);
    }
    // 2.2 第 2 种情况：待删除结点 p 只有右孩子
    else if (!p->left && p->right) {
        if (pa) {
            if (pa->left == p) pa->left = p->right;  // p 是父结点的左孩子
            else pa->right = p->right;               // p 是父结点的右孩子
        } else {
            T = p->right;                            // p 是根结点，右孩子成为新根
        }
        free(p);
    }
    // 2.3 第 3 种情况：待删除结点 p 只有左孩子
    else if (p->left && !p->right) {
        if (pa) {
            if (pa->left == p) pa->left = p->left;   // p 是父结点的左孩子
            else pa->right = p->left;                // p 是父结点的右孩子
        } else {
            T = p->left;                             // p 是根结点，左孩子成为新根
        }
        free(p);
    }
    // 2.4 第 4 种情况：待删除结点 p 既有左孩子又有右孩子
    else {
        // 在左分支中寻找最右端结点 q（左分支的最大值），f 是 q 的父结点
        BSTNode *f = p, *q = p->left;
        while (q->right) { f = q; q = q->right; }
        p->key = q->key;              // 以最右端结点的数值覆盖待删除结点
        // q 必然没有右孩子，至多有一个左孩子，将 q 的左孩子接到其父结点上
        if (f->right == q) f->right = q->left;
        else f->left = q->left;
        free(q);
    }
    return T;
}

void InOrderTraverse(BSTNode *T) {
    if (!T) return;
    InOrderTraverse(T->left);
    cout << T->key << ' ';
    InOrderTraverse(T->right);
}

// 销毁二叉排序树
void DestroyBST(BSTNode *T) {
    if (!T) return;
    DestroyBST(T->left);
    DestroyBST(T->right);
    free(T);
}

int main() {
    // 依次插入关键字，构造二叉排序树
    int a[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35};
    int n = sizeof(a) / sizeof(a[0]);
    BSTNode *T = NULL;
    for (int i = 0; i < n; ++i)
        T = BSTInsert(T, a[i]);

    cout << "In-order traversal (initial): ";
    InOrderTraverse(T);
    cout << "\n\n";

    // 查找测试
    int key = 40;
    cout << "Search " << key << ": " << (BSTSearch(T, key) ? "found" : "not found") << '\n';
    key = 100;
    cout << "Search " << key << ": " << (BSTSearch(T, key) ? "found" : "not found") << "\n\n";

    // 情况1：删除叶子结点 80
    T = BSTDelete(T, 80);
    cout << "Delete leaf 80:        ";
    InOrderTraverse(T);
    cout << '\n';

    // 情况3：删除只有左孩子的结点 40（其左孩子为 35）
    T = BSTDelete(T, 40);
    cout << "Delete node 40 (left only):  ";
    InOrderTraverse(T);
    cout << '\n';

    // 情况1：删除叶子结点 10（删除后结点 20 仅剩右孩子 25）
    T = BSTDelete(T, 10);
    cout << "Delete leaf 10:        ";
    InOrderTraverse(T);
    cout << '\n';

    // 情况2：删除只有右孩子的结点 20
    T = BSTDelete(T, 20);
    cout << "Delete node 20 (right only): ";
    InOrderTraverse(T);
    cout << '\n';

    // 情况4：删除有两个孩子的结点 30
    T = BSTDelete(T, 30);
    cout << "Delete node 30 (two children): ";
    InOrderTraverse(T);
    cout << '\n';

    // 情况4：删除根结点 50（有两个孩子）
    T = BSTDelete(T, 50);
    cout << "Delete root 50 (two children): ";
    InOrderTraverse(T);
    cout << '\n';

    DestroyBST(T);
    return 0;
}
