// https://www.acmicpc.net/problem/1070
// 김지민의 침략
// 최대 유량, 최대 유량 최소 컷 정리, 정점 분할 + 테크닉
// 사용된 테크닉
// 정점 분할 시 capacity 를 cost + ADD(INF 를 대신할 수 있는 큰 값) 으로 설정하여
// 장애물의 개수가 최소인 상황에서 cost 의 최솟값을 계산할 수 있음

// 문제 풀이하며 직접 만든 test case

// 3 7
// -A-----
// -BCCC*-
// -------
// 1 5 10 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

// 1

// 3 3
// ABA
// -*-
// ---
// 1 10 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

// 10

// 4 4
// -A--
// -B--
// -*CD
// ----
// 1 2 3 4 5 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

// 4

// 4 7
// -A-----
// -BCDE*-
// ---F---
// -------
// 1 2 3 4 5 6 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

// 1

// 4 5
// -A---
// -CDE-
// BFG*-
// -----
// 1 2 3 4 5 6 7 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

// 3

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
#define MAX ((int)50)
#define NODE (2 * (MAX * MAX + 1)) // 정점 분할 + source
#define ADD ((int)1e7)
#define INF ((int)1e9)
using namespace std;
int N, M, cost['Z' - 'A' + 1], vertex;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[MAX][MAX];

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x, int y) : x(x), y(y) {}
    Point(int idx) : x(idx / M), y(idx % M) {}
    int index() { return x * M + y; }
    int in() { return 2 * index(); }
    int out() { return 2 * index() + 1; }
    bool is_valid() { return 0 <= x && x < N && 0 <= y && y < M; }
    bool is_border() { return x == 0 || x == N - 1 || y == 0 || y == M - 1; }
} source, sink;

struct Edge {
    int to, capacity, flow;
    Edge* reverse;
    Edge(int to, int capacity, int flow = 0) : to(to), capacity(capacity), flow(flow) {}
    int residual() const { return capacity - flow; }
    void add_flow(int amount) {
        flow += amount;
        reverse->flow -= amount;
    }
}; vector<Edge*> adj[NODE];

void add_edge(int from, int to, int capacity) {
    Edge* forward = new Edge(to, capacity);
    Edge* backward = new Edge(from, 0);
    forward->reverse = backward;
    backward->reverse = forward;
    adj[from].push_back(forward);
    adj[to].push_back(backward);
}

int maximum_flow(int source, int sink) {
    int total_flow = 0;
    while(true) {
        vector<int> parent(vertex, -1);
        vector<Edge*> edge_parent(vertex);
        queue<int> q;
        q.push(source);
        while(!q.empty() && parent[sink] == -1) {
            int cur = q.front();
            q.pop();
            for(Edge *(&e) : adj[cur]) {
                int next = e->to;
                if(parent[next] == -1 && e->residual() > 0) {
                    q.push(next);
                    parent[next] = cur;
                    edge_parent[next] = e;
                }
            }
        }
        if(parent[sink] == -1) {
            break;
        }
        int additional_flow = INF;
        for(int p = sink; p != source; p = parent[p]) {
            additional_flow = min(additional_flow, edge_parent[p]->residual());
        }
        for(int p = sink; p != source; p = parent[p]) {
            Edge *(&e) = edge_parent[p];
            e->add_flow(additional_flow);
        }
        total_flow += additional_flow;
    }
    return total_flow;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
            if(map[i][j] == '*') {
                sink = {i, j};
            }
        }
    }
    for(char c = 'A'; c <= 'Z'; c++) {
        cin >> cost[c - 'A'];
    }
    source = {N, 0};
    vertex = 2 * (N * M + 1);
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == '-') {
                continue;
            }
            Point cur = {i, j};
            add_edge(cur.in(), cur.out(), cost[map[cur.x][cur.y] - 'A'] + ADD); // 정점 분할, cost + INF 를 대신할 수 있는 큰 수
            if(cur.is_border()) { // cur 이 map 의 가장자리인 경우 source 와 연결
                add_edge(source.out(), cur.in(), INF);
            }
            for(int d = 0; d < 4; d++) {
                Point next = {i + dx[d], j + dy[d]};
                if(!next.is_valid() || map[next.x][next.y] == '-') {
                    continue;
                }
                add_edge(cur.out(), next.in(), INF); // cur -> next 연결
            }
        }
    }
    cout << maximum_flow(source.out(), sink.in()) % ADD;
    return 0;
}