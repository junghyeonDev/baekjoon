// https://www.acmicpc.net/problem/1937
// 욕심쟁이 판다
// dfs, dp

#include <iostream>
#include <algorithm>
#include <memory.h>
using namespace std;
int N, map[500][500], dp[500][500], res = 0;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int get_dp(int x, int y) {
    int &ret = dp[x][y];
    if(ret != -1) {
        return ret;
    }
    ret = 1;
    int next = 0;
    for(int d = 0; d < 4; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];
        if(nx < 0 || nx >= N || ny < 0 || ny >= N) {
            continue;
        }
        if(map[nx][ny] > map[x][y]) {
            next = max(next, get_dp(nx, ny));
        }
    }
    return ret = ret + next;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> map[i][j];
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            res = max(res, get_dp(i, j));
        }
    }
    cout << res;
    return 0;
}