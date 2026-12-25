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

// 一趟快排：枢轴到位并返回其位置
int Partition(SqList &L, int low, int high) {
    RecordType temp = L.r[low];                      // 第一个记录作枢轴
    KeyType pivotkey = L.r[low].key;
    while (low < high) {
        while (low < high && L.r[high].key >= pivotkey) high--;
        L.r[low] = L.r[high];                        // 小者移到前端
        while (low < high && L.r[low].key <= pivotkey) low++;
        L.r[high] = L.r[low];                        // 大者移到后端
    }
    L.r[low] = temp;                                 // 枢轴到位
    return low;
}

void QSort(SqList &L, int low, int high) {
    if (low < high) {
        int pivotloc = Partition(L, low, high);
        QSort(L, low, pivotloc - 1);
        QSort(L, pivotloc + 1, high);
    }
}

void QuickSort(SqList &L) {
    QSort(L, 1, L.length);
}

int main() {
    srand((unsigned)time(NULL));
    const int n = 10000;
    SqList L;

    CreateRandomList(L, n);
    cout << "Data size: " << n << " random numbers\n";

    clock_t start = clock();
    QuickSort(L);
    clock_t end = clock();

    cout << "QuickSort   : sorted = " << (IsSorted(L) ? "yes" : "no")
         << ", time = " << double(end - start) / CLOCKS_PER_SEC * 1000.0 << " ms\n";

    return 0;
}
