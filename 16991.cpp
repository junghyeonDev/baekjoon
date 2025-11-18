// https://www.acmicpc.net/problem/16991
// 외판원 순회 3
// dfs, dp, 비트마스킹, 외판원 순회 문제(TSP)
// 2098 코드에서 약간 수정

#include <iostream>
#include <cmath>
#define INF 1000000000
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N; // node : 0 ~ N-1(2 <= N <= 16), 문제에서 주어진 정점 번호는 1~N이지만 bitmask를 위해 0~N-1로 설정
int map[16][2]; // map[n] = (x,y)
double dp[16][1<<16]; // dp[현재도시][bitmask], 이때 0~15 index가 각각 node1~16
double dist[16][16]; // distance dp

double get_distance(int node1, int node2) {
    if(dist[node1][node2] != 0) {
        return dist[node1][node2];
    }
    return dist[node1][node2] = dist[node2][node1] = sqrt(pow(map[node1][0] - map[node2][0], 2) + pow(map[node1][1] - map[node2][1], 2));
}

// 현재 정점 cur 이고 visited 만큼 경유했을 때 모든 정점을 방문한 뒤 0 으로 돌아가는 최솟값
double dfs(int cur, int visited) {
    if(visited == (1<<N)-1) { // 모든 정점 방문 완료
    // 2098번과 달리 이동불가능한 경우x
        return get_distance(cur, 0);
    }
    if(dp[cur][visited] != 0) { // 이미 탐색한 경우
        return dp[cur][visited];
    }
    dp[cur][visited] = INF;
    for(int i = 0; i < N; i++) {
        if(visited & (1<<i)) { // cur->i 이동불가능하거나 이미 i번 정점을 방문한 경우 pass
            continue;
        }
        // 방문 가능한 정점 중 아직 방문하지 않은 정점에 대해
        // cur 에서 i 로 이동하고 dfs(i, visited 에 i 추가)한 최솟값을 반환
        dp[cur][visited] = MIN(dp[cur][visited], get_distance(cur, i) + dfs(i, visited | 1<<i));
    }
    return dp[cur][visited];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < 2; j++) {
            cin >> map[i][j];
        }
    }
    printf("%lf", dfs(0, 1)); // TSP 완료 시 cycle 을 형성하므로 시작 정점은 무관
    return 0;
}