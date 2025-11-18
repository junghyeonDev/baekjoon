// https://www.acmicpc.net/problem/16565
// N포커
// dp, 조합론, 포함 배제의 원리

#include <iostream>
#include <memory.h>
#define MOD 10'007
using namespace std;
int dp[53][53];

int comb(int n, int k) {
    int &ret = dp[n][k];
    if(ret != -1) return ret;
    if(k == 0) return ret = 1;
    if(n == 0) return ret = 0;
    return ret = (comb(n - 1, k) + comb(n - 1, k - 1)) % MOD;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    int N, result = 0;
    cin >> N;
    // 포함 배제의 원리
    for(int i = 1; i <= 13 && N - 4 * i >= 0; i++)
        result = (result + (i % 2 ? 1 : -1) * comb(52 - 4 * i, N - 4 * i) * comb(13, i) % MOD + MOD) % MOD;
    cout << result;
    return 0;
}