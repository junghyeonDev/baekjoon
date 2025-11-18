// https://www.acmicpc.net/problem/1915
// 가장 큰 정사각형
// dp

#include <iostream>
#include <algorithm>
#include <memory.h>
using namespace std;
int N, M, map[1000][1000], dp[1000][1000], result;

int get_dp(int x, int y) {
    if(x < 0 || x >= N || y < 0 || y >= M) {
        return 0;
    }
    int &ret = dp[x][y];
    if(ret != -1) {
        return ret;
    }
    if(map[x][y] == 0) {
        return ret = 0;
    }
    int len = min(get_dp(x - 1, y), get_dp(x, y - 1));
    if(len == 0) {
        return ret = 1;
    }
    return ret = (get_dp(x - len, y - len) > 0 ? len + 1 : len);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            char c;
            cin >> c;
            map[i][j] = (c - '0');
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == 1) {
                result = max(result, get_dp(i, j) * get_dp(i, j));
            }
        }
    }
    cout << result;
    return 0;
}