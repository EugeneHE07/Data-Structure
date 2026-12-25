#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

#define MAXSIZE 10000

typedef int KeyType;

typedef struct {
    KeyType key;
} RecordType;

typedef struct {
    RecordType r[MAXSIZE + 1];
    int length;
} SqList;

void CreateRandomList(SqList &L, int n) {
    L.length = n;
    for (int i = 1; i <= n; ++i)
        L.r[i].key = rand();
}

bool IsSorted(SqList &L) {
    for (int i = 1; i < L.length; ++i)
        if (L.r[i].key > L.r[i + 1].key)
            return false;
    return true;
}

// 堆调整：向下筛选成大顶堆
void HeapAdjust(SqList &L, int low, int high) {
    RecordType temp = L.r[low];
    int i = low, j = 2 * i;                          // j 为 i 的左孩子
    while (j <= high) {
        if (j + 1 <= high && L.r[j].key < L.r[j + 1].key) j++;  // 选较大孩子
        if (temp.key >= L.r[j].key) break;
        L.r[i] = L.r[j];                             // 大者上移
        i = j;
        j = 2 * i;
    }
    L.r[i] = temp;                                   // 放入最终位置
}

void HeapSort(SqList &L) {
    for (int i = L.length / 2; i > 0; --i)
        HeapAdjust(L, i, L.length);
    for (int i = L.length; i > 1; --i) {
        RecordType temp = L.r[1];
        L.r[1] = L.r[i];
        L.r[i] = temp;
        HeapAdjust(L, 1, i - 1);
    }
}

int main() {
    srand((unsigned)time(NULL));
    const int n = 10000;
    SqList L;

    CreateRandomList(L, n);
    cout << "Data size: " << n << " random numbers\n";

    clock_t start = clock();
    HeapSort(L);
    clock_t end = clock();

    cout << "HeapSort    : sorted = " << (IsSorted(L) ? "yes" : "no")
         << ", time = " << double(end - start) / CLOCKS_PER_SEC * 1000.0 << " ms\n";

    return 0;
}
