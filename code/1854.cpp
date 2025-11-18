// https://www.acmicpc.net/problem/1854
// K번째 최단경로 찾기
// 다익스트라
// 기존 다익스트라에서 기존 dist 보다 작은 경로로만 갱신하지 않고
// 가능한 경로에 대해 모두 탐색하되 최대 K 개까지만 우선순위큐에 저장
// 이미 K 개의 최단경로를 탐색한 경우 K 번 재 최단경로보다
// 더 큰 거리에 대해서는 추가 탐색x

#include <iostream>
#include <vector>
#include <queue>
#define INF 100000000
using namespace std;

struct Edge {
    int to, weight;
    bool operator<(const Edge& edge) const {
        return weight > edge.weight;
    }
};

int N, M, K;
vector<Edge> adj[1001]; // operator< 에 의해 weight 내림차순
priority_queue<int> dist[1001]; // 기본 : 내림차순

void dijkstra(int start) {
    priority_queue<Edge> pq;
    dist[start].push(0);
    pq.push({start, dist[start].top()});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.to;
        int cur_weight = min_edge.weight;
        for(Edge edge : adj[cur]) {
            int to = edge.to, weight = edge.weight;
            int new_weight = cur_weight + weight;
            if(dist[to].size() == K) { // K 개의 최단 거리 존재
                if(dist[to].top() > new_weight) { // 그중 가장 큰 값보다 새로운 값이 작으면
                    dist[to].pop();
                    dist[to].push(new_weight); // 갱신
                } else { // 더 이상 탐색 필요x(pq에 추가x), 무한루트 탈출
                    continue;
                }
            } else {
                dist[to].push(new_weight);
            }
            pq.push({edge.to, new_weight});
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M >> K;
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
    }
    dijkstra(1);
    for(int i = 1; i <= N; i++) {
        if(dist[i].size() == K) {
            cout << dist[i].top() << '\n';
        } else {
            cout << -1 << '\n';
        }
    }
    return 0;
}