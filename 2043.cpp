// https://www.acmicpc.net/problem/2043
// 수 묶기
// 최대 유량, 최소 비용 최대 유량
// 상하좌우 묶인 두 수의 차이의 총 합의 최댓값을 출력
// 상하좌우만으로 연결가능하므로 x+y 의 홀짝에 따라 각각 sink 와 source 로 연결
// 각 정점은 한 번만 묶을 수 있으므로 정점 분할
// 최댓값을 구하는 문제이므로 -diff 를 cost 로 설정
// *1)MCMF 에서 SPFA 를 사용하기 위해 음의 사이클을 없애야함 -> x+y 가 홀수인 경우 adj 연결x
//  => 처음에 이를 해결하기 위해 충분히 큰 값 ADD 에 대해 (ADD - diff) 를 cost 로 설정함
// *2)증가경로의 source->sink dist >= 0 이면 탐색 중단(최댓값 도달)
//  => maximum flow 알고리즘 특성상 당연히 최대로 flow 를 흘려야한다고 생각하여 발견하기 힘들었음
//     "문제에서 요구하는 바에 따라서 이러한 방법을 사용할 수 있다" 정도로 이해(유사 문제 : 11111번)

// 직접 만든 테스트 케이스
// 3 3 10
// 10 1 5
// 1 1 10
// 2 1 10
// => 31

// 3 2 10
// 0 1
// 10 10
// 1 0
// => 20

#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <queue>
#define MAX 30
#define NODE (2 * (MAX * MAX + 2))
#define INF 1e9
using namespace std;
int N, M, T, vertex;
int map[MAX][MAX];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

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

    cin >> N >> M >> T;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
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
                int diff = abs(map[cur.x][cur.y] - map[next.x][next.y]);
                if(diff > T) {
                    continue;
                }
                add_edge(cur.out(), next.in(), 1, -diff);
            }
        }
    }
    cout << -MCMF(source.out(), sink.in());
    return 0;
}