#include <iostream>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
using namespace std;

typedef int ElemType;
typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

#define MAX_V 128                       // 最大顶点数目

enum GraphKind { DG, DN, UDG, UDN };    // 图的种类：有向图、有向网、无向图、无向网

struct VertexType {
    int code;                           // 顶点编号
    ElemType info;                      // 顶点其它信息
};

// ===================== 图的邻接表存储结构 =====================
struct ArcNode {                        // 边的结点结构类型
    int adjvex;                         // 该条边的终点编号
    int weight;                         // 该条边的权值（用于网）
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

// ===================== 顺序循环队列（存放顶点编号） =====================
struct SeqQueue {
    int *data;
    int front, rear, maxSize;
};

Status InitQueue(SeqQueue &Q) {
    Q.maxSize = MAX_V + 1;
    Q.data = (int*)malloc(Q.maxSize * sizeof(int));
    if (!Q.data) return ERROR;
    Q.front = Q.rear = 0;
    return OK;
}

Status QueueEmpty(SeqQueue &Q) {
    return Q.front == Q.rear ? OK : ERROR;
}

Status EnQueue(SeqQueue &Q, int e) {
    if ((Q.rear + 1) % Q.maxSize == Q.front) return ERROR;
    Q.data[Q.rear] = e;
    Q.rear = (Q.rear + 1) % Q.maxSize;
    return OK;
}

Status DeQueue(SeqQueue &Q, int &e) {
    if (QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    Q.front = (Q.front + 1) % Q.maxSize;
    return OK;
}

Status DestroyQueue(SeqQueue &Q) {
    free(Q.data);
    Q.data = nullptr;
    Q.front = Q.rear = Q.maxSize = 0;
    return OK;
}

// ===================== 图的基本操作 =====================
// 算法6.2 基于邻接表表示法的无向图的创建
Status CreateGraph(ALGraph &G) {
    int i, j, k;
    ArcNode *p;
    cin >> G.vexnum >> G.arcnum;                    // 输入图的基本信息，包括顶点与边的数目
    if (G.vexnum < 0 || G.vexnum > MAX_V || G.arcnum < 0) return ERROR;
    G.type = UDG;
    for (i = 0; i < G.vexnum; i++) {
        cin >> G.vexs[i].code;                      // 输入顶点信息
        G.vexs[i].info = G.vexs[i].code;
        G.vnode[i].data = G.vexs[i];
    }
    for (i = 0; i < G.vexnum; i++)
        G.vnode[i].firstarc = nullptr;              // 邻接表初始化，所有单向链表均为空表
    for (k = 0; k < G.arcnum; k++) {
        cin >> i >> j;                              // 输入一条边，i、j表示边的两个顶点的编号
        if (i < 0 || i >= G.vexnum || j < 0 || j >= G.vexnum) return ERROR;
        p = (ArcNode*)malloc(sizeof(ArcNode));      // 创建一个用于存放当前边的结点p
        if (!p) return ERROR;
        p->adjvex = j;                              // 这条边起始点是i，终止点是j
        p->weight = 1;
        p->nextarc = G.vnode[i].firstarc;           // 将结点p链接到表示i号顶点的单链表中
        G.vnode[i].firstarc = p;
        p = (ArcNode*)malloc(sizeof(ArcNode));      // 无向图，再创建一个表示对称边的结点p
        if (!p) return ERROR;
        p->adjvex = i;                              // 这条边起始点是j，终止点是i
        p->weight = 1;
        p->nextarc = G.vnode[j].firstarc;           // 将结点p链接到表示j号顶点的单链表中
        G.vnode[j].firstarc = p;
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

// 输出邻接表
void PrintGraph(ALGraph &G) {
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  [" << G.vexs[i].code << "]";
        for (ArcNode *p = G.vnode[i].firstarc; p; p = p->nextarc)
            cout << " -> " << G.vexs[p->adjvex].code;
        cout << '\n';
    }
}

// ===================== 图的遍历 =====================
bool visit[MAX_V];                      // 访问标记辅助数组
int printCnt = 0;                       // 当前一次输出中已输出的顶点个数（用于换行）

// 访问（输出）顶点，每输出20个顶点换一行
void VisitVex(ALGraph &G, int i) {
    if (printCnt > 0 && printCnt % 20 == 0) cout << "\n     ";
    cout << G.vexs[i].code << ' ';
    printCnt++;
}

// 算法6.4 以index为起始点的深度优先遍历
void DFS(ALGraph &G, int index) {
    ArcNode *p;
    visit[index] = true;                            // 将起始点标记为已被访问的状态
    VisitVex(G, index);                             // 输出起始点的信息
    p = G.vnode[index].firstarc;                    // 指针p指向起始点的第一个邻接点
    while (p) {
        // 遍历起始点的所有邻接点，若邻接点已经被访问过，那么p继续向后遍历；
        // 否则以当前邻接点为新的起始点递归进行深度优先遍历
        if (visit[p->adjvex] == false)
            DFS(G, p->adjvex);
        p = p->nextarc;
    }
}

// 算法6.3 基于邻接表表示法的图的深度优先遍历
void DFS_Visit(ALGraph &G) {
    int i;
    printCnt = 0;
    for (i = 0; i < G.vexnum; i++)
        visit[i] = false;                           // 辅助数组初始化，初始情况下所有顶点均未被访问过
    for (i = 0; i < G.vexnum; i++) {
        if (visit[i] == false)
            DFS(G, i);                              // 对每一个未被访问过的顶点均调用一次深度优先遍历
    }
}

// 算法6.6 以index为起始点的广度优先遍历
void BFS(ALGraph &G, int index) {
    ArcNode *p;
    SeqQueue Q;                                     // 采用队列Q存放顶点编号
    int i;
    if (!InitQueue(Q)) return;
    EnQueue(Q, index);                              // 起始点入队
    visit[index] = true;                            // 入队的顶点标记为已访问状态，防止重复入队
    while (!QueueEmpty(Q)) {
        DeQueue(Q, i);                              // 队头元素出队
        VisitVex(G, i);                             // 访问队头元素
        p = G.vnode[i].firstarc;                    // 指针p指向当前队头顶点的第一个邻接点
        while (p) {
            // 若邻接点未被访问则入队，并且标记为已访问状态，防止重复入队
            if (visit[p->adjvex] == false) {
                EnQueue(Q, p->adjvex);
                visit[p->adjvex] = true;
            }
            p = p->nextarc;
        }
    }
    DestroyQueue(Q);
}

// 算法6.5 基于邻接表表示法的图的广度优先遍历
void BFS_Visit(ALGraph &G) {
    int i;
    printCnt = 0;
    for (i = 0; i < G.vexnum; i++)
        visit[i] = false;                           // 对辅助数组初始化
    for (i = 0; i < G.vexnum; i++) {
        if (visit[i] == false)
            BFS(G, i);                              // 对每一个未被访问过的顶点均调用一次广度优先遍历
    }
}

// 算法6.7 计算无向图的连通分量的个数（同时输出每个连通分量的顶点）
int GetCCNum(ALGraph &G) {
    int i, count = 0;
    for (i = 0; i < G.vexnum; i++)
        visit[i] = false;
    for (i = 0; i < G.vexnum; i++) {
        if (visit[i] == false) {
            count++;                                // 调用DFS的次数即为图的连通分量的个数
            cout << "  Component " << count << ": ";
            printCnt = 0;
            DFS(G, i);
            cout << '\n';
        }
    }
    return count;
}

// ===================== 测试数据生成 =====================
// 生成n个顶点、m条边的连通无向图数据（固定随机种子，保证结果可复现）
// 数据格式：n m / n个顶点编号 / m行边 i j
string GenGraphData(int n, int m, unsigned int seed) {
    static bool used[MAX_V][MAX_V];
    memset(used, 0, sizeof(used));
    if (m > n * (n - 1) / 2) m = n * (n - 1) / 2;
    srand(seed);
    ostringstream out;
    out << n << ' ' << m << '\n';
    for (int i = 0; i < n; i++) out << i << ' ';
    out << '\n';
    int cnt = 0;
    // 1. 先随机生成一棵生成树，保证图连通
    for (int i = 1; i < n && cnt < m; i++) {
        int j = rand() % i;
        used[i][j] = used[j][i] = true;
        out << j << ' ' << i << '\n';
        cnt++;
    }
    // 2. 再随机补充其余的边（不含自环与重边）
    while (cnt < m) {
        int i = rand() % n, j = rand() % n;
        if (i == j || used[i][j]) continue;
        used[i][j] = used[j][i] = true;
        out << i << ' ' << j << '\n';
        cnt++;
    }
    return out.str();
}

void RunTest(const string &title, bool showAdjList) {
    ALGraph G;
    cout << "===== " << title << " =====\n";
    if (!CreateGraph(G)) {
        cout << "CreateGraph failed\n\n";
        return;
    }
    cout << "Vertices: " << G.vexnum << ", Edges: " << G.arcnum << '\n';
    if (showAdjList) {
        cout << "Adjacency list:\n";
        PrintGraph(G);
    }
    cout << "DFS: "; DFS_Visit(G); cout << '\n';
    cout << "BFS: "; BFS_Visit(G); cout << '\n';
    cout << "Connected components:\n";
    int cc = GetCCNum(G);
    cout << "Number of components: " << cc << '\n';
    cout << "Is connected: " << (cc == 1 ? "Yes" : "No") << "\n\n";
    DestroyGraph(G);
}

int main() {
    // 测试1：8个顶点、9条边的连通无向图
    // 测试2：7个顶点、4条边的非连通无向图（3个连通分量）
    istringstream input(
        "8 9  0 1 2 3 4 5 6 7  0 1 0 2 1 3 1 4 2 5 2 6 3 7 4 7 5 6 "
        "7 4  0 1 2 3 4 5 6  0 1 1 2 3 4 4 5 ");
    streambuf* oldBuf = cin.rdbuf(input.rdbuf());
    RunTest("Test 1: connected graph (8 vertices, 9 edges)", true);
    RunTest("Test 2: disconnected graph (7 vertices, 4 edges)", true);

    // 测试3：随机生成的100个顶点、200条边的无向图
    istringstream bigInput(GenGraphData(100, 200, 2026));
    cin.rdbuf(bigInput.rdbuf());
    RunTest("Test 3: large graph (100 vertices, 200 edges)", false);

    cin.rdbuf(oldBuf);
    return 0;
}
