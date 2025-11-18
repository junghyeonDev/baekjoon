// https://www.acmicpc.net/problem/2211
// 네트워크 복구
// 다익스트라, 최단 경로
// 문제를 처음 보고 다음과 같이 풀이함.
//  1. 다익스트라로 root 에서 각 정점까지의 최단 거리 계산
//  2. 다시 한 번 다익스트라 진행하여 갱신된 거리가 최단 거리이면 result 에 추가
// 한 번의 다익스트라만으로 풀 수 있음.
//  1. 다익스트라에서 갱신을 통해 최단 거리를 확정하는 횟수가 N - 1 이므로
//     사용한 간선의 개수도 N - 1 로 고정이다.
//  2. 다익스트라는 갱신될 때 마다 정점까지의 거리가 줄어듦으로 마지막 갱신이 곧 최단거리이다.
//     따라서, 한 번의 다익스트라에서 갱신 시의 사용한 간선의 출발 노드를 저장하여 마지막에 출력한다.

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
#define INF 1e9
using namespace std;

struct Edge {
    int from, to, weight;
    bool operator<(const Edge &e) const {
        return weight > e.weight;
    }
};

int N, M, root = 1, dist[1001], res[1001];
vector<Edge> adj[1001];

void dijsktra(int start) {
    fill(dist, dist + N + 1, INF);
    priority_queue<Edge> pq;
    dist[start] = 0;
    pq.push({start, start, dist[start]});
    while(!pq.empty()) {
        Edge min_edge = pq.top(); pq.pop();
        int cur = min_edge.to, cur_weight = min_edge.weight;
        if(dist[cur] < cur_weight) continue;
        for(Edge &e : adj[cur]) if(cur_weight + e.weight < dist[e.to]) {
            dist[e.to] = cur_weight + e.weight;
            pq.push({e.from, e.to, dist[e.to]});
            res[e.to] = e.from; // 추가
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0, from, to, weight; i < M; i++) {
        cin >> from >> to >> weight;
        adj[from].push_back({from, to, weight});
        adj[to].push_back({to, from, weight});
    }
    dijsktra(root);
    cout << N - 1 << '\n';
    for(int i = 2; i <= N; i++)
        cout << i << ' ' << res[i] << '\n';
    return 0;
}