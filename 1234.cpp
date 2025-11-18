// https://www.acmicpc.net/problem/1234
// 크리스마스 트리
// dp

#include <iostream>
#include <memory.h>
using namespace std;
int N, R, G, B, factorial[11];
long long dp[11][101][101][101];

// 인형이 (r,g,b) 개 있을때 n 층까지 채우는 경우의 수
long long get_dp(int n, int r, int g, int b) {
    long long &ret = dp[n][r][g][b];
    if(ret != -1) return ret;
    if(n == 0) return ret = 1;
    ret = 0;
    if(n % 1 == 0) { // true
        int num = n;
        if(r >= num) ret += get_dp(n - 1, r - num, g, b);
        if(g >= num) ret += get_dp(n - 1, r, g - num, b);
        if(b >= num) ret += get_dp(n - 1, r, g, b - num);
    }
    if(n % 2 == 0) {
        int num = n / 2, coef = factorial[n] / factorial[num] / factorial[num];
        if(r >= num && g >= num) ret += coef * get_dp(n - 1, r - num, g - num, b);
        if(g >= num && b >= num) ret += coef * get_dp(n - 1, r, g - num, b - num);
        if(b >= num && r >= num) ret += coef * get_dp(n - 1, r - num, g, b - num);
    }
    if(n % 3 == 0) {
        int num = n / 3, coef = factorial[n] / factorial[num] / factorial[num] / factorial[num];
        if(r >= num && g >= num && b >= num) ret += coef * get_dp(n - 1, r - num, g - num, b - num);
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    factorial[0] = 1;
    for(int i = 1; i <= 10; i++)
        factorial[i] = i * factorial[i - 1];
    memset(dp, -1, sizeof(dp));
    cin >> N >> R >> G >> B;
    cout << get_dp(N, R, G, B);
    return 0;
}