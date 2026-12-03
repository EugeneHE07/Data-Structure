#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, L, t;
    cin >> n >> L >> t;

    vector<int> pos(n);
    vector<int> dir(n, 1);   // 1 表示向右，-1 表示向左

    for (int i = 0; i < n; ++i)
        cin >> pos[i];

    for (int s = 0; s < t; ++s) {
        // 1. 所有小球移动一个单位
        for (int i = 0; i < n; ++i)
            pos[i] += dir[i];

        // 2. 到达端点的小球反向
        for (int i = 0; i < n; ++i) {
            if (pos[i] == 0 || pos[i] == L)
                dir[i] = -dir[i];
        }

        // 3. 处在同一位置的两个小球相撞，各自反向
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (pos[i] == pos[j]) {
                    dir[i] = -dir[i];
                    dir[j] = -dir[j];
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << pos[i];
    }
    cout << '\n';
    return 0;
}
