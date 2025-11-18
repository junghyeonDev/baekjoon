// https://www.acmicpc.net/problem/1495
// 기타리스트
// dp, dfs, bfs
// N,M 범위가 작아서 dp or dfs or bfs 뭐로든 풀이 가능

#include <iostream>
#include <algorithm>
using namespace std;
int N, S, M, V[51], dp[51][1001];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N >> S >> M;
	for(int i = 1; i <= N; i++)
		cin >> V[i];
	dp[0][S] = 1;
	for(int i = 1; i <= N; i++) for(int j = 0; j <= M; j++)
		if(dp[i - 1][j]) {
			if(j + V[i] <= M) dp[i][j + V[i]] = 1;
			if(j - V[i] >= 0) dp[i][j - V[i]] = 1;
		}
	for(int i = M; i >= 0; i--)
		if(dp[N][i]) {
			cout << i;
			return 0;
		}
	cout << -1;
	return 0;
} 