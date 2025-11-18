// https://www.acmicpc.net/problem/1420
// 학교 가지마!
// 최대 유량, 최대 유량 최소 컷 정리(Minimum Cut), 정점 분할
// Flow <= Max Flow = Min Cut <= Cut
// 정점 분할 : map[x][y] -> idx = x * N + y -> node_in = 2 * idx, node_out = 2 * idx + 1
// 인접 노드 간선 연결 : {x,y} 에 대해 상하좌우 네 방향
// 정점 분할 시 노드의 수가 최대 20000 이므로 인접 리스트 사용
// 인접 리스트 사용 시 index 값이 고정적이지 않으므로 필요 시 따로 저장

#include <iostream>
#include <cmath>
#include <queue>
#include <algorithm>
#include <memory.h>
#define MAX 100
#define NODE 20000 // MAX * MAX * 2
#define INF 1e9
using namespace std;
int N, M, vertex;
char map[MAX][MAX];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

struct Point {
    int x, y;
    int index() {
        return x * M + y;
    }
    int in() {
        return 2 * index();
    }
    int out() {
        return 2 * index() + 1;
    }
    bool is_valid() {
        return (0 <= x && x < N && 0 <= y && y < M);
    }
};

struct Edge {
    int to, capacity, flow;
    Edge* reverse;
    Edge(int to, int capacity, int flow = 0) : to(to), capacity(capacity), flow(flow) {}
    int residual() const {
        return capacity - flow;
    }
    void add_flow(int amount) {
        flow += amount;
        reverse->flow -= amount;
    }
};

Point K, H;
vector<Edge*> adj[NODE];

void add_edge(int from, int to, int capacity) {
    Edge* forward = new Edge(to, capacity); // from -> to
    Edge* backward = new Edge(from, 0); // to -> from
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
            for(Edge *e : adj[cur]) {
                int next = e->to;
                if(parent[next] == -1 && e->residual() > 0) {
                    q.push(next);
                    parent[next] = cur;
                    edge_parent[next] = e; // adj[NODE][NODE] 형태가 아니므로 경로 추적을 위해 edge 를 저장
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
            Edge *edge = edge_parent[p];
            edge->add_flow(additional_flow);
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
    vertex = N * M * 2;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
            if(map[i][j] == 'K') {
                K = {i, j};
            } else if(map[i][j] == 'H') {
                H = {i, j};
            }
        }
    }
    // adj
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == '#') {
                continue;
            }
            Point cur = {i, j};
            add_edge(cur.in(), cur.out(), 1); // 정점 분할
            for(int d = 0; d < 4; d++) { // 인접 노드 간선 연결
                Point next = {i + dx[d], j + dy[d]};
                if(!next.is_valid() || map[next.x][next.y] == '#') {
                    continue;
                }
                add_edge(cur.out(), next.in(), INF);
            }
        }
    }
    if(abs(K.x - H.x) + abs(K.y - H.y) <= 1) {
        cout << -1;
        return 0;
    }
    cout << maximum_flow(K.out(), H.in());
    return 0;
}