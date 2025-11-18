// https://www.acmicpc.net/problem/1793
// 타일링
// 다이나믹 프로그래밍(dynamic programming)

#include <iostream>
using namespace std;
int N, idx_filled;
int dp[251];

void fill_dp(int n) {
    for(int i = idx_filled + 1; i <= n; i++) {
        dp[i] = dp[i - 1] + 2 * dp[i - 2];
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    dp[0] = 0;
    dp[1] = 1;
    dp[2] = 3;
    idx_filled = 2;
    while(cin >> N) {
        if(dp[N] != 0 || N == 0) {
            cout << dp[N];
        }
        fill_dp(N);
        cout << dp[N];
    }
    return 0;
}