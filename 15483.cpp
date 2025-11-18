// https://www.acmicpc.net/problem/15483
// 최소 편집
// dp, lcs
// 2218번과 유사

#include <iostream>
#include <algorithm>
#include <string>
using namespace std;
string A, B;
int dp[1001][1001];

// return min change A[:l1] -> B[:l2]
int get_dp(int l1, int l2) {
    int &ret = dp[l1][l2];
    if(ret) return ret;
    if(l1 == 0) return l2;
    if(l2 == 0) return l1;
    if(A[l1 - 1] == B[l2 - 1]) ret = get_dp(l1 - 1, l2 - 1);
    else ret = min(get_dp(l1 - 1, l2 - 1), min(get_dp(l1 - 1, l2), get_dp(l1, l2 - 1))) + 1;
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> A >> B;
    cout << get_dp(A.size(), B.size());
    return 0;
}