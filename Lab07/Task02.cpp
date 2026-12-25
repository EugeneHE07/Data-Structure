#include <iostream>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <sstream>
#include <string>
using namespace std;

typedef int ElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

#define MAX_V 64                            // 最大顶点数目
#define MAX_E (MAX_V * (MAX_V - 1) / 2)     // 最大边数目（无向完全图）
const int INF = INT_MAX / 2;                // 定义最大值∞（取INT_MAX/2，防止相加溢出）

enum GraphKind { DG, DN, UDG, UDN };        // 图的种类：有向图、有向网、无向图、无向网

struct VertexType {
    int code;                               // 顶点编号
    ElemType info;                          // 顶点其它信息
};

// ===================== 图的邻接矩阵存储结构（顶点编号从1开始） =====================
struct MGraph {
    int arcs[MAX_V + 1][MAX_V + 1];         // 邻接矩阵
    int vexnum, arcnum;                     // 图包含的顶点数与边的个数
    VertexType vexs[MAX_V + 1];             // 存放顶点信息
    GraphKind type;                         // 图的种类标志
};

// 基于邻接矩阵表示法的无向网的创建（参照算法6.1）
Status CreateGraph(MGraph &G) {
    int i, j, k, w;
    cin >> G.vexnum >> G.arcnum;                    // 输入图的基本信息，包括顶点与边的数目
    if (G.vexnum < 1 || G.vexnum > MAX_V || G.arcnum < 0) return ERROR;
    G.type = UDN;
    for (i = 1; i <= G.vexnum; i++) {
        cin >> G.vexs[i].code;                      // 输入顶点信息
        G.vexs[i].info = G.vexs[i].code;
    }
    for (i = 1; i <= G.vexnum; i++)
        for (j = 1; j <= G.vexnum; j++)
            G.arcs[i][j] = (i == j) ? 0 : INF;      // 邻接矩阵初始化，网的初始值为极大值
    for (k = 0; k < G.arcnum; k++) {
        cin >> i >> j >> w;                         // 输入一条边，i、j为两个顶点的编号，w为权值
        if (i < 1 || i > G.vexnum || j < 1 || j > G.vexnum) return ERROR;
        if (w < G.arcs[i][j]) {                     // 若有重边则保留权值较小的一条
            G.arcs[i][j] = w;
            G.arcs[j][i] = w;                       // 无向网中存在一条对称的边
        }
    }
    return OK;
}

// ===================== 普里姆算法 =====================
struct {
    int vexcode;
    int lowcost;
    bool tag;
} closest[MAX_V + 1];                               // 定义辅助数组closest的结构

// 算法6.12 从顶点v出发采用Prim算法计算图的最小生成树，返回最小生成树的权值之和（不连通返回-1）
int MinSpanningTree_Prim(MGraph &G, int v) {
    int i, j, k = v, min, total = 0;
    for (j = 1; j <= G.vexnum; j++) {               // 对数组closest进行初始化处理
        closest[j].lowcost = G.arcs[v][j];
        closest[j].vexcode = v;
        closest[j].tag = false;
    }
    closest[v].lowcost = 0;                         // 标记v已经被选中（第一个被选中的顶点）
    closest[v].tag = true;
    for (i = 2; i <= G.vexnum; i++) {               // 将剩余的G.vexnum-1个顶点加入到最小生成树中
        min = INF;
        // 第1步：在数组closest中寻找lowcost域的非零最小值
        for (j = 1; j <= G.vexnum; j++) {
            if (closest[j].tag == false && closest[j].lowcost < min) {
                min = closest[j].lowcost;
                k = j;                              // 记录具有最小lowcost的元素位置
            }
        }
        if (min == INF) {                           // 剩余顶点与树不连通，最小生成树不存在
            cout << "  The graph is not connected, MST does not exist.\n";
            return -1;
        }
        // 第2步：选中本轮的最小权值边对应的顶点k
        cout << "  Edge (" << G.vexs[k].code << ", " << G.vexs[closest[k].vexcode].code
             << ") weight: " << min << '\n';
        total += min;
        closest[k].tag = true;                      // 标记k已经被选中
        // 第3步：由于顶点k的加入，对closest数组进行更新
        for (j = 1; j <= G.vexnum; j++) {
            if (closest[j].tag == false && G.arcs[k][j] < closest[j].lowcost) {
                // 不在树上的顶点到新加入树上顶点k的距离比原来的小
                closest[j].lowcost = G.arcs[k][j];
                closest[j].vexcode = k;
            }
        }
    }
    return total;
}

// ===================== 克鲁斯卡尔算法 =====================
struct Edge {
    int i, j;                                       // 选中边的两个顶点
    int cost;                                       // 选中边的权重
};

// 将图G中的边整理到edges中（从下标1开始）并按权重值从小到大排序，返回边的数目
int GetEdgesInGraph(MGraph &G, Edge edges[]) {
    int i, j, cnt = 0;
    for (i = 1; i <= G.vexnum; i++)
        for (j = i + 1; j <= G.vexnum; j++)
            if (G.arcs[i][j] < INF) {
                ++cnt;
                edges[cnt].i = i;
                edges[cnt].j = j;
                edges[cnt].cost = G.arcs[i][j];
            }
    // 直接插入排序（按权重升序），edges[0]作为监视哨
    for (i = 2; i <= cnt; i++) {
        if (edges[i].cost < edges[i - 1].cost) {
            edges[0] = edges[i];
            for (j = i - 1; edges[0].cost < edges[j].cost; j--)
                edges[j + 1] = edges[j];
            edges[j + 1] = edges[0];
        }
    }
    G.arcnum = cnt;                                 // 去除重边后的实际边数
    return cnt;
}

// 算法6.13 采用Kruscal算法计算图的最小生成树，返回选中的边数
int MinSpanningTree_Kruscal(MGraph &G, Edge result[]) {
    int parent[MAX_V + 1];                          // 用于记录每个顶点对应的集合，便于判断是否构成回路
    Edge edges[MAX_E + 1];                          // 存放图G中的边信息，从下标1开始
    int i, k, count, start, end, elem;
    // 1. 将图G中的边整理到edges中并按权重值从小到大排序
    GetEdgesInGraph(G, edges);
    // 2. 初始化parent数组
    for (i = 1; i <= G.vexnum; i++) {
        parent[i] = i;                              // 每个顶点初始化为跟自身在同一个集合
    }
    // 3. 遍历所有的边
    for (i = 1, count = 0; i <= G.arcnum; i++) {
        // 3.1 取得当前边的两个顶点编号
        start = edges[i].i;
        end = edges[i].j;
        // 3.2 判断是否会构成回路
        if (parent[start] == parent[end]) continue; // 当前边的加入会构成回路，舍弃
        // 3.3 将当前边选为最小生成树上的边
        result[count].i = edges[i].i;
        result[count].j = edges[i].j;
        result[count].cost = edges[i].cost;
        count++;
        // 3.4 更新parent集合
        elem = parent[end];
        for (k = 1; k <= G.vexnum; k++) {
            // 将所有跟顶点end在一个集合的顶点并入到跟顶点start在同一集合
            if (parent[k] == elem) parent[k] = parent[start];
        }
        if (count == G.vexnum - 1) break;           // 已找到n-1条边
    }
    return count;
}

// ===================== 测试数据生成 =====================
// 生成n个顶点、m条边的连通无向网数据（顶点编号1~n，权值1~99，固定随机种子）
string GenNetworkData(int n, int m, unsigned int seed) {
    static bool used[MAX_V + 1][MAX_V + 1];
    memset(used, 0, sizeof(used));
    if (m > n * (n - 1) / 2) m = n * (n - 1) / 2;
    srand(seed);
    ostringstream out;
    out << n << ' ' << m << '\n';
    for (int i = 1; i <= n; i++) out << i << ' ';
    out << '\n';
    int cnt = 0;
    // 1. 先随机生成一棵生成树，保证图连通
    for (int i = 2; i <= n && cnt < m; i++) {
        int j = rand() % (i - 1) + 1;
        used[i][j] = used[j][i] = true;
        out << j << ' ' << i << ' ' << rand() % 99 + 1 << '\n';
        cnt++;
    }
    // 2. 再随机补充其余的边（不含自环与重边）
    while (cnt < m) {
        int i = rand() % n + 1, j = rand() % n + 1;
        if (i == j || used[i][j]) continue;
        used[i][j] = used[j][i] = true;
        out << i << ' ' << j << ' ' << rand() % 99 + 1 << '\n';
        cnt++;
    }
    return out.str();
}

void RunTest(const string &title) {
    static MGraph G;
    static Edge result[MAX_V];
    cout << "===== " << title << " =====\n";
    if (!CreateGraph(G)) {
        cout << "CreateGraph failed\n\n";
        return;
    }
    cout << "Vertices: " << G.vexnum << ", Edges: " << G.arcnum << '\n';

    cout << "Prim (start from vertex " << G.vexs[1].code << "):\n";
    int primCost = MinSpanningTree_Prim(G, 1);
    if (primCost >= 0) cout << "  Total weight: " << primCost << '\n';

    cout << "Kruskal:\n";
    int count = MinSpanningTree_Kruscal(G, result);
    int kruskalCost = 0;
    for (int i = 0; i < count; i++) {
        cout << "  Edge (" << G.vexs[result[i].i].code << ", " << G.vexs[result[i].j].code
             << ") weight: " << result[i].cost << '\n';
        kruskalCost += result[i].cost;
    }
    if (count < G.vexnum - 1) {
        cout << "  The graph is not connected, MST does not exist.\n\n";
        return;
    }
    cout << "  Total weight: " << kruskalCost << '\n';
    cout << "Same total weight: " << (primCost == kruskalCost ? "Yes" : "No") << "\n\n";
}

int main() {
    // 测试1：参考图6.3城市公路系统网络（7个顶点、12条边）
    // 测试2：非连通网（4个顶点、2条边）
    istringstream input(
        "7 12  1 2 3 4 5 6 7 "
        "1 2 2  1 3 6  1 4 8  2 4 7  2 5 10  3 4 2 "
        "3 6 5  4 5 3  4 6 1  4 7 4  5 7 9  6 7 6 "
        "4 2  1 2 3 4  1 2 5  3 4 7 ");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());
    RunTest("Test 1: network of Fig 6.3 (7 vertices, 12 edges)");
    RunTest("Test 2: disconnected network (4 vertices, 2 edges)");

    // 测试3：随机生成的50个顶点、100条边的无向网
    istringstream bigInput(GenNetworkData(50, 100, 2026));
    cin.rdbuf(bigInput.rdbuf());
    RunTest("Test 3: large network (50 vertices, 100 edges)");

    cin.rdbuf(oldBuf);
    return 0;
}
