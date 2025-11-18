// https://www.acmicpc.net/problem/14285
// 간선 끊어가기
// 다익스트라
// S, T 에서 각각 다익스트라
// 각 간선을 끊었을 때 남을 간선의 가중치의 합의 최솟값을 구함

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#define INF 1e9
using namespace std;

struct Edge {
    int end, weight;
    bool operator<(const Edge& e) const {
        return weight > e.weight;
    }
};

int N, M, S, T, sum_weight = 0;
int dist_S[5001], dist_T[5001];
vector<Edge> adj[5001];
vector<pair<int,int>> edges;

void dijsktra(int start, int dist[]) {
    fill(dist, dist + N + 1, INF);
    priority_queue<Edge> pq;
    dist[start] = 0;
    pq.push({start, dist[start]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.end;
        int cur_weight = min_edge.weight;
        if(dist[cur] < cur_weight) {
            continue;
        }
        for(Edge &e : adj[cur]) {
            int next = e.end;
            int weight = e.weight;
            if(cur_weight + weight < dist[next]) {
                dist[next] = cur_weight + weight;
                pq.push({next, dist[next]});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
        edges.push_back({from, to});
        sum_weight += weight;
    }
    cin >> S >> T;
    dijsktra(S, dist_S);
    dijsktra(T, dist_T);
    int min_weight = INF;
    for(pair<int,int> &p : edges) {
        min_weight = min(min_weight, dist_S[p.first] + dist_T[p.second]);
        min_weight = min(min_weight, dist_S[p.second] + dist_T[p.first]);
    }
    cout << sum_weight - min_weight;
    return 0;
}