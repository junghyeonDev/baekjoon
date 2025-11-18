// https://www.acmicpc.net/problem/1865
// 웜홀
// 벨만-포드(Bellman-Ford-Moore) 알고리즘, O(VE) (V : 노드, E : 간선)
// 가중치 그래프, 음수의 weight, 시작지점으로 다시 돌아올 때 cost < 0 인 지 출력
// 두 정점을 연결하는 간선이 한 개보다 많을 수 있음

// 아래 풀이는 정석 벨만-포드 알고리즘이 아니다
// 모든 정점이 연결된 그래프임이 보장되어 있지 않으므로
// 시작 노드를 1로 한정한 후 dist[v] != INF인 모든 v에 대해 검사하면
// INF에 의해 연결되지 않은 정점에는 도달할 수 없다
// 따라서 해당 문제에서만 INF 체크를 하지 않거나 dist의 초기값을 INF가 아닌 0으로 하는 방법이 있다
// 참고 : https://www.acmicpc.net/board/view/72995

#include <iostream>
#include <vector>
#define INF 1000000000
using namespace std;

typedef struct edge {
    int start, end, weight;
} Edge;

int TC, N, M, W;

bool bellman_ford(int start_node, vector<Edge>& edges) {
    int* dist = new int[N + 1](); // 
    // for(int i = 1; i <= N; i++) { // 위 설명 참고
    //     dist[i] = INF;
    // }

    dist[start_node] = 0;
    bool negative_cycle_exist = false;
    for(int i = 1; i <= N; i++) { // i = N - 1 까지만 수행 시, start 에서 다른 노드까지의 최단 거리 알고리즘
        for(Edge edge : edges) {
            if(dist[edge.start] == INF) {
                continue;
            }
            if(dist[edge.end] > dist[edge.start] + edge.weight) {
                dist[edge.end] = dist[edge.start] + edge.weight;
                if(i == N) { // 한 번 더 실행 시 초기화되는 부분이 있다면 더이상 최단거리는 의미x, 음수 사이클 존재
                    negative_cycle_exist = true;
                }
            }
        }
    }
    delete[] dist;
    return negative_cycle_exist;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> TC;
    for(int tc = 0; tc < TC; tc++) {
        bool negative_cycle_exist = false;
        cin >> N >> M >> W;
        vector<Edge> adj;
        for(int i = 0; i < M; i++) { // 간선
            int S, E, T;
            cin >> S >> E >> T;
            if(S == E) {
                continue;
            }
            adj.push_back({S, E, T});
            adj.push_back({E, S, T});
        }
        for(int i = 0; i < W; i++) { // 웜홀
            int S, E, T;
            cin >> S >> E >> T;
            if(S == E) { // 특이 케이스
                negative_cycle_exist = true;
                break;
            }
            adj.push_back({S, E, (-1) * T});
        }
        if(!negative_cycle_exist) {
            negative_cycle_exist = bellman_ford(1, adj);
        }
        if(negative_cycle_exist) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }
    return 0;
}