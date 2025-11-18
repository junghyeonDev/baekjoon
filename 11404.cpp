// https://www.acmicpc.net/problem/11404
// 플로이드
// 플로이드 와샬(Floyd Warshall) 알고리즘

#include <iostream>
#define INF 1000000000
#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N, M;
int adj[101][101];
int dist[101][101];

void floyd_warshall() {
    for(int inter_node = 1; inter_node <= N; inter_node++) {
        for(int from = 1; from <= N; from++) {
            for(int to = 1; to <= N; to++) {
                dist[from][to] = MIN(dist[from][to], dist[from][inter_node] + dist[inter_node][to]);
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
        adj[from][to] = MIN(adj[from][to] == 0 ? INF : adj[from][to], weight);
    }
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            if(i != j && adj[i][j] == 0) {
                dist[i][j] = INF;
            } else {
                dist[i][j] = adj[i][j];
            }
        }
    }
    floyd_warshall();
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            cout << (dist[i][j] == INF ? 0 : dist[i][j]) << ' ';
        }
        cout << '\n';
    }
    return 0;
}