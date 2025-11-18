// https://www.acmicpc.net/problem/14938
// 서강그라운드
// 플로이드 와샬(Floyd Warshall) 알고리즘

#include <iostream>
#define INF 1000000000
#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int n, m, r, result;
int item[101];
int adj[101][101];
int dist[101][101];

void floyd_warshall() {
    for(int inter_node = 1; inter_node <= n; inter_node++) {
        for(int from = 1; from <= n; from++) {
            for(int to = 1; to <= n; to++) {
                dist[from][to] = MIN(dist[from][to], dist[from][inter_node] + dist[inter_node][to]);
            }
        }
    }
}

void algorithm() {
    floyd_warshall();
    for(int start_area = 1; start_area <= n; start_area++) {
        int sum_item = 0;
        for(int area = 1; area <= n; area++) {
            if(dist[start_area][area] <= m) {
                sum_item += item[area];
            }
        }
        result = MAX(result, sum_item);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);


    cin >> n >> m >> r;
    for(int i = 1; i <= n; i++) {
        cin >> item[i];
    }
    for(int i = 0; i < r; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from][to] = weight;
        adj[to][from] = weight;
    }
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            if(i != j && adj[i][j] == 0) {
                dist[i][j] = INF;
            } else {
                dist[i][j] = adj[i][j];
            }
        }
    }

    algorithm();

    cout << result;
    return 0;
}