// https://www.acmicpc.net/problem/2216
// 문자열과 점수
// dp, lcs
// 15483번과 유사

#include <iostream>
#include <algorithm>
#include <string>
#define INF 1e9
using namespace std;
int A, B, C, dp[3001][3001];
string X, Y;

// return max point between X[:l1], Y[:l2]
int get_dp(int l1, int l2) {
	int &ret = dp[l1][l2];
	if(ret != INF) return ret;
	if(l1 == 0) return ret = B * l2;
	if(l2 == 0) return ret = B * l1;
	if(X[l1 - 1] == Y[l2 - 1]) ret = A + get_dp(l1 - 1, l2 - 1);
	else ret = max(B + max(get_dp(l1 - 1, l2), get_dp(l1, l2 - 1)), C + get_dp(l1 - 1, l2 - 1));
	return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	fill(&dp[0][0], &dp[3001 - 1][3001], INF);
	cin >> A >> B >> C >> X >> Y;
	cout << get_dp(X.size(), Y.size());
    return 0;
}