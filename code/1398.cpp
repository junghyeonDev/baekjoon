// https://www.acmicpc.net/problem/1398
// 동전 문제
// dp, 그리디

#include <iostream>
#define INF 101
using namespace std;
int T, dp[100];
long long N;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    dp[0] = 0;
    for(int i = 0; i < 100; i++) {
        dp[i] = i; // 1
        if(i >= 10) dp[i] = min(dp[i], 1 + dp[i - 10]); // 10
        if(i >= 25) dp[i] = min(dp[i], 1 + dp[i - 25]); // 25
    }
    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> N;
        int result = 0;
        while(N) {
            result += dp[N % 100];
            N /= 100;
        }
        cout << result << '\n';
    }
    return 0;
}