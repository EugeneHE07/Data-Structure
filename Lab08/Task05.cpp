#include <iostream>
#include <algorithm>
using namespace std;

const int MAXV = 1000;

int cnt[MAXV + 1];

int main() {
    int n;
    cin >> n;

    int maxVal = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        cnt[x]++;
        if (x > maxVal) maxVal = x;
    }

    int vals[MAXV + 1], m = 0;
    for (int v = 0; v <= maxVal; ++v)
        if (cnt[v] > 0)
            vals[m++] = v;

    // 按出现次数降序，次数相同则值升序
    sort(vals, vals + m, [](int a, int b) {
        if (cnt[a] != cnt[b]) return cnt[a] > cnt[b];
        return a < b;
    });

    for (int i = 0; i < m; ++i)
        cout << vals[i] << ' ' << cnt[vals[i]] << '\n';

    return 0;
}
