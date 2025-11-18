// https://www.acmicpc.net/problem1958
// LCS 3
// dp, 문자열

#include <iostream>
#include <string>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
string s1, s2, s3;
int dp[101][101][101];

void lcs() {
    for(int i = 1; i <= s1.length(); i++) {
        for(int j = 1; j <= s2.length(); j++) {
            for(int k = 1; k <= s3.length(); k++) {
                if(s1[i - 1] == s2[j - 1] && s2[j - 1] == s3[k - 1]) {
                    dp[i][j][k] = dp[i - 1][j - 1][k - 1] + 1;
                } else {
                    dp[i][j][k] = MAX(dp[i - 1][j][k], MAX(dp[i][j - 1][k], dp[i][j][k - 1]));
                }
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> s1 >> s2 >> s3;
    lcs();
    cout << dp[s1.length()][s2.length()][s3.length()];
    return 0;
}