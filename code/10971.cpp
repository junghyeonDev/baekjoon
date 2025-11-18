// https://www.acmicpc.net/problem/10971
// 외판원 순회 2
// 백트래킹, 외판원 순회 문제(TSP)

#include <iostream>
#define INF 100000000
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N, result = INF; // node 1 ~ N(2 <= N <= 10)
int adj[11][11];
bool visited[11];

void dfs(int cur, int cost, int depth) {
    if(depth == N) {
        // 현재까지 1~N까지 순회완료, 마지막 정점에서 시작 정점(1 고정)으로 이동하는 cost 포함하여 result 와 비교
        if(adj[cur][1] != 0) {
            result = MIN(result, cost + adj[cur][1]);
        }
        return;
    }
    for(int i = 1; i <= N; i++) {
        if(!visited[i] && adj[cur][i] != 0) {
            visited[i] = true;
            dfs(i, cost + adj[cur][i], depth + 1);
            visited[i] = false;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            cin >> adj[i][j];
        }
    }
    visited[1] = true;
    dfs(1, 0, 1);
    cout << result;
    return 0;
}