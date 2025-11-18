// https://www.acmicpc.net/problem/1657
// 두부장수 장홍준
// dp, 비트마스킹
// 11111번(두부장수 장홍준 2 - MCMF) 코드 동일
// 범위가 작아서 dp 로 풀이가능
// dp 를 사용하여 푸는 것은 1648번(격자판 채우기) 참고

#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <queue>
#define MAX 50
#define NODE (2 * (MAX * MAX + 2))
#define INF 1e9
using namespace std;
int N, M, vertex;
char map[MAX][MAX];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int price[5][5] = {{10, 8, 7, 5, 1},
                   {8, 6, 4, 3, 1},
                   {7, 4, 3, 2, 1},
                   {5, 3, 2, 2, 1},
                   {1, 1, 1, 1, 0}};

struct Point {
    int x, y;
    int index() { return x * M + y; }
    int in() { return 2 * index(); }
    int out() { return 2 * index() + 1; }
    bool is_valid() { return 0 <= x && x < N && 0 <= y && y < M; }
} source, sink;

struct Edge {
    int to, capacity, cost, flow;
    Edge* reverse;
    Edge(int to, int capacity, int cost, int flow = 0) : to(to), capacity(capacity), cost(cost), flow(flow) {}
    int residual() const { return capacity - flow; }
    int add_flow(int amount) {
        flow += amount;
        reverse->flow -= amount;
        return cost * amount;
    }
}; vector<Edge*> adj[NODE];

void add_edge(int from, int to, int capacity, int cost) {
    Edge* forward = new Edge(to, capacity, cost);
    Edge* backward = new Edge(from, 0, -cost);
    forward->reverse = backward;
    backward->reverse = forward;
    adj[from].push_back(forward);
    adj[to].push_back(backward);
}

int MCMF(int source, int sink) {
    int total_cost = 0;
    while(true) {
        vector<int> parent(vertex, -1);
        vector<Edge*> edge_parent(vertex);
        vector<bool> in_queue(vertex, false);
        vector<int> dist(vertex, INF);
        queue<int> q;
        q.push(source);
        dist[source] = 0;
        in_queue[source] = true;
        while(!q.empty()) {
            int cur = q.front();
            q.pop();
            in_queue[cur] = false;
            for(Edge *(&e) : adj[cur]) {
                int next = e->to;
                if(e->residual() > 0 && dist[next] > dist[cur] + e->cost) {
                    dist[next] = dist[cur] + e->cost;
                    parent[next] = cur;
                    edge_parent[next] = e;
                    if(!in_queue[next]) {
                        q.push(next);
                        in_queue[next] = true;
                    }
                }
            }
        }
        if(parent[sink] == -1 || dist[sink] >= 0) { // **최댓값 도달**
            break;
        }
        int additional_flow = 1;
        for(int p = sink; p != source; p = parent[p]) {
            total_cost += edge_parent[p]->add_flow(additional_flow);
        }
    }
    return total_cost;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
            if(map[i][j] == 'F') { // [map[i][j] - 'A'] 로 접근하기위해 수정
                map[i][j] = 'E';
            }
        }
    }
    source = {N, 0}, sink = {N, 1};
    vertex = 2 * (N * M + 2);
    for(int x = 0; x < N; x++) {
        for(int y = 0; y < M; y++) {
            Point cur = {x, y};
            add_edge(cur.in(), cur.out(), 1, 0); // 정점 분할
            if((cur.x + cur.y) % 2 == 0) {
                add_edge(source.out(), cur.in(), 1, 0);
            } else {
                add_edge(cur.out(), sink.in(), 1, 0);
                continue; // **음의 사이클 제거**
            }
            for(int d = 0; d < 4; d++) {
                Point next = {x + dx[d], y + dy[d]};
                if(!next.is_valid()) {
                    continue;
                }
                add_edge(cur.out(), next.in(), 1, -price[map[cur.x][cur.y] - 'A'][map[next.x][next.y] - 'A']);
            }
        }
    }
    cout << -MCMF(source.out(), sink.in());
    return 0;
}