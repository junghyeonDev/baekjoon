// https://www.acmicpc.net/problem/13141
// Ignition
// 플로이드 와샬(Floyd Warshall)

#include <iostream>
#include <algorithm>
#include <memory.h>
#define INF 1e9
using namespace std;
int N, M, adj[201][201], dist[201][201];
double result = INF;

void floyd_warshall() {
    for(int k = 1; k <= 200; k++) {
        for(int i = 1; i <= 200; i++) {
            for(int j = 1; j <= 200; j++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}

double solve() {
    floyd_warshall();
    double result = INF;
    for(int s = 1; s <= N; s++) {
        double cur = 0;
        for(int i = 1; i <= N; i++) {
            for(int j = 1; j <= N; j++) {
                int bridge = adj[i][j];
                if(bridge == 0) {
                    continue;
                }
                int remain = bridge - (dist[s][i] - dist[s][j]);
                if(remain <= 0) {
                    continue;
                }
                cur = max(cur, (double)remain / 2 + dist[s][i]);
            }
        }
        result = min(result, cur);
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    fill(&dist[0][0], &dist[201 - 1][201], INF);
    cin >> N >> M;
    for(int i = 0, from, to, weight; i < M; i++) {
        cin >> from >> to >> weight;
        adj[from][to] = adj[to][from] = max(adj[from][to], weight);
        dist[from][to] = dist[to][from] = min(dist[from][to], weight);
    }
    for(int i = 1; i <= N; i++) {
        dist[i][i] = 0;
    }
    cout.precision(1);
    cout << fixed << solve();
    return 0;
}