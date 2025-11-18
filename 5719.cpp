// https://www.acmicpc.net/problem/5719
// 거의 최단 경로
// 다익스트라
// 다익스트라 -> 최단 경로 Edge 제거 -> 다익스트라
// 최단 경로 Edge 제거 과정에서 tracking vector 활용
// N, M 의 범위가 작아 모든 Edge 방문도 가능

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <queue>
#include <vector>
#define INF 1e9
using namespace std;

struct Edge {
    int to, weight;
    bool operator<(const Edge& edge) const {
        return weight > edge.weight;
    }
};

int N, M, S, D;
int dist[500], adj[500][500];
vector<vector<int>> tracking; // 여러 개의 최단 경로가 존재할 수 있음

void dijkstra() {
    fill(dist, dist + N, INF);
    priority_queue<Edge> pq;
    dist[S] = 0;
    pq.push({S, dist[S]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.to;
        int cur_weight = min_edge.weight;
        if(dist[cur] < cur_weight) {
            continue;
        }
        for(int next = 0; next < N; next++) {
            if(adj[cur][next] == 0) {
                continue;
            }
            int next_weight = adj[cur][next];
            int new_dist = cur_weight + next_weight;
            if(new_dist < dist[next]) { // 새로운 최단 경로
                dist[next] = new_dist;
                pq.push({next, dist[next]});
                tracking[next].assign({cur}); // 기존의 경로 제거 후 새 경로 저장
            } else if(new_dist == dist[next]) { // 또다른 최단 경로
                tracking[next].push_back(cur); // 기존의 경로에 새 경로 추가
            }
        }
    }
}

void remove_shortest_path() {
    vector<bool> visited(N);
    queue<int> q;
    q.push(D);
    visited[D] = true;
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        for(int before : tracking[cur]) {
            adj[before][cur] = 0;
            if(!visited[before]) {
                visited[before] = true;
                q.push(before);
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    while(true) {
        cin >> N >> M;
        if(N == 0 && M == 0) {
            break;
        }
        memset(adj, 0, sizeof(adj));
        tracking.assign(N, {});
        cin >> S >> D;
        for(int i = 0; i < M; i++) {
            int from, to, weight;
            cin >> from >> to >> weight;
            adj[from][to] = weight;
        }
        dijkstra();
        remove_shortest_path();
        dijkstra();
        cout << (dist[D] == INF ? -1 : dist[D]) << '\n';
    }
    return 0;
}