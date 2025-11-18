// https://www.acmicpc.net/problem/1197
// 최소 스패닝 트리
// 풀이 2 - 프림(Prim) 알고리즘(pq 사용)
// 맞았습니다!!, 6664KB, 52ms

// 풀이 1 에서의 dist 배열 대신 pq, 최소힙 사용
// 최소 스패닝(신장) 트리(MST, Minimum Spanning Tree) : 주어진 그래프의 모든 정점들을 연결하는 부분 그래프 중에서 그 가중치의 합이 최소인 트리

#include <iostream>
#include <vector>
#include <queue>
#define INF 100000000
using namespace std;

typedef struct edge{
    int end, weight;
    bool operator<(const struct edge& e) const {
        return weight > e.weight;
    }
} Edge;

int V, E, result, start = 1;
vector<Edge> adj[10001];
bool visited[10001];
priority_queue<Edge,vector<Edge>> pq; // operator< 에 의해 최소힙으로 작동

void prim() {
    visited[start] = true;
    for(Edge e : adj[start]) { // 시작 정점의 간선모두
        pq.push(e); // pq 에 추가
    }
    while(!pq.empty()) { // pq 가 빌 때까지(모든 정점이 MST 에 추가)
        Edge e = pq.top();
        int cur = e.end;
        int distance = e.weight;
        pq.pop();
        if(visited[cur]) { // 이미 방문한(MST 에 추가한) 정점이면 pass
            continue;
        }
        visited[cur] = true; // MST 에 추가
        result += distance;
        for(Edge e : adj[cur]) { // 방금 추가한 정점의 이웃 정점으로의 간선 중
            if(!visited[e.end]) { // 아직 추가되지 않은 정점만
                pq.push(e); // pq 에 추가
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