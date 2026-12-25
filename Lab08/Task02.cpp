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

void BubbleSort(SqList &L) {
    for (int i = 1; i <= L.length - 1; ++i)
        for (int j = 1; j <= L.length - i; ++j)
            if (L.r[j].key > L.r[j + 1].key) {
                RecordType temp = L.r[j];
                L.r[j] = L.r[j + 1];
                L.r[j + 1] = temp;
            }
}

void SelectSort(SqList &L) {
    for (int i = 1; i < L.length; ++i) {
        int k = i;
        KeyType min = L.r[i].key;
        for (int j = i + 1; j <= L.length; ++j)
            if (L.r[j].key < min) {
                min = L.r[j].key;
                k = j;
            }
        RecordType temp = L.r[i];
        L.r[i] = L.r[k];
        L.r[k] = temp;
    }
}

// 合并两个有序段
void Merge(SqList &L, int low, int mid, int high) {
    RecordType T[MAXSIZE + 1];
    int i = low, j = mid + 1, k = 0;
    while (i <= mid && j <= high) {
        if (L.r[i].key <= L.r[j].key) T[k++] = L.r[i++];
        else T[k++] = L.r[j++];
    }
    while (i <= mid) T[k++] = L.r[i++];
    while (j <= high) T[k++] = L.r[j++];
    for (k = 0, i = low; i <= high; ++k, ++i)   // 送回原表
        L.r[i] = T[k];
}

void MSort(SqList &L, int len) {
    int i = 1;
    while (i + 2 * len <= L.length) {
        Merge(L, i, i + len - 1, i + 2 * len - 1);
        i = i + 2 * len;
    }
    if (i + len <= L.length)
        Merge(L, i, i + len - 1, L.length);
}

void MergeSort(SqList &L) {
    for (int len = 1; len <= L.length; len = 2 * len)
        MSort(L, len);
}

int main() {
    srand((unsigned)time(NULL));
    const int n = 10000;
    SqList L;

    cout << "Data size: " << n << " random numbers\n";

    CreateRandomList(L, n);
    clock_t start = clock();
    BubbleSort(L);
    clock_t end = clock();
    cout << "BubbleSort  : sorted = " << (IsSorted(L) ? "yes" : "no")
         << ", time = " << double(end - start) / CLOCKS_PER_SEC * 1000.0 << " ms\n";

    CreateRandomList(L, n);
    start = clock();
    SelectSort(L);
    end = clock();
    cout << "SelectSort  : sorted = " << (IsSorted(L) ? "yes" : "no")
         << ", time = " << double(end - start) / CLOCKS_PER_SEC * 1000.0 << " ms\n";

    CreateRandomList(L, n);
    start = clock();
    MergeSort(L);
    end = clock();
    cout << "MergeSort   : sorted = " << (IsSorted(L) ? "yes" : "no")
         << ", time = " << double(end - start) / CLOCKS_PER_SEC * 1000.0 << " ms\n";

    return 0;
}
