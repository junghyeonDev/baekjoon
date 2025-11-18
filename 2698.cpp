// https://www.acmicpc.net/problem/2698
// 인접한 비트의 개수
// dp

#include <iostream>
using namespace std;
int T, N, K, dp[101][101][2];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    dp[1][0][0] = dp[1][0][1] = 1;
    for(int n = 2; n < 101; n++) for(int k = 0; k < n; k++) {
        dp[n][k][0] = dp[n-1][k][0] + dp[n-1][k][1];
        dp[n][k][1] = dp[n-1][k][0] + dp[n-1][k-1][1];
    }
    cin >> T;
    while(T--) {
        cin >> N >> K;
        cout << (dp[N][K][0] + dp[N][K][1]) << '\n';
    }    
    return 0;
}