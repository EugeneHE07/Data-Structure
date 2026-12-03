#include <climits>
#include <iostream>
#include <queue>
#include <string>


using namespace std;


#define INFINITY INT_MAX
#define MAX_V 20


const int OK = 1;
const int ERROR = 0;
const int OVERFLOW = -1;


typedef int Status;
typedef string ElemType;


enum GraphKind { UDG, DG, UDN, DN };


typedef struct {
    int code;
    ElemType info;
} VertexType;


typedef struct {
    int v;
    int w;
    int weight;
} ArcType;


typedef struct {
    int arcs[MAX_V][MAX_V];
    int vexnum, arcnum;
    VertexType vexs[MAX_V];
    GraphKind type;
} MGraph;


int LocateVex(const MGraph &G, int code) {
    for (int i = 0; i < G.vexnum; ++i) {
        if (G.vexs[i].code == code) {
            return i;
        }
    }
    return -1;
}


bool HasArc(const MGraph &G, int i, int j) {
    if (i < 0 || i >= G.vexnum || j < 0 || j >= G.vexnum) {
        return false;
    }
    if (G.type == UDG || G.type == DG) {
        return G.arcs[i][j] != 0;
    } else {
        return G.arcs[i][j] != INFINITY;
    }
}


int NoArcValue(GraphKind type) {
    return (type == UDG || type == DG) ? 0 : INFINITY;
}


// 1. CreateGraph(&G, V, E): build graph G according to the definitions of V and E
Status CreateGraph(MGraph &G, GraphKind type, const VertexType V[], int vexnum, const ArcType E[], int arcnum) {
    if (vexnum < 0 || vexnum > MAX_V || arcnum < 0) {
        return ERROR;
    }
    G.type = type;
    G.vexnum = vexnum;
    G.arcnum = 0;
    int noArc = NoArcValue(type);


    for (int i = 0; i < MAX_V; ++i) {
        for (int j = 0; j < MAX_V; ++j) {
            G.arcs[i][j] = noArc;
        }
    }


    for (int i = 0; i < vexnum; ++i) {
        G.vexs[i] = V[i];
    }


    for (int k = 0; k < arcnum; ++k) {
        int i = LocateVex(G, E[k].v);
        int j = LocateVex(G, E[k].w);
        if (i == -1 || j == -1) {
            return ERROR;
        }
        int w = (type == UDG || type == DG) ? 1 : E[k].weight;
        if (!HasArc(G, i, j)) {
            ++G.arcnum;
        }
        G.arcs[i][j] = w;
        if (type == UDG || type == UDN) {
            G.arcs[j][i] = w;
        }
    }
    return OK;
}


// 2. DestroyGraph(&G): destroy graph G
Status DestroyGraph(MGraph &G) {
    int noArc = NoArcValue(G.type);
    for (int i = 0; i < G.vexnum; ++i) {
        G.vexs[i].code = -1;
        G.vexs[i].info.clear();
        for (int j = 0; j < G.vexnum; ++j) {
            G.arcs[i][j] = noArc;
        }
    }
    G.vexnum = 0;
    G.arcnum = 0;
    return OK;
}


// 3. GetVex(G, v): return the element value of vertex v (by code)
ElemType GetVex(const MGraph &G, int v) {
    int idx = LocateVex(G, v);
    if (idx == -1) {
        return "";
    }
    return G.vexs[idx].info;
}


// 4. FirstAdjVex(G, v): return the code of the first adjacent vertex of vertex v
int FirstAdjVex(const MGraph &G, int v) {
    int idx = LocateVex(G, v);
    if (idx == -1) {
        return -1;
    }
    for (int j = 0; j < G.vexnum; ++j) {
        if (HasArc(G, idx, j)) {
            return G.vexs[j].code;
        }
    }
    return -1;
}


// 5. NextAdjVex(G, v, w): return the code of the next adjacent vertex of v after w
int NextAdjVex(const MGraph &G, int v, int w) {
    int vIdx = LocateVex(G, v);
    int wIdx = LocateVex(G, w);
    if (vIdx == -1 || wIdx == -1 || !HasArc(G, vIdx, wIdx)) {
        return -1;
    }
    for (int j = wIdx + 1; j < G.vexnum; ++j) {
        if (HasArc(G, vIdx, j)) {
            return G.vexs[j].code;
        }
    }
    return -1;
}


// Visit function
void PrintVertex(const VertexType &v) {
    cout << v.code << "(" << v.info << ") ";
}


// Recursive DFS helper function
void DFS(const MGraph &G, int vCode, bool visited[],
         void (*visit)(const VertexType &)) {
    int vIdx = LocateVex(G, vCode);
    if (vIdx == -1 || visited[vIdx]) {
        return;
    }
    visited[vIdx] = true;
    visit(G.vexs[vIdx]);


    for (int wCode = FirstAdjVex(G, vCode); wCode != -1;
         wCode = NextAdjVex(G, vCode, wCode)) {
        int wIdx = LocateVex(G, wCode);
        if (wIdx != -1 && !visited[wIdx]) {
            DFS(G, wCode, visited, visit);
        }
    }
}


// 6. DFSTraverse(G): depth-first traversal of the graph
void DFSTraverse(const MGraph &G, void (*visit)(const VertexType &) = PrintVertex) {
    bool visited[MAX_V] = {false};
    for (int i = 0; i < G.vexnum; ++i) {
        if (!visited[i]) {
            DFS(G, G.vexs[i].code, visited, visit);
        }
    }
}


// 7. BFSTraverse(G): breadth-first traversal of the graph
void BFSTraverse(const MGraph &G, void (*visit)(const VertexType &) = PrintVertex) {
    bool visited[MAX_V] = {false};
    queue<int> q;


    for (int i = 0; i < G.vexnum; ++i) {
        if (!visited[i]) {
            visited[i] = true;
            visit(G.vexs[i]);
            q.push(G.vexs[i].code);


            while (!q.empty()) {
                int uCode = q.front();
                q.pop();
                for (int wCode = FirstAdjVex(G, uCode); wCode != -1;
                     wCode = NextAdjVex(G, uCode, wCode)) {
                    int wIdx = LocateVex(G, wCode);
                    if (wIdx != -1 && !visited[wIdx]) {
                        visited[wIdx] = true;
                        visit(G.vexs[wIdx]);
                        q.push(wCode);
                    }
                }
            }
        }
    }
}


// 8. InsertVex(&G, v): add a new vertex v to the graph
Status InsertVex(MGraph &G, const VertexType &v) {
    if (G.vexnum >= MAX_V) {
        return OVERFLOW;
    }
    if (LocateVex(G, v.code) != -1) {
        return ERROR; // vertex code already exists
    }
    int idx = G.vexnum;
    G.vexs[idx] = v;
    int noArc = NoArcValue(G.type);
    for (int i = 0; i <= idx; ++i) {
        G.arcs[idx][i] = noArc;
        G.arcs[i][idx] = noArc;
    }
    ++G.vexnum;
    return OK;
}


// 9. InsertArc(&G, v, w): add a new arc <v, w> to the graph
//    For an undirected graph/network, the symmetric arc <w, v> must also be added
Status InsertArc(MGraph &G, int v, int w, int weight = 1) {
    int i = LocateVex(G, v);
    int j = LocateVex(G, w);
    if (i == -1 || j == -1 || i == j) {
        return ERROR;
    }
    int val = (G.type == UDG || G.type == DG) ? 1 : weight;
    if (!HasArc(G, i, j)) {
        ++G.arcnum;
    }
    G.arcs[i][j] = val;
    if (G.type == UDG || G.type == UDN) {
        G.arcs[j][i] = val;
    }
    return OK;
}


// 10. DeleteVex(&G, v): delete vertex v and all arcs incident to it
Status DeleteVex(MGraph &G, int v) {
    int idx = LocateVex(G, v);
    if (idx == -1) {
        return ERROR;
    }


    for (int i = 0; i < G.vexnum; ++i) {
        if (HasArc(G, idx, i)) {
            --G.arcnum;
        }
        if ((G.type == DG || G.type == DN) && i != idx && HasArc(G, i, idx)) {
            --G.arcnum;
        }
    }


    for (int i = idx; i < G.vexnum - 1; ++i) {
        G.vexs[i] = G.vexs[i + 1];
    }


    for (int i = idx; i < G.vexnum - 1; ++i) {
        for (int j = 0; j < G.vexnum; ++j) {
            G.arcs[i][j] = G.arcs[i + 1][j];
        }
    }


    for (int i = 0; i < G.vexnum - 1; ++i) {
        for (int j = idx; j < G.vexnum - 1; ++j) {
            G.arcs[i][j] = G.arcs[i][j + 1];
        }
    }


    int noArc = NoArcValue(G.type);
    for (int i = 0; i < G.vexnum; ++i) {
        G.arcs[G.vexnum - 1][i] = noArc;
        G.arcs[i][G.vexnum - 1] = noArc;
    }
    --G.vexnum;
    return OK;
}


// 11. DeleteArc(&G, v, w): delete the arc <v, w> from the graph
//     For an undirected graph/network, the symmetric arc <w, v> must also be deleted
Status DeleteArc(MGraph &G, int v, int w) {
    int i = LocateVex(G, v);
    int j = LocateVex(G, w);
    if (i == -1 || j == -1 || !HasArc(G, i, j)) {
        return ERROR;
    }
    int noArc = NoArcValue(G.type);
    G.arcs[i][j] = noArc;
    if (G.type == UDG || G.type == UDN) {
        G.arcs[j][i] = noArc;
    }
    --G.arcnum;
    return OK;
}


// Helper function: print the adjacency matrix
void PrintMatrix(const MGraph &G) {
    cout << "Vertex count: " << G.vexnum << ", edge count: " << G.arcnum << "\n";
    cout << "Adjacency matrix:\n   ";
    for (int j = 0; j < G.vexnum; ++j) {
        cout << G.vexs[j].code << "(" << G.vexs[j].info << ") ";
    }
    cout << "\n";
    for (int i = 0; i < G.vexnum; ++i) {
        cout << G.vexs[i].code << "  ";
        for (int j = 0; j < G.vexnum; ++j) {
            if (G.arcs[i][j] == INFINITY) {
                cout << "INF  ";
            } else {
                cout << G.arcs[i][j] << "    ";
            }
        }
        cout << "\n";
    }
}


int main() {
    MGraph G;
    VertexType V[] = {{0, "V0"}, {1, "V1"}, {2, "V2"}, {3, "V3"}, {4, "V4"}};
    ArcType E[] = {{0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}, {3, 4, 1}};



    // 1. CreateGraph
    CreateGraph(G, UDG, V, 5, E, 5);
    cout << "=== 1. CreateGraph: build an undirected graph ===\n";
    PrintMatrix(G);



    // 3. GetVex
    cout << "\n=== 3. GetVex ===\n";
    cout << "Element value of vertex 2: " << GetVex(G, 2) << "\n";



    // 4 & 5. FirstAdjVex & NextAdjVex
    cout << "\n=== 4 & 5. FirstAdjVex & NextAdjVex ===\n";
    int first = FirstAdjVex(G, 3);
    int next = NextAdjVex(G, 3, first);
    cout << "First adjacent vertex of vertex 3: " << first
         << ", next adjacent vertex: " << next << "\n";



    // 6 & 7. DFSTraverse & BFSTraverse
    cout << "\n=== 6. DFSTraverse ===\n";
    DFSTraverse(G);
    cout << "\n=== 7. BFSTraverse ===\n";
    BFSTraverse(G);
    cout << "\n";



    // 8 & 9. InsertVex & InsertArc
    cout << "\n=== 8 & 9. InsertVex(5, V5) & InsertArc(4, 5) ===\n";
    InsertVex(G, {5, "V5"});
    InsertArc(G, 4, 5);
    PrintMatrix(G);



    // 11. DeleteArc
    cout << "\n=== 11. DeleteArc(0, 2) ===\n";
    DeleteArc(G, 0, 2);
    PrintMatrix(G);



    // 10. DeleteVex
    cout << "\n=== 10. DeleteVex(3) ===\n";
    DeleteVex(G, 3);
    PrintMatrix(G);



    cout << "\nDFS traversal after deleting vertex 3: ";
    DFSTraverse(G);
    cout << "\nBFS traversal after deleting vertex 3: ";
    BFSTraverse(G);
    cout << "\n";



    // 2. DestroyGraph
    cout << "\n=== 2. DestroyGraph ===\n";
    DestroyGraph(G);
    cout << "Vertex count after destroy: " << G.vexnum
         << ", edge count: " << G.arcnum << "\n";



    return 0;
}
