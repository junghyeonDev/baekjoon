// https://www.acmicpc.net/problem/16227
// 의약품 수송
// 다익스트라
// Edge 에 sand 값을 추가하여 모래를 씻어야하는 경우 처리

#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#define INF 1e9
using namespace std;

struct Edge {
    int to, weight, sand;
    bool operator<(const Edge &e) const {
        return weight > e.weight;
    }
};

int N, K, dist[1002];
vector<Edge> adj[1002];

void dijkstra(int start) {
    fill(dist, dist + N + 2, INF);
    priority_queue<Edge> pq;
    dist[start] = 0;
    pq.push({start, dist[start], 0});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.to;
        int cur_weight = min_edge.weight;
        int cur_sand = min_edge.sand;
        if(dist[cur] < cur_weight) {
            continue;
        }
        for(Edge &edge : adj[cur]) {
            bool cleaned = cur_sand + edge.weight > 100;
            int next = edge.to;
            int next_weight = cur_weight + edge.weight + (cleaned ? 5 : 0);
            int next_sand = edge.weight + (cleaned ? 0 : cur_sand);
            if(next_weight < dist[next]) {
                dist[next] = next_weight;
                pq.push({next, next_weight, next_sand});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 0, from, to, weight; i < K; i++) {
        cin >> from >> to >> weight;
        if(weight > 100) {
            continue;
        }
        adj[from].push_back({to, weight, 0});
        adj[to].push_back({from, weight, 0});
    }
    dijkstra(0);
    cout << dist[N + 1];
    return 0;
}