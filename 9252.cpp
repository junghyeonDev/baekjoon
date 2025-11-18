// https://www.acmicpc.net/problem/9252
// LCS 2
// dp, LCS(Longest Common Subsequence)

#include <iostream>
#include <string>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;

int result;
string s1, s2;
int dp[1001][1001]; // dp[i][j] : lcs of s1:0~i-1, s2:0~j-1
int tracking[1001][1001][2]; // dp 의 흐름에 따른 (i,j)를 저장
char arr_lcs[1001];

void lcs() {
    for(int i = 1; i <= s1.length(); i++) {
        for(int j = 1; j <= s2.length(); j++) {
            if(s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                tracking[i][j][0] = i - 1;
                tracking[i][j][1] = j - 1;
            } else {
                dp[i][j] = MAX(dp[i][j - 1], dp[i - 1][j]);
                if(dp[i][j - 1] < dp[i - 1][j]) {
                    tracking[i][j][0] = i - 1;
                    tracking[i][j][1] = j;
                } else {
                    tracking[i][j][0] = i;
                    tracking[i][j][1] = j - 1;
                }
            }
        }
    }
    result = dp[s1.length()][s2.length()];
}

void make_lcs() {
    int cur_x = s1.length();
    int cur_y = s2.length();
    while(cur_x != 0 && cur_y != 0) {
        int next_x = tracking[cur_x][cur_y][0];
        int next_y = tracking[cur_x][cur_y][1];
        if(next_x == cur_x - 1 && next_y == cur_y - 1) {
            arr_lcs[dp[cur_x][cur_y] - 1] = s1[cur_x - 1];
        }
        cur_x = next_x;
        cur_y = next_y;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> s1 >> s2;
    lcs();
    cout << result << '\n';
    make_lcs();
    for(int i = 0; i < result; i++) {
        cout << arr_lcs[i];
    }
    return 0;
}