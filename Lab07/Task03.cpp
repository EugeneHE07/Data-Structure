#include <iostream>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

typedef int ElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

#define MAX_V 64                        // 最大顶点数目

enum GraphKind { DG, DN, UDG, UDN };    // 图的种类：有向图、有向网、无向图、无向网

struct VertexType {
    int code;                           // 顶点编号
    ElemType info;                      // 顶点其它信息
};

// ===================== 图的邻接表存储结构 =====================
struct ArcNode {                        // 边的结点结构类型
    int adjvex;                         // 该条边的终点编号
    int weight;                         // 该条边的权值（活动持续时间）
    ArcNode *nextarc;                   // 指向下一条边的指针
};

struct VertexNode {                     // 邻接表顶点结构
    VertexType data;                    // 顶点信息
    ArcNode *firstarc;                  // 指向第一条与该顶点有关的边的指针
};

struct ALGraph {                        // 图的邻接表结构类型
    VertexNode vnode[MAX_V];            // 定义邻接表
    int vexnum, arcnum;                 // 图包含的顶点数与边的个数
    VertexType vexs[MAX_V];             // 存放顶点信息
    GraphKind type;                     // 图的种类标志
};

// ===================== 顺序栈（存放顶点编号） =====================
struct SeqStack {
    int *data;
    int top, maxSize;
};

Status InitStack(SeqStack &S) {
    S.maxSize = MAX_V;
    S.data = (int*)malloc(S.maxSize * sizeof(int));
    if (!S.data) return ERROR;
    S.top = 0;
    return OK;
}

Status StackEmpty(SeqStack &S) {
    return S.top == 0 ? OK : ERROR;
}

Status Push(SeqStack &S, int e) {
    if (S.top == S.maxSize) return ERROR;
    S.data[S.top++] = e;
    return OK;
}

Status Pop(SeqStack &S, int &e) {
    if (S.top == 0) return ERROR;
    e = S.data[--S.top];
    return OK;
}

Status DestroyStack(SeqStack &S) {
    free(S.data);
    S.data = nullptr;
    S.top = S.maxSize = 0;
    return OK;
}

// ===================== 图的基本操作 =====================
// 基于邻接表表示法的有向网的创建（参照算法6.2）
Status CreateGraph(ALGraph &G) {
    int i, j, k, w;
    ArcNode *p;
    cin >> G.vexnum >> G.arcnum;                    // 输入图的基本信息，包括顶点与边的数目
    if (G.vexnum < 1 || G.vexnum > MAX_V || G.arcnum < 0) return ERROR;
    G.type = DN;
    for (i = 0; i < G.vexnum; i++) {
        cin >> G.vexs[i].code;                      // 输入顶点信息
        G.vexs[i].info = G.vexs[i].code;
        G.vnode[i].data = G.vexs[i];
    }
    for (i = 0; i < G.vexnum; i++)
        G.vnode[i].firstarc = nullptr;              // 邻接表初始化，所有单向链表均为空表
    for (k = 0; k < G.arcnum; k++) {
        cin >> i >> j >> w;                         // 输入一条弧<i, j>及其权值w
        if (i < 0 || i >= G.vexnum || j < 0 || j >= G.vexnum) return ERROR;
        p = (ArcNode*)malloc(sizeof(ArcNode));      // 创建一个用于存放当前弧的结点p
        if (!p) return ERROR;
        p->adjvex = j;                              // 这条弧起始点是i，终止点是j
        p->weight = w;
        p->nextarc = G.vnode[i].firstarc;           // 将结点p链接到表示i号顶点的单链表中
        G.vnode[i].firstarc = p;
    }
    return OK;
}

// 销毁图
Status DestroyGraph(ALGraph &G) {
    ArcNode *p, *q;
    for (int i = 0; i < G.vexnum; i++) {
        p = G.vnode[i].firstarc;
        while (p) {
            q = p->nextarc;
            free(p);
            p = q;
        }
        G.vnode[i].firstarc = nullptr;
    }
    G.vexnum = G.arcnum = 0;
    return OK;
}

// ===================== 拓扑排序与关键路径 =====================
int ve[MAX_V], vl[MAX_V];               // 各事件（顶点）的最早开始时间与最晚开始时间

// 对各顶点求入度
void FindInDegree(ALGraph &G, int indegree[]) {
    ArcNode *p;
    for (int i = 0; i < G.vexnum; i++)
        indegree[i] = 0;
    for (int i = 0; i < G.vexnum; i++)
        for (p = G.vnode[i].firstarc; p; p = p->nextarc)
            indegree[p->adjvex]++;                  // 被指向结点的入度加1
}

// 将零入度顶点压入栈S
void PutZeroInDegreeInStack(ALGraph &G, SeqStack &S, int indegree[]) {
    for (int i = 0; i < G.vexnum; i++)
        if (indegree[i] == 0) Push(S, i);
}

// 算法6.15 拓扑排序并求解各顶点最早开始时间
// 有向网G采用邻接表存储，T为拓扑序列顶点栈，S为零入度顶点栈
Status TopologicalOrder(ALGraph &G, SeqStack &T) {
    int indegree[MAX_V];
    int i, j, k, count;
    ArcNode *p;
    SeqStack S;
    FindInDegree(G, indegree);                      // 对各顶点求入度
    InitStack(S);
    PutZeroInDegreeInStack(G, S, indegree);         // 将零入度顶点压入栈S
    InitStack(T);
    count = 0;
    for (i = 0; i < G.vexnum; i++) ve[i] = 0;       // 初始化
    cout << "Topological order: ";
    while (!StackEmpty(S)) {
        Pop(S, j); Push(T, j); count++;             // 从S栈移到T栈中
        cout << G.vexs[j].code << ' ';
        for (p = G.vnode[j].firstarc; p; p = p->nextarc) {
            k = p->adjvex;
            indegree[k]--;                          // 顶点k入度减1
            if (indegree[k] == 0) Push(S, k);       // 入度为零，压入栈S
            if (ve[j] + p->weight > ve[k]) {        // 更新ve
                ve[k] = ve[j] + p->weight;
            }
        }
    }
    cout << '\n';
    DestroyStack(S);
    if (count < G.vexnum) return ERROR;             // 图G存在回路
    else return OK;
}

// 算法6.16 求解图G的关键路径
Status CriticalPath(ALGraph &G) {
    SeqStack T;
    ArcNode *p;
    int i, j, k, ee, el, maxve;
    char tag;
    // 1. 拓扑排序并求解ve
    if (!TopologicalOrder(G, T)) {
        cout << "The graph has a cycle, critical path does not exist.\n";
        DestroyStack(T);
        return ERROR;
    }
    // 2. 求解vl
    maxve = 0;
    for (i = 0; i < G.vexnum; i++)
        if (ve[i] > maxve) maxve = ve[i];
    for (i = 0; i < G.vexnum; i++)
        vl[i] = maxve;                              // 将汇点的ve值作为初始值赋给所有顶点的vl
    while (!StackEmpty(T)) {                        // 按拓扑逆序求各顶点vl
        for (Pop(T, j), p = G.vnode[j].firstarc; p; p = p->nextarc) {
            k = p->adjvex;
            if (vl[k] - p->weight < vl[j]) vl[j] = vl[k] - p->weight;   // 更新vl[j]
        }
    }
    DestroyStack(T);

    // 输出各事件的ve、vl
    cout << "Events:\n";
    cout << "  " << setw(6) << "Vertex" << setw(6) << "ve" << setw(6) << "vl" << "  Critical\n";
    for (j = 0; j < G.vexnum; j++)
        cout << "  " << setw(6) << G.vexs[j].code << setw(6) << ve[j] << setw(6) << vl[j]
             << "  " << (ve[j] == vl[j] ? "*" : "") << '\n';

    // 3. 求ee、el和关键活动
    cout << "Activities:\n";
    cout << "  " << setw(10) << "Arc" << setw(8) << "Weight" << setw(6) << "ee" << setw(6) << "el"
         << "  Critical\n";
    for (j = 0; j < G.vexnum; j++) {
        for (p = G.vnode[j].firstarc; p; p = p->nextarc) {
            k = p->adjvex;
            ee = ve[j]; el = vl[k] - p->weight;
            tag = (ee == el) ? '*' : ' ';
            ostringstream arc;
            arc << '<' << G.vexs[j].code << ',' << G.vexs[k].code << '>';
            cout << "  " << setw(10) << arc.str() << setw(8) << p->weight << setw(6) << ee
                 << setw(6) << el << "  " << tag << '\n';   // 输出当前边是否为关键活动
        }
    }
    cout << "Critical path length: " << maxve << '\n';
    return OK;
}

// 沿关键活动输出一条从源点到汇点的关键路径（需在CriticalPath成功后调用）
void PrintOneCriticalPath(ALGraph &G) {
    int indegree[MAX_V], j = -1;
    ArcNode *p;
    FindInDegree(G, indegree);
    for (int i = 0; i < G.vexnum; i++)              // 找一个入度为0且为关键事件的源点
        if (indegree[i] == 0 && ve[i] == vl[i]) { j = i; break; }
    if (j < 0) return;
    cout << "One critical path: " << G.vexs[j].code;
    while (true) {
        for (p = G.vnode[j].firstarc; p; p = p->nextarc)
            if (ve[j] == vl[p->adjvex] - p->weight) break;  // 找到一条从j出发的关键活动
        if (!p) break;
        j = p->adjvex;
        cout << " -> " << G.vexs[j].code;
    }
    cout << '\n';
}

// ===================== 测试数据生成 =====================
// 生成n个顶点、至少m条弧的AOE网数据（顶点0为唯一源点，顶点n-1为唯一汇点，权值1~20）
string GenAOEData(int n, int m, unsigned int seed) {
    static bool used[MAX_V][MAX_V];
    int outdeg[MAX_V] = {0};
    memset(used, 0, sizeof(used));
    if (m > n * (n - 1) / 2) m = n * (n - 1) / 2;
    srand(seed);
    ostringstream arcs;
    int cnt = 0;
    // 1. 每个顶点i(i>0)至少有一条来自编号更小顶点的弧，保证只有顶点0入度为0
    for (int i = 1; i < n; i++) {
        int j = rand() % i;
        used[j][i] = true; outdeg[j]++;
        arcs << j << ' ' << i << ' ' << rand() % 20 + 1 << '\n';
        cnt++;
    }
    // 2. 每个顶点i(i<n-1)至少有一条指向编号更大顶点的弧，保证只有顶点n-1出度为0
    for (int i = 0; i < n - 1; i++) {
        if (outdeg[i] > 0) continue;
        int j = i + 1 + rand() % (n - 1 - i);
        used[i][j] = true; outdeg[i]++;
        arcs << i << ' ' << j << ' ' << rand() % 20 + 1 << '\n';
        cnt++;
    }
    // 3. 随机补充其余的弧（弧总是从小编号指向大编号，保证无环）
    while (cnt < m) {
        int i = rand() % n, j = rand() % n;
        if (i == j) continue;
        if (i > j) { int t = i; i = j; j = t; }
        if (used[i][j]) continue;
        used[i][j] = true;
        arcs << i << ' ' << j << ' ' << rand() % 20 + 1 << '\n';
        cnt++;
    }
    ostringstream out;
    out << n << ' ' << cnt << '\n';
    for (int i = 0; i < n; i++) out << i << ' ';
    out << '\n' << arcs.str();
    return out.str();
}

void RunTest(const string &title) {
    ALGraph G;
    cout << "===== " << title << " =====\n";
    if (!CreateGraph(G)) {
        cout << "CreateGraph failed\n\n";
        return;
    }
    cout << "Vertices: " << G.vexnum << ", Arcs: " << G.arcnum << '\n';
    if (CriticalPath(G)) PrintOneCriticalPath(G);
    cout << '\n';
    DestroyGraph(G);
}

int main() {
    // 测试1：图6.8的AOE网（9个事件、11个活动）
    // 测试2：含有回路的有向网
    istringstream input(
        "9 11  0 1 2 3 4 5 6 7 8 "
        "0 1 6  0 2 4  0 3 5  1 4 1  2 4 1  3 5 6 "
        "4 6 8  4 7 7  5 7 4  6 8 2  7 8 4 "
        "4 4  0 1 2 3  0 1 3  1 2 4  2 3 5  3 1 2 ");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());
    RunTest("Test 1: AOE network of Fig 6.8 (9 vertices, 11 arcs)");
    RunTest("Test 2: network with a cycle (4 vertices, 4 arcs)");

    // 测试3：随机生成的50个顶点、100条弧的AOE网
    istringstream bigInput(GenAOEData(50, 100, 2026));
    cin.rdbuf(bigInput.rdbuf());
    RunTest("Test 3: large AOE network (50 vertices, 100 arcs)");

    cin.rdbuf(oldBuf);
    return 0;
}
