// https://www.acmicpc.net/problem/1277
// 발전소 설치
// 다익스트라
// 각 발전소 사이의 거리 계산, M 이상이면 설치 불가, 이미 존재하는 경우 비용 0

#include <iostream>
#include <algorithm>
#include <cmath>
#include <queue>
#include <vector>
#define INF 1e9
using namespace std;

struct Edge {
    int to;
    double weight;
    bool operator<(const Edge &e) const {
        return weight > e.weight;
    }
};

int N, W, X[1001], Y[1001], exist[1001][1001];
double M, adj[1001][1001], dist[1001];

void dijkstra(int start) {
    fill(dist, dist + N + 1, INF);
    priority_queue<Edge> pq;
    dist[start] = 0;
    pq.push({start, dist[start]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.to;
        double cur_weight = min_edge.weight;
        if(dist[cur] < cur_weight) {
            continue;
        }
        for(int i = 1; i <= N; i++) {
            if(cur_weight + adj[cur][i] < dist[i]) {
                dist[i] = cur_weight + adj[cur][i];
                pq.push({i, dist[i]});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> W >> M;
    for(int i = 1; i <= N; i++) {
        cin >> X[i] >> Y[i];        
    }
    for(int i = 0, from, to; i < W; i++) {
        cin >> from >> to;
        exist[from][to] = exist[to][from] = 1;
    }
    for(int i = 1; i <= N; i++) {
        for(int j = i; j <= N; j++) {
            if(i == j || exist[i][j]) {
                adj[i][j] = adj[j][i] = 0;
                continue;
            }
            double cost = sqrt(pow(X[i] - X[j], 2) + pow(Y[i] - Y[j], 2));
            adj[i][j] = adj[j][i] = (cost <= M ? cost : INF);
        }
    }
    dijkstra(1);
    cout << (int)(dist[N] * 1000);
    return 0;
}