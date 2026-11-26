#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));
    vector<vector<bool>> mark(n, vector<bool>(m, false));

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> a[i][j];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j + 2 < m; ++j) {
            if (a[i][j] == a[i][j + 1] && a[i][j] == a[i][j + 2]) {
                mark[i][j] = mark[i][j + 1] = mark[i][j + 2] = true;
            }
        }
    }

    for (int i = 0; i + 2 < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] == a[i + 1][j] && a[i][j] == a[i + 2][j]) {
                mark[i][j] = mark[i + 1][j] = mark[i + 2][j] = true;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j > 0) cout << ' ';
            cout << (mark[i][j] ? 0 : a[i][j]);
        }
        cout << '\n';
    }
    return 0;
}
