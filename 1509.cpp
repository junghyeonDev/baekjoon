// https://www.acmicpc.net/problem/1509
// 팰린드롬 분할
// dp

#include <iostream>
#define INF 1000000
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N;
char arr[2501];
bool dp[2501][2501]; // dp[i][j] : i ~ j 까지의 부분 문자열이 팰린드롬인지
int dp_result[2501]; // dp_result[i] : i ~ N 까지의 부분 문자열의 최소 팰린드롬 분할

void fill_dp() {
    for(int i = 1; i <= N - 1; i++) {
        dp[i][i] = true;
        dp[i][i + 1] = (arr[i] == arr[i + 1]);
    }
    dp[N][N] = true;
    for(int i = N - 2; i >= 1; i--) {
        for(int j = i + 2; j <= N; j++) {
            dp[i][j] = dp[i + 1][j - 1] && arr[i] == arr[j];
        }
    }
}

int get_result(int start) {
    int& rs = dp_result[start];
    if(start > N || rs > 0) {
        return rs;
    }
    rs = INF;
    for(int i = start; i <= N; i++) {
        if(dp[start][i]) {
            rs = MIN(rs, 1 + get_result(i + 1));
        }
    }
    return rs;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    string s;
    cin >> s;
    N = s.length();
    for(int i = 0; i < N; i++) {
        arr[i + 1] = s[i];
    }
    fill_dp();
    cout << get_result(1);
    return 0;
}