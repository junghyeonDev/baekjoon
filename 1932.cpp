// https://www.acmicpc.net/problem/1932
// 정수 삼각형
// dp, 다이나믹 프로그래밍(dynamic programming)

#include <iostream>
using namespace std;
int N, result;
int arr[500][500];
int dp[500][500];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < i + 1; j++) {
            cin >> arr[i][j];
        }
    }

    dp[0][0] = arr[0][0];
    for(int i = 1; i < N; i++) {
        for(int j = 0; j < i + 1; j++) {
            if(j == 0) {
                dp[i][j] = arr[i][j] + dp[i - 1][j];
            } else if(j == i) {
                dp[i][j] = arr[i][j] + dp[i - 1][j - 1];
            } else {
                dp[i][j] = arr[i][j];
                dp[i][j] += dp[i - 1][j] > dp[i - 1][j - 1] ? dp[i - 1][j] : dp[i - 1][j - 1];
            }
        }
    }
    for(int j = 0; j < N; j++) {
        if(result < dp[N - 1][j]) {
            result = dp[N - 1][j];
        }
    }
    cout << result;
    return 0;
}