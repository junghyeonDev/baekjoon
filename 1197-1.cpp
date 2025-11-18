// https://www.acmicpc.net/problem/1197
// 최소 스패닝 트리
// 풀이 1 - 프림(Prim) 알고리즘(pq 사용x)
// 맞았습니다!!, 5164KB, 336ms

// 최소 스패닝(신장) 트리(MST, Minimum Spanning Tree) : 주어진 그래프의 모든 정점들을 연결하는 부분 그래프 중에서 그 가중치의 합이 최소인 트리

#include <iostream>
#include <vector>
#define INF 100000000
using namespace std;

typedef struct {
    int end, weight;
} Edge;

int V, E, result, start = 1;
vector<Edge> adj[10001];
int dist[10001];
bool selected[10001];

void prim() {
    fill(dist, dist + V + 1, INF);
    dist[start] = 0;
    selected[start] = true;
    for(Edge e : adj[start]) {
        dist[e.end] = e.weight;
    }
    for(int i = 0; i < V - 1; i++) { // V - 1 번
        int min_cost = INF;
        int min_idx = -1;
        for(int j = 1; j <= V; j++) { // 모든 정점 중
            if(selected[j]) { // 아직 MST 에 추가되지 않은 정점에 대해
                continue;
            }
            if(min_cost > dist[j]) { // 가장 짧은 거리의 간선을 선택하여
                min_cost = dist[j];
                min_idx = j;
            }
        }
        selected[min_idx] = true; // MST 에 추가
        result += min_cost;
        // 방금 추가한 정점에 의해 dist 값이 변할 수 있으므로
        for(Edge e : adj[min_idx]) { // 추가한 정점의 이웃 정점들에 대해
            if(selected[e.end]) {
                continue;
            }
            if(dist[e.end] > e.weight) { // 기존 dist 보다 작은 간선이 존재하면
                dist[e.end] = e.weight; // dist 갱신
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> V >> E;
    for(int i = 0; i < E; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }

    prim();
    cout << result;
    return 0;
}