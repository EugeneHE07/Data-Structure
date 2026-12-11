// 票务候补系统： 顺序表(座位状态) + 带头结点单链表(已售名单) + 队列(候补名单) 
#include <cstdio>
#include <cstring>

const int MAXS = 100;     // 最大座位数
const int MAXQ = 256;     // 队列容量(命令数不超过200，足够)
const int NAMELEN = 41;   // 姓名最长40 + '\0'

// ---------- 顺序表：座位状态 ----------
struct SeqList {
    int n;                    // 座位总数
    bool sold[MAXS + 1];      // sold[i] 为 true 表示 i 号座位已出票(下标1..n)
};

void initSeq(SeqList *L, int n) {
    L->n = n;
    for (int i = 0; i <= MAXS; i++) L->sold[i] = false;
}

// 顺序查找最小空座号，无空座返回0
int findMinSeat(SeqList *L) {
    for (int i = 1; i <= L->n; i++)
        if (!L->sold[i]) return i;
    return 0;
}

// ---------- 带头结点单链表：已售名单(按座位号升序) ----------
struct Node {
    char name[NAMELEN];
    int seat;
    Node *next;
};

struct LinkList {
    Node *head;               // 头结点
};

void initList(LinkList *L) {
    L->head = new Node;
    L->head->next = NULL;
}
// 有序插入：找到第一个座位号大于 seat 的结点之前
void insertOrdered(LinkList *L, const char *name, int seat) {
    Node *p = L->head;
    while (p->next != NULL && p->next->seat < seat)
        p = p->next;
    Node *q = new Node;
    strcpy(q->name, name);
    q->seat = seat;
    q->next = p->next;
    p->next = q;
}
// 按姓名删除，返回被释放的座位号；找不到返回0
int removeByName(LinkList *L, const char *name) {
    Node *p = L->head;
    while (p->next != NULL && strcmp(p->next->name, name) != 0)
        p = p->next;
    if (p->next == NULL) return 0;
    Node *d = p->next;
    int seat = d->seat;
    p->next = d->next;
    delete d;
    return seat;
}

bool inList(LinkList *L, const char *name) {
    for (Node *p = L->head->next; p != NULL; p = p->next)
        if (strcmp(p->name, name) == 0) return true;
    return false;
}

int listLength(LinkList *L) {
    int c = 0;
    for (Node *p = L->head->next; p != NULL; p = p->next) c++;
    return c;
}

// ---------- 队列：候补名单(固定容量数组，不循环) ----------
struct Queue {
    char data[MAXQ][NAMELEN];
    int front, rear;          // 有效元素为 data[front..rear-1]
};

void initQueue(Queue *Q) {
    Q->front = 0;
    Q->rear = 0;
}
bool queueEmpty(Queue *Q) { return Q->front == Q->rear; }
bool queueFull(Queue *Q) { return Q->rear == MAXQ; }
void enqueue(Queue *Q, const char *name) {
    strcpy(Q->data[Q->rear], name);
    Q->rear++;
}

void dequeue(Queue *Q, char *name) {
    strcpy(name, Q->data[Q->front]);
    Q->front++;
}

bool inQueue(Queue *Q, const char *name) {
    for (int i = Q->front; i < Q->rear; i++)
        if (strcmp(Q->data[i], name) == 0) return true;
    return false;
}

// ---------- 业务操作 ----------
SeqList seats;
LinkList soldList;
Queue waitQ;

// 出票：取最小空座并有序插入已售名单
void issue(const char *name) {
    int seat = findMinSeat(&seats);
    seats.sold[seat] = true;
    insertOrdered(&soldList, name, seat);
}

void buy(const char *name) {
    if (inList(&soldList, name) || inQueue(&waitQ, name)) return;   // 重复姓名：忽略
    if (findMinSeat(&seats) > 0) issue(name);                       // 有空座直接出票
    else if (!queueFull(&waitQ)) enqueue(&waitQ, name);             // 否则进入候补
}

void refund(const char *name) {
    int seat = removeByName(&soldList, name);
    if (seat == 0) return;                       // 未出票：忽略
    seats.sold[seat] = false;
    if (!queueEmpty(&waitQ)) {                   // 候补队首兑现
        char who[NAMELEN];
        dequeue(&waitQ, who);
        issue(who);
    }
}

int main() {
    FILE *fp = fopen("tickets.txt", "r");
    if (fp == NULL) {
        printf("Cannot open tickets.txt\n");
        return 1;
    }

    int S, M;
    fscanf(fp, "%d", &S);
    fscanf(fp, "%d", &M);
    if (S < 0) S = 0;                            // 座位数限制在 0..100
    if (S > MAXS) S = MAXS;

    initSeq(&seats, S);
    initList(&soldList);
    initQueue(&waitQ);

    char cmd[10], name[NAMELEN];
    for (int i = 0; i < M; i++) {
        fscanf(fp, "%s %s", cmd, name);
        if (strcmp(cmd, "BUY") == 0) buy(name);
        else if (strcmp(cmd, "REFUND") == 0) refund(name);
    }
    fclose(fp);
    free(fp);

    // 输出已售名单
    printf("%d\n", listLength(&soldList));
    for (Node *p = soldList.head->next; p != NULL; p = p->next)
        printf("%d %s\n", p->seat, p->name);
    // 输出候补名单
    printf("%d\n", waitQ.rear - waitQ.front);
    for (int i = waitQ.front; i < waitQ.rear; i++)
        printf("%s\n", waitQ.data[i]);
    return 0;
}