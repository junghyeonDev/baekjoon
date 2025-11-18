// https://www.acmicpc.net/problem/1679
// 숫자놀이
// dp, dfs, bfs

#include <iostream>
#include <algorithm>
using namespace std;
int N, num[1000], K, dp[50001];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    fill(dp, dp + 50000, 10000);
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> num[i];
        dp[num[i]] = 1;
    }
    cin >> K;
    for(int n = 1; n <= 50000; n++) if(dp[n])
        for(int i = 0; i < N; i++) if(n + num[i] <= 50000)
            dp[n + num[i]] = min(dp[n + num[i]], dp[n] + 1);
    for(int n = 1; n <= 50000; n++) if(dp[n] > K) {
        cout << (n % 2 ? "jjaksoon" : "holsoon") << " win at " << n;
        break;
    }
    return 0;
}