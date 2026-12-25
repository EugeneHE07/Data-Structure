#include <iostream>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

typedef int ElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

#define MAX_V 64                            // 最大顶点数目
const int INF = INT_MAX / 2;                // 定义最大值∞（取INT_MAX/2，防止相加溢出）

enum GraphKind { DG, DN, UDG, UDN };        // 图的种类：有向图、有向网、无向图、无向网

struct VertexType {
    int code;                               // 顶点编号
    ElemType info;                          // 顶点其它信息
};

// ===================== 图的邻接矩阵存储结构 =====================
struct MGraph {
    int arcs[MAX_V][MAX_V];                 // 邻接矩阵
    int vexnum, arcnum;                     // 图包含的顶点数与边的个数
    VertexType vexs[MAX_V];                 // 存放顶点信息
    GraphKind type;                         // 图的种类标志
};

// 基于邻接矩阵表示法的有向网的创建（参照算法6.1）
Status CreateGraph(MGraph &G) {
    int i, j, k, w;
    cin >> G.vexnum >> G.arcnum;                    // 输入图的基本信息，包括顶点与边的数目
    if (G.vexnum < 1 || G.vexnum > MAX_V || G.arcnum < 0) return ERROR;
    G.type = DN;
    for (i = 0; i < G.vexnum; i++) {
        cin >> G.vexs[i].code;                      // 输入顶点信息
        G.vexs[i].info = G.vexs[i].code;
    }
    for (i = 0; i < G.vexnum; i++)
        for (j = 0; j < G.vexnum; j++)
            G.arcs[i][j] = (i == j) ? 0 : INF;      // 邻接矩阵初始化，网的初始值为极大值
    for (k = 0; k < G.arcnum; k++) {
        cin >> i >> j >> w;                         // 输入一条弧<i, j>及其权值w
        if (i < 0 || i >= G.vexnum || j < 0 || j >= G.vexnum) return ERROR;
        if (w < G.arcs[i][j]) G.arcs[i][j] = w;     // 有向网只为<i, j>赋值，重边保留较小权值
    }
    return OK;
}

// ===================== 迪杰斯特拉算法 =====================
// 算法6.17 基于邻接矩阵表示法的迪杰斯特拉算法，s表示起始点编号
// dist[i]为s到顶点i的最短距离，path[i]为最短路径上顶点i的前驱
void Dijkstra(MGraph &G, int s, int dist[], int path[]) {
    bool flag[MAX_V];                               // 辅助数组，标记顶点是否已被选中
    int i, j, k, mindist;
    for (i = 0; i < G.vexnum; i++) {                // 对辅助数组做初始化
        flag[i] = false;
        dist[i] = G.arcs[s][i];
        if (dist[i] < INF) path[i] = s;
        else path[i] = -1;
    }
    flag[s] = true;                                 // 将起始点设置为被选中状态
    for (i = 0; i < G.vexnum - 1; i++) {            // 循环选中剩余的顶点
        // 第1步：寻找当前轮中离源点最近的顶点k（在dist中寻找flag为false的元素的最小值）
        k = -1;
        mindist = INF;
        for (j = 0; j < G.vexnum; j++) {
            if (flag[j] == false && dist[j] < mindist) {
                mindist = dist[j];
                k = j;
            }
        }
        if (k == -1) break;                         // 剩余顶点均不可达，算法提前结束
        flag[k] = true;                             // 找到后将其设置为选中状态
        if (mindist < INF) {
            // 第2步：根据本轮选中的顶点k，更新其他顶点到源点的距离
            for (j = 0; j < G.vexnum; j++) {
                // 顶点j经过k到源点比原来更近
                if (flag[j] == false && dist[j] > mindist + G.arcs[k][j]) {
                    dist[j] = mindist + G.arcs[k][j];
                    path[j] = k;
                }
            }
        }
    }
}

// 根据path数组递归输出从源点s到顶点v的最短路径
void PrintDijkstraPath(MGraph &G, int path[], int s, int v) {
    if (v == s) {
        cout << G.vexs[s].code;
        return;
    }
    PrintDijkstraPath(G, path, s, path[v]);
    cout << " -> " << G.vexs[v].code;
}

void PrintDijkstraResult(MGraph &G, int s, int dist[], int path[]) {
    for (int v = 0; v < G.vexnum; v++) {
        if (v == s) continue;
        cout << "  " << G.vexs[s].code << " to " << setw(2) << G.vexs[v].code << ": ";
        if (dist[v] >= INF) {
            cout << "no path\n";
            continue;
        }
        cout << "dist = " << setw(3) << dist[v] << ", path: ";
        PrintDijkstraPath(G, path, s, v);
        cout << '\n';
    }
}

// ===================== 弗洛伊德算法 =====================
// 算法6.18 基于邻接矩阵表示法的弗洛伊德算法
// D[i][j]为顶点i到顶点j的最短距离；path[i][j]=k表示顶点i到顶点j需要经过顶点k
void Floyd(MGraph &G, int D[][MAX_V], int path[][MAX_V]) {
    int i, j, k;
    for (i = 0; i < G.vexnum; i++)                  // 对辅助数组初始化
        for (j = 0; j < G.vexnum; j++) {
            D[i][j] = G.arcs[i][j];
            if (D[i][j] < INF) path[i][j] = i;
            else path[i][j] = -1;
        }
    for (k = 0; k < G.vexnum; k++) {                // 计算Dk[i][j]
        for (i = 0; i < G.vexnum; i++) {
            for (j = 0; j < G.vexnum; j++) {
                if (D[i][j] > D[i][k] + D[k][j]) {  // 更新
                    D[i][j] = D[i][k] + D[k][j];
                    path[i][j] = k;
                }
            }
        }
    }
}

// 递归输出顶点i到顶点j最短路径上的中间顶点
void PrintFloydMid(MGraph &G, int path[][MAX_V], int i, int j) {
    int k = path[i][j];
    if (k == i || k == -1) return;                  // i到j为直接相连的弧，没有中间顶点
    PrintFloydMid(G, path, i, k);
    cout << " -> " << G.vexs[k].code;
    PrintFloydMid(G, path, k, j);
}

void PrintFloydPath(MGraph &G, int D[][MAX_V], int path[][MAX_V], int i, int j) {
    cout << "  " << G.vexs[i].code << " to " << setw(2) << G.vexs[j].code << ": ";
    if (D[i][j] >= INF) {
        cout << "no path\n";
        return;
    }
    cout << "dist = " << setw(3) << D[i][j] << ", path: " << G.vexs[i].code;
    PrintFloydMid(G, path, i, j);
    cout << " -> " << G.vexs[j].code << '\n';
}

void PrintMatrix(MGraph &G, int D[][MAX_V]) {
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  ";
        for (int j = 0; j < G.vexnum; j++) {
            if (D[i][j] >= INF) cout << setw(5) << "INF";
            else cout << setw(5) << D[i][j];
        }
        cout << '\n';
    }
}

// 生成n个顶点、m条弧的有向网数据（保证从顶点0可到达所有顶点，权值1~50）
string GenNetworkData(int n, int m, unsigned int seed) {
    static bool used[MAX_V][MAX_V];
    memset(used, 0, sizeof(used));
    if (m > n * (n - 1)) m = n * (n - 1);
    srand(seed);
    ostringstream out;
    out << n << ' ' << m << '\n';
    for (int i = 0; i < n; i++) out << i << ' ';
    out << '\n';
    int cnt = 0;
    // 1. 每个顶点i(i>0)至少有一条来自编号更小顶点的弧，保证从顶点0出发均可达
    for (int i = 1; i < n && cnt < m; i++) {
        int j = rand() % i;
        used[j][i] = true;
        out << j << ' ' << i << ' ' << rand() % 50 + 1 << '\n';
        cnt++;
    }
    // 2. 随机补充其余的弧（方向任意，不含自环与重边）
    while (cnt < m) {
        int i = rand() % n, j = rand() % n;
        if (i == j || used[i][j]) continue;
        used[i][j] = true;
        out << i << ' ' << j << ' ' << rand() % 50 + 1 << '\n';
        cnt++;
    }
    return out.str();
}

int D[MAX_V][MAX_V], fpath[MAX_V][MAX_V];   // Floyd算法的辅助数组
int dist[MAX_V], dpath[MAX_V];              // Dijkstra算法的辅助数组

void RunSmallTest(const string &title) {
    static MGraph G;
    cout << "===== " << title << " =====\n";
    if (!CreateGraph(G)) {
        cout << "CreateGraph failed\n\n";
        return;
    }
    cout << "Vertices: " << G.vexnum << ", Arcs: " << G.arcnum << '\n';
    cout << "Dijkstra (source " << G.vexs[0].code << "):\n";
    Dijkstra(G, 0, dist, dpath);
    PrintDijkstraResult(G, 0, dist, dpath);

    cout << "Floyd distance matrix:\n";
    Floyd(G, D, fpath);
    PrintMatrix(G, D);
    cout << "Floyd shortest paths:\n";
    for (int i = 0; i < G.vexnum; i++)
        for (int j = 0; j < G.vexnum; j++)
            if (i != j) PrintFloydPath(G, D, fpath, i, j);
    cout << '\n';
}

void RunLargeTest(const string &title) {
    static MGraph G;
    cout << "===== " << title << " =====\n";
    if (!CreateGraph(G)) {
        cout << "CreateGraph failed\n\n";
        return;
    }
    cout << "Vertices: " << G.vexnum << ", Arcs: " << G.arcnum << '\n';
    cout << "Dijkstra (source " << G.vexs[0].code << "):\n";
    Dijkstra(G, 0, dist, dpath);
    PrintDijkstraResult(G, 0, dist, dpath);

    Floyd(G, D, fpath);
    bool same = true;
    for (int s = 0; s < G.vexnum && same; s++) {    // 以每个顶点为源点调用Dijkstra，与Floyd结果比对
        Dijkstra(G, s, dist, dpath);
        for (int v = 0; v < G.vexnum; v++)
            if (dist[v] != D[s][v]) { same = false; break; }
    }
    cout << "Floyd matches Dijkstra for all sources: " << (same ? "Yes" : "No") << '\n';

    cout << "Floyd sample paths:\n";
    int samples[][2] = {{0, 49}, {49, 0}, {10, 25}, {25, 10}, {7, 33}, {33, 7}, {48, 1}, {20, 40}};
    for (auto &p : samples)
        if (p[0] < G.vexnum && p[1] < G.vexnum)
            PrintFloydPath(G, D, fpath, p[0], p[1]);
    cout << '\n';
}

int main() {
    // 测试1：参考图6.10的有向网（Dijkstra算法示例）
    // 测试2：图6.12的有向网（Floyd算法示例）
    istringstream input(
        "5 7  0 1 2 3 4 "
        "0 1 2  0 2 6  0 3 9  1 2 3  1 4 7  2 3 1  2 4 2 "
        "3 5  0 1 2 "
        "0 1 4  0 2 11  1 0 6  1 2 2  2 0 3 ");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());
    RunSmallTest("Test 1: network of Fig 6.10 (5 vertices, 7 arcs)");
    RunSmallTest("Test 2: network of Fig 6.12 (3 vertices, 5 arcs)");

    // 测试3：随机生成的50个顶点、100条弧的有向网
    istringstream bigInput(GenNetworkData(50, 100, 2026));
    cin.rdbuf(bigInput.rdbuf());
    RunLargeTest("Test 3: large network (50 vertices, 100 arcs)");

    cin.rdbuf(oldBuf);
    return 0;
}
