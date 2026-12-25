#include <iostream>
#include <cstdlib>
#include <climits>
#include <sstream>
#include <string>
using namespace std;

typedef int ElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

#define MAX_V 1000                          // 最大顶点（麦田）数目
const int INF = INT_MAX / 2;                // 定义最大值∞

enum GraphKind { DG, DN, UDG, UDN };        // 图的种类：有向图、有向网、无向图、无向网

struct VertexType {
    int code;                               // 顶点编号（麦田编号）
    ElemType info;                          // 顶点其它信息
};

// ===================== 图的邻接矩阵存储结构（顶点编号从1开始） =====================
struct MGraph {
    int arcs[MAX_V + 1][MAX_V + 1];         // 邻接矩阵，arcs[i][j]为修建水渠的费用
    int vexnum, arcnum;                     // 麦田片数与可建水渠的数量
    VertexType vexs[MAX_V + 1];             // 存放顶点信息
    GraphKind type;                         // 图的种类标志
};

// 创建无向网：输入n, m及m条水渠a b c（参照算法6.1）
Status CreateGraph(MGraph &G) {
    int i, j, k, c;
    if (!(cin >> G.vexnum >> G.arcnum)) return ERROR;
    if (G.vexnum < 1 || G.vexnum > MAX_V || G.arcnum < 0) return ERROR;
    G.type = UDN;
    for (i = 1; i <= G.vexnum; i++) {
        G.vexs[i].code = i;                     // 麦田使用1, 2, 3, ...依次标号
        G.vexs[i].info = i;
    }
    for (i = 1; i <= G.vexnum; i++)
        for (j = 1; j <= G.vexnum; j++)
            G.arcs[i][j] = (i == j) ? 0 : INF;  // 邻接矩阵初始化为极大值
    for (k = 0; k < G.arcnum; k++) {
        cin >> i >> j >> c;                     // 第i片麦田与第j片麦田之间建水渠的费用为c
        if (i < 1 || i > G.vexnum || j < 1 || j > G.vexnum) return ERROR;
        if (c < G.arcs[i][j]) {                 // 若有重边则保留费用较小的一条
            G.arcs[i][j] = c;
            G.arcs[j][i] = c;
        }
    }
    return OK;
}

// ===================== 普里姆算法求最小生成树 =====================
struct {
    int vexcode;
    int lowcost;
    bool tag;
} closest[MAX_V + 1];                           // 定义辅助数组closest的结构

int canalFrom[MAX_V], canalTo[MAX_V];           // 记录选中的水渠（最小生成树的边）

// 从水井所在的麦田v出发，采用Prim算法计算最小生成树（参照算法6.12）
// 返回最小总费用，若无法灌溉全部麦田则返回-1；cnt返回选中的水渠数目
int MinSpanningTree_Prim(MGraph &G, int v, int &cnt) {
    int i, j, k = v, min, total = 0;
    cnt = 0;
    for (j = 1; j <= G.vexnum; j++) {           // 对数组closest进行初始化处理
        closest[j].lowcost = G.arcs[v][j];
        closest[j].vexcode = v;
        closest[j].tag = false;
    }
    closest[v].lowcost = 0;                     // 标记v已经被选中（第一个被选中的顶点）
    closest[v].tag = true;
    for (i = 2; i <= G.vexnum; i++) {           // 将剩余的G.vexnum-1个顶点加入到最小生成树中
        min = INF;
        // 第1步：在数组closest中寻找lowcost域的非零最小值
        for (j = 1; j <= G.vexnum; j++) {
            if (closest[j].tag == false && closest[j].lowcost < min) {
                min = closest[j].lowcost;
                k = j;                          // 记录具有最小lowcost的元素位置
            }
        }
        if (min == INF) return -1;              // 存在无法连通的麦田
        // 第2步：选中本轮的最小权值边对应的顶点k，记录水渠(vexcode, k)
        canalFrom[cnt] = closest[k].vexcode;
        canalTo[cnt] = k;
        cnt++;
        total += min;
        closest[k].tag = true;                  // 标记k已经被选中
        // 第3步：由于顶点k的加入，对closest数组进行更新
        for (j = 1; j <= G.vexnum; j++) {
            if (closest[j].tag == false && G.arcs[k][j] < closest[j].lowcost) {
                closest[j].lowcost = G.arcs[k][j];
                closest[j].vexcode = k;
            }
        }
    }
    return total;
}

MGraph G;                                       // 邻接矩阵较大，定义为全局变量

void Solve() {
    int cnt;
    if (!CreateGraph(G)) {
        cout << "Invalid input\n";
        return;
    }
    int total = MinSpanningTree_Prim(G, 1, cnt);    // 水井在第一片麦田
    if (total < 0) {
        cout << "-1\nIt is impossible to irrigate all the fields.\n";
        return;
    }
    cout << total << '\n';
    if (cnt == 0) {
        cout << "No canal needs to be built.\n";
        return;
    }
    cout << "Build the following " << cnt << " canal" << (cnt > 1 ? "s" : "") << ": ";
    for (int i = 0; i < cnt; i++) {
        if (i > 0) cout << ", ";
        cout << "field " << canalFrom[i] << " and field " << canalTo[i];
    }
    cout << ".\n";
}

int main() {
    // 测试1：题目输入样例
    // 测试2：6片麦田、10条可建水渠
    // 测试3：麦田4无法与其它麦田连通
    istringstream input(
        "4 4  1 2 1  2 3 4  2 4 2  3 4 3 "
        "6 10  1 2 6  1 3 1  1 4 5  2 3 5  2 5 3  3 4 5  3 5 6  3 6 4  4 6 2  5 6 6 "
        "4 2  1 2 3  2 3 5 ");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());

    cout << "===== Test 1: sample input =====\n";
    Solve();
    cout << "\n===== Test 2: 6 fields, 10 canals =====\n";
    Solve();
    cout << "\n===== Test 3: disconnected fields =====\n";
    Solve();

    cin.rdbuf(oldBuf);
    return 0;
}
