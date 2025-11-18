// https://www.acmicpc.net/problem/1520
// 내리막 길
// dfs, dp

#include <iostream>
#include <memory.h>
using namespace std;
int N, M, map[500][500], dp[500][500];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

// (x,y) -> (N-1,M-1) 경로의 수 반환
int solve(int x, int y) {
    int &ret = dp[x][y];
    if(ret != -1) {
        return ret;
    }
    ret = 0;
    for(int d = 0; d < 4; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];
        if(nx < 0 || nx >= N || ny < 0 || ny >= M) {
            continue;
        }
        if(map[nx][ny] < map[x][y]) {
            ret += solve(nx, ny);
        }
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> M;
    dp[N - 1][M - 1] = 1;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
        }
    }
    cout << solve(0, 0);
    return 0;
}