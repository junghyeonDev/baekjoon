// https://www.acmicpc.net/problem/10844
// 쉬운 계단 수
// dp

// 계단 수 : 인접한 모든 자리의 차이가 1, 0으로 시작x

#include <iostream>
#define MOD 1000000000
using namespace std;
int dp[101][10]; // [n][k] : 길이가 n(1~100) 이고 k 로 시작하는 계단 수
int N, result;

void fill_dp() {
    for(int k = 0; k <= 9; k++) {
        dp[1][k] = 1;
    }
    for(int n = 2; n <= N; n++) {
        dp[n][0] = dp[n - 1][1];
        for(int k = 1; k <= 8; k++) {
            dp[n][k] = (dp[n - 1][k - 1] + dp[n - 1][k + 1]) % MOD;
        }
        dp[n][9] = dp[n - 1][8];
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    fill_dp();
    for(int k = 1; k <= 9; k++) {
        result = (result + dp[N][k]) % MOD;
    }
    cout << result;
    return 0;
}