#include <iostream>
#include <fstream>
#include <filesystem>
#include <queue>
#include <climits>
#include <cstdlib>
using namespace std;

typedef int Status;
const Status OK = 1;
const Status ERROR = 0;

struct ArcNode {
    int adjvex, weight;
    ArcNode *nextarc;
};

struct VertexNode {
    int label, degree;
    ArcNode *firstarc;
};

struct ALGraph {
    VertexNode *vnode;
    ArcNode *edges;
    int vexnum, arcnum;
};

// 1. 无向图邻接表。一次分配所有边结点，每条边插入两次。
Status CreateGraph(ALGraph &G, const filesystem::path &file) {
    ifstream fin(file);
    char ch;
    int u, v;
    if (!(fin >> ch >> G.vexnum >> G.arcnum) || ch != 't' ||
        G.vexnum <= 0 || G.arcnum < 0) return ERROR;
    G.vnode = new VertexNode[G.vexnum]();
    G.edges = new ArcNode[2 * G.arcnum];
    for (int i = 0; i < G.vexnum; i++) {
        if (!(fin >> ch >> u) || ch != 'v' || u < 0 || u >= G.vexnum)
            return ERROR;
        if (!(fin >> G.vnode[u].label >> G.vnode[u].degree)) return ERROR;
    }
    for (int i = 0; i < G.arcnum; i++) {
        if (!(fin >> ch >> u >> v) || ch != 'e' || u < 0 || u >= G.vexnum ||
            v < 0 || v >= G.vexnum) return ERROR;
        int w = i % 10 + 1;  // 按文件顺序循环赋权，两个方向权值相同
        G.edges[2*i] = {v, w, G.vnode[u].firstarc};
        G.vnode[u].firstarc = &G.edges[2*i];
        G.edges[2*i+1] = {u, w, G.vnode[v].firstarc};
        G.vnode[v].firstarc = &G.edges[2*i+1];
    }
    return OK;
}

void DestroyGraph(ALGraph &G) {
    delete[] G.vnode;
    delete[] G.edges;
}

// 2. 栈中保存各层尚未检查的边
int DFS(ALGraph &G, int start, ofstream &out) {
    bool *visited = new bool[G.vexnum]();
    ArcNode **stack = new ArcNode*[G.vexnum];
    int top = 0, count = 0;
    for (int i = 0; i < G.vexnum; i++) {
        int u = (start + i) % G.vexnum;
        if (visited[u]) continue;
        visited[u] = true;
        out << u << '\n';
        count++;
        stack[top++] = G.vnode[u].firstarc;
        while (top) {
            ArcNode *p = stack[top-1];
            if (!p) {
                top--;
                continue;
            }
            stack[top-1] = p->nextarc;
            int v = p->adjvex;
            if (visited[v]) continue;
            visited[v] = true;
            out << v << '\n';
            count++;
            stack[top++] = G.vnode[v].firstarc;
        }
    }
    delete[] stack;
    delete[] visited;
    return count;
}

struct SeqQueue {
    int *data;
    int front, rear;
};

int BFS(ALGraph &G, int start, ofstream &out) {
    SeqQueue Q = {new int[G.vexnum], 0, 0};
    bool *visited = new bool[G.vexnum]();
    Q.data[Q.rear++] = start;
    visited[start] = true;
    while (Q.front < Q.rear) {
        int u = Q.data[Q.front++];
        out << u << '\n';
        if (Q.front > 1000000) break;
        for (ArcNode *p = G.vnode[u].firstarc; p; p = p->nextarc) {
            int v = p->adjvex;
            if (!visited[v]) {
                visited[v] = true;
                Q.data[Q.rear++] = v;
            }
        }
    }
    delete[] Q.data;
    delete[] visited;
    return Q.front;
}

// 4. 非树边的两个端点沿双亲指针回到公共祖先，形成一个简单环
int Cycles(ALGraph &G, ofstream &out) {
    int *parent = new int[G.vexnum], *depth = new int[G.vexnum]();
    for (int i = 0; i < G.vexnum; i++) parent[i] = -1;
    SeqQueue Q = {new int[G.vexnum], 0, 0};
    int count = 0;
    for (int i = 0; i < G.vexnum && count < 3; i++) {
        if (parent[i] != -1) continue;
        parent[i] = i;
        Q.data[Q.rear++] = i;
        while (Q.front < Q.rear && count < 3) {
            int u = Q.data[Q.front++];
            for (ArcNode *p = G.vnode[u].firstarc; p && count < 3; p = p->nextarc) {
                int v = p->adjvex;
                if (parent[v] == -1) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    Q.data[Q.rear++] = v;
                    continue;
                }
                // 每条非树边只检查一次
                if (parent[v] == u || parent[u] == v || u >= v) continue;
                int a = u, b = v;
                while (depth[a] > depth[b]) a = parent[a];
                while (depth[b] > depth[a]) b = parent[b];
                while (a != b) {
                    a = parent[a];
                    b = parent[b];
                }
                int len = depth[u] + depth[v] - 2*depth[a] + 1;
                if (len < 5) continue;
                out << "t " << len << ' ' << len << '\n';
                out << "v " << a << ' ' << G.vnode[a].label << " 2\n";
                for (int x : {u, v})
                    for (int j = x; j != a; j = parent[j])
                        out << "v " << j << ' ' << G.vnode[j].label << " 2\n";
                out << "e " << u << ' ' << v << " 0\n";
                for (int x : {u, v})
                    for (int j = x; j != a; j = parent[j])
                        out << "e " << j << ' ' << parent[j] << " 0\n";
                count++;
            }
        }
    }
    delete[] Q.data;
    delete[] parent;
    delete[] depth;
    return count;
}
// 5. Prim 和 Dijkstra 均取当前代价最小的未访问顶点
typedef pair<int, int> Node; // 代价、顶点编号

void Prim(ALGraph &G, ofstream &out) {
    int *lowcost = new int[G.vexnum], *parent = new int[G.vexnum];
    bool *visited = new bool[G.vexnum]();
    priority_queue<Node, vector<Node>, greater<Node>> Q;
    int sum = 0, count = 0;
    for (int i = 0; i < G.vexnum; i++) lowcost[i] = INT_MAX;
    lowcost[0] = 0;
    Q.push({0, 0});
    while (!Q.empty()) {
        int u = Q.top().second;
        Q.pop();
        if (visited[u]) continue;
        visited[u] = true;
        if (u != 0) {
            out << parent[u] << ' ' << u << ' ' << lowcost[u] << '\n';
            sum += lowcost[u];
            count++;
        }
        for (ArcNode *p = G.vnode[u].firstarc; p; p = p->nextarc) {
            int v = p->adjvex;
            if (!visited[v] && p->weight < lowcost[v]) {
                lowcost[v] = p->weight;
                parent[v] = u;
                Q.push({lowcost[v], v});
            }
        }
    }
    if (count == G.vexnum-1)
        cout << "MST edges = " << count << ", weight = " << sum << endl;
    else cout << "Disconnected graph, no MST." << endl;
    delete[] parent;
    delete[] lowcost;
    delete[] visited;
}

void Dijkstra(ALGraph &G, int s, int t) {
    int *dist = new int[G.vexnum], *pre = new int[G.vexnum];
    priority_queue<Node, vector<Node>, greater<Node>> Q;
    for (int i = 0; i < G.vexnum; i++) dist[i] = INT_MAX;
    dist[s] = 0;
    Q.push({0, s});
    while (!Q.empty()) {
        int d = Q.top().first, u = Q.top().second;
        Q.pop();
        if (d != dist[u]) continue;
        if (u == t) break;
        for (ArcNode *p = G.vnode[u].firstarc; p; p = p->nextarc) {
            int v = p->adjvex;
            if (d + p->weight < dist[v]) {
                dist[v] = d + p->weight;
                pre[v] = u;
                Q.push({dist[v], v});
            }
        }
    }
    if (dist[t] == INT_MAX) cout << "No path." << endl;
    else {
        int *path = new int[G.vexnum], top = 0;
        for (int v = t; v != s; v = pre[v]) path[top++] = v;
        cout << "Distance = " << dist[t] << ", path = " << s;
        while (top) cout << " -> " << path[--top];
        cout << endl;
        delete[] path;
    }
    delete[] dist;
    delete[] pre;
}

// 读取数据集名称、最短路端点和可选的测试文件
Status ReadArgs(int argc, char *argv[], string &name, filesystem::path &file, int &s, int &t) {
    if (argc < 2) return ERROR;
    name = argv[1];
    if (name != "yeast" && name != "patents" && name != "eu2005") return ERROR;

    int next = 2;
    if (name == "eu2005") {
        if (argc == 2) {
            cout << "Input start and end: ";
            if (!(cin >> s >> t)) return ERROR;
        } else {
            if (argc < 4) return ERROR;
            s = atoi(argv[2]);
            t = atoi(argv[3]);
            next = 4;
        }
    }
    if (argc == next) file = filesystem::path(L"图数据") / name / "data_graph" / (name + ".graph");
    else if (argc == next + 1) file = argv[next];
    else return ERROR;
    return OK;
}

int main(int argc, char *argv[]) {
    ALGraph G = {};
    string name;
    filesystem::path file;
    int s = 0, t = 0;
    if (!ReadArgs(argc, argv, name, file, s, t)) {
        cerr << "Usage: Graph yeast | patents | eu2005 start end" << endl;
        return 1;
    }
    if (!CreateGraph(G, file) || s < 0 || t < 0 || s >= G.vexnum || t >= G.vexnum) {
        cerr << "Invalid graph or vertex." << endl;
        DestroyGraph(G);
        return 1;
    }

    cout << name << ": V = " << G.vexnum << ", E = " << G.arcnum << endl;
    ofstream out, result;
    if (name == "patents") {
        out.open("Parests-1.txt");
        result.open("cycles.txt");
        cout << "BFS = " << BFS(G, 0, out) << endl;
        cout << "Cycles = " << Cycles(G, result) << endl;
    } else {
        out.open(name == "yeast" ? "Yeast-1.txt" : "eu2005-1.txt");
        cout << "DFS = " << DFS(G, 0, out) << endl;
    }
    if (name == "eu2005") {
        result.open("mst.txt");
        Prim(G, result);
        Dijkstra(G, s, t);
    }
    DestroyGraph(G);
    out.close();
    if (result.is_open()) result.close();
    return (!out || !result) ? 1 : 0;
}
