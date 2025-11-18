// https://www.acmicpc.net/problem/9368
// 매수
// 비트마스킹 dp

#include <iostream>
#include <algorithm>
using namespace std;
int T, N, C, M, cost[16], percent[16];
double dp[16 + 1][1 << 16];

// budget : 남은 예산
// need : 포섭해야할 인원 수
// bitmask : 포섭 시도 현황
double get_dp(int budget, int need, int bitmask) {
     double &ret = dp[need][bitmask];
    if(ret != -1) {
        return ret;
    }
    if(need == 0) {
        return ret = 1.0;
    }
    ret = 0;
    for(int i = 0; i < N; i++) {
        if(!(bitmask & (1 << i)) && cost[i] <= budget) { // target
            ret = max(ret, (percent[i] / 100.0) * get_dp(budget - cost[i], need - 1, bitmask | (1 << i)) // success
                         + (1 - percent[i] / 100.0) * get_dp(budget - cost[i], need, bitmask | (1 << i))); // failure
        }
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        fill(&dp[0][0], &dp[16][1 << 16], -1);
        cin >> N >> C >> M; // 조직원 수, 필요 조직원 수, 예산
        for(int i = 0; i < N; i++) {
            cin >> cost[i] >> percent[i];
        }
        cout.precision(10);
        cout << fixed << get_dp(M, C, 0) << '\n';
    }
    return 0;
}