// https://www.acmicpc.net/problem/14517
// 팰린드롬 개수 구하기 (Large)
// dp, 포함 배제의 원리

#include <iostream>
#include <memory.h>
#include <string>
#define MOD 10007
using namespace std;
int dp[1000][1000];
string s;

int get_dp(int l, int r) {
    int &ret = dp[l][r];
    if(ret != -1) {
        return ret;
    }
    if(l >= r) {
        return ret = (l == r);
    }
    ret = (get_dp(l + 1, r) + get_dp(l, r - 1) - get_dp(l + 1, r - 1) + MOD) % MOD;
    if(s[l] == s[r]) {
        ret = (ret + 1 + get_dp(l + 1, r - 1)) % MOD;
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> s;
    cout << get_dp(0, (int)s.size() - 1);
    return 0;
}