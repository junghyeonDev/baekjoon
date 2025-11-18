// https://www.acmicpc.net/problem/1238
// 파티
// 다익스트라(Dijkstra) 알고리즘
// 그래프, 가중치, 단방향(오가는 길이 다름), 단일 복표 정점에 대해 각 정점에서의 왕복 시간의 최대값, 모든 정점에서 목표 정점에 왕복이 가능
// 목표 정점의 진입/진출 방향에 대해 따로 다익스트라

#include <iostream>
#define INF 1000000000 // 2147483647 사용 시 overflow 발생
#define TRUE 1
#define FALSE 0
using namespace std;
int N, M, X, result;
int adj[1001][1001]; // 값이 0 인 경우 disconnected
int dist[1001][2]; // distance, [0] : X -> N(파티 이후 집으로 돌아가는 최단거리), [1] : N -> X(파티에 가는 최단거리)
int visited[1001][2]; // visited

int get_min_node(int type) {
    int min = INF;
    int min_node = 0;
    for(int i = 1; i <= N; i++) {
        if(dist[i][type] < min && !visited[i][type]) {
            min = dist[i][type];
            min_node = i;
        }
    }
    return min_node;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    // input
    cin >> N >> M >> X;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            adj[i][j] = INF;
        }
    }
    for(int i = 0; i < M; i++) {
        int start, end, weight;
        cin >> start >> end >> weight;
        adj[start][end] = weight;
    }
    
    // 다익스트라(Dijkstra)
    for(int i = 1; i <= N; i++) {
        dist[i][0] = adj[X][i];
        dist[i][1] = adj[i][X];
    }
    dist[X][0] = 0;
    dist[X][1] = 0;
    visited[X][0] = TRUE;
    visited[X][1] = TRUE;
    for(int repeat = 0; repeat < N - 1; repeat++) {
        int min_node0 = get_min_node(0);
        int min_node1 = get_min_node(1);
        visited[min_node0][0] = TRUE;
        visited[min_node1][1] = TRUE;
        for(int i = 1; i <= N; i++) {
            if(!visited[i][0] && dist[min_node0][0] + adj[min_node0][i] < dist[i][0]) {
                dist[i][0] = dist[min_node0][0] + adj[min_node0][i];
            }
            if(!visited[i][1] && dist[min_node1][1] + adj[i][min_node1] < dist[i][1]) {
                dist[i][1] = dist[min_node1][1] + adj[i][min_node1];
            }
        }
    }

    // conclusion
    for(int i = 1; i <= N; i++) {
        if(dist[i][0] + dist[i][1] > result) {
            result = dist[i][0] + dist[i][1];
        }
    }
    cout << result;
    return 0;
}