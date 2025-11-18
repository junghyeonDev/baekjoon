// https://www.acmicpc.net/problem/2618
// 경찰차
// dp

#include <iostream>
#include <algorithm>
#include <cmath>
#include <memory.h>
#include <vector>

using namespace std;
int N, W, event[1001][2];
int dp[1001][1001], tracking[1001][1001];

// i, j : 사건 번호, k : 경찰차 번호(1 or 2)
int dist(int i, int j, int k) {
    int ix = (i == 0 ? (k == 1 ? 1 : N) : event[i][0]);
    int iy = (i == 0 ? (k == 1 ? 1 : N) : event[i][1]);
    int jx = event[j][0];
    int jy = event[j][1];
    return abs(ix - jx) + abs(iy - jy);
}

// 1번 경찰차가 i번, 2번 경찰차가 j번 사건을 처리하고 그 자리에 있을 때 이후 모든 사건을 처리하는 최소 비용을 반환
int get_dp(int i, int j) {
    int &ret = dp[i][j];
    if(ret != -1) {
        return ret;
    }
    int k = max(i, j) + 1; // 다음 사건 번호, 1 or 2 번 경찰차가 처리
    int cost1 = get_dp(k, j) + dist(i, k, 1); // 1번 경찰차가 이동
    int cost2 = get_dp(i, k) + dist(j, k, 2); // 2번 경찰차가 이동
    tracking[i][j] = (cost1 < cost2 ? 1 : 2); // 이동한 경찰차 저장
    return ret = min(cost1, cost2);
}

void solve() {
    // dp
    for(int i = 0; i <= W; i++) {
        dp[W][i] = dp[i][W] = 0;
    }
    cout << get_dp(0, 0) << '\n';

    // tracking
    int ti = 0, tj = 0;
    for(int i = 1; i <= W; i++) {
        cout << tracking[ti][tj] << '\n';
        (tracking[ti][tj] == 1 ? ti : tj) = i;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> W;
    for(int i = 1; i <= W; i++) {
        cin >> event[i][0] >> event[i][1];
    }
    solve();
    return 0;
}