// https://www.acmicpc.net/problem/1103
// 게임
// dp, dfs

#include <iostream>
#include <memory.h>
using namespace std;
bool inf;
char map[50][50];
int N, M, visited[50][50], dp[50][50];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int dfs(int x, int y) {
    // 범위를 벗어나거나 구멍에 빠지는 것은 무한히 계속될 수 없으므로 visited 및 ret 보다 먼저 확인
    if(x < 0 || x >= N || y < 0 || y >= M || map[x][y] == 'H') {
        return 0;
    }
    // visited 이면 이미 dp != -1 이므로 dp 보다 먼저 확인
    if(visited[x][y]) {
        cout << -1;
        exit(0);
    }
    // 마지막으로 ret 확인
    int &ret = dp[x][y];
    if(ret != -1) {
        return ret;
    }
    // 현 위치에서 네 방향 확인
    ret = 0;
    visited[x][y] = 1;
    int m = map[x][y] - '0';
    for(int i = 0; i < 4; i++) {
        int nx = x + m * dx[i];
        int ny = y + m * dy[i];
        ret = max(ret, 1 + dfs(nx, ny));
    }
    visited[x][y] = 0; // 게임 진행 과정에 있어 한 방향으로 이동하면 되돌아올수 없으므로 visited 초기화
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
        }
    }
    cout << dfs(0, 0);
    return 0;
}