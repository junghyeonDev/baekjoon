// https://www.acmicpc.net/problem/9251
// LCS
// dp, LCS(Longest Common Subsequence)

#include <iostream>
#include <string>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;

int result;
string s1, s2;
int dp[1001][1001];

void lcs() {
    for(int i = 1; i <= s1.length(); i++) {
        for(int j = 1; j <= s2.length(); j++) {
            if(s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = MAX(dp[i][j - 1], dp[i - 1][j]);
            }
        }
    }
    result = dp[s1.length()][s2.length()];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> s1 >> s2;
    lcs();
    cout << result;
    return 0;
}