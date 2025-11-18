// https://www.acmicpc.net/problem/14286
// 간선 끊어가기 2
// 최대 유량 최소 컷 정리
// 가중치 무방향 그래프, node : N, vertex : M 일 때 S -> T Minimum Cut 출력
// 최대 유량 최소 컷 정리에 의해 maximum flow 를 출력하면 된다.

#include <iostream>
#include <queue>
#include <algorithm>
#include <memory.h>
#define MAX 501
#define INF 1e9
using namespace std;
int N, M, S, T;
int capacity[MAX][MAX];
int flow[MAX][MAX];
int parent[MAX];

int maximum_flow(int source, int sink) {
    memset(flow, 0, sizeof(flow));
    int total_flow = 0;
    while(true) {
        memset(parent, -1, sizeof(parent));
        queue<int> q;
        q.push(source);
        while(!q.empty() && parent[sink] == -1) {
            int cur = q.front();
            q.pop();
            for(int next = 1; next <= N; next++) {
                if(capacity[cur][next] == 0) {
                    continue;
                }
                if(capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1) {
                    q.push(next);
                    parent[next] = cur;
                }
            }
        }
        if(parent[sink] == -1) {
            break;
        }
        int additional_flow = INF;
        for(int p = sink; p != source; p = parent[p]) {
            additional_flow = min(additional_flow, capacity[parent[p]][p] - flow[parent[p]][p]);
        }
        for(int p = sink; p != source; p = parent[p]) {
            flow[parent[p]][p] += additional_flow;
            flow[p][parent[p]] -= additional_flow;
        }
        total_flow += additional_flow;
    }
    return total_flow;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        capacity[from][to] = weight;
        capacity[to][from] = weight;
    }
    cin >> S >> T;
    cout << maximum_flow(S, T);
    return 0;
}