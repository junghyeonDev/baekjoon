// https://www.acmicpc.net/problem/2098
// 외판원 순회
// dfs, dp, 비트마스킹, 외판원 순회 문제(TSP)

// Traveling Salesman problem(TSP) : 그래프에서 방문했던 정점을 재방문하지않고 모든 노드를 가장 적은 비용으로 순회하는 방법
// 항상 순회할 수 있는 경우만 입력으로 주어짐(한붓그리기와 비슷, 한붓그리기는 경로 재이용이 불가능, 정점 재방문은 가능)

#include <iostream>
#define INF 1000000000
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N; // node : 0 ~ N-1(2 <= N <= 16), 문제에서 주어진 정점 번호는 1~N이지만 bitmask를 위해 0~N-1로 설정
int adj[16][16];
int dp[16][1<<16]; // dp[현재도시][bitmask], 이때 0~15 index가 각각 node1~16

// 현재 정점 cur 이고 visited 만큼 경유했을 때 모든 정점을 방문한 뒤 0 으로 돌아가는 최솟값
int dfs(int cur, int visited) {
    if(visited == (1<<N)-1) { // 모든 정점 방문 완료
        return (adj[cur][0] == 0 ? INF : adj[cur][0]); // cur->0 으로 이동불가한 경우 INF
    }
    if(dp[cur][visited] != 0) { // 이미 탐색한 경우
        return dp[cur][visited];
    }
    dp[cur][visited] = INF;
    for(int i = 0; i < N; i++) {
        if(adj[cur][i] == 0 || (visited & (1<<i))) { // cur->i 이동불가능하거나 이미 i번 정점을 방문한 경우 pass
            continue;
        }
        // 방문 가능한 정점 중 아직 방문하지 않은 정점에 대해
        // cur 에서 i 로 이동하고 dfs(i, visited 에 i 추가)한 최솟값을 반환
        dp[cur][visited] = MIN(dp[cur][visited], adj[cur][i] + dfs(i, visited | 1<<i));
    }
    return dp[cur][visited];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> adj[i][j];
        }
    }
    cout << dfs(0, 1); // TSP 완료 시 cycle 을 형성하므로 시작 정점은 무관
    return 0;
}