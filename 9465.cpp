// https://www.acmicpc.net/problem/9465
// 스티커
// 다이나믹 프로그래밍(dynamic programming)

#include <iostream>
#define MAX(n1,n2) (((n1) > (n2)) ? (n1) : (n2))
using namespace std;
int T, N, result;
int arr[2][100000];
int dp[3][100000]; // row 0 : choose up, row 1 choose down, row 2 : choose nothing

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int test_case = 0; test_case < T; test_case++) {
        result = 0;
        cin >> N;
        for(int i = 0; i < 2; i++) {
            for(int j = 0; j < N; j++) {
                cin >> arr[i][j];
            }
        }

        dp[0][0] = arr[0][0];
        dp[1][0] = arr[1][0];
        dp[2][0] = 0;
        for(int i = 1; i < N; i++) {
            dp[0][i] = arr[0][i] + MAX(dp[1][i - 1], dp[2][i - 1]);
            dp[1][i] = arr[1][i] + MAX(dp[0][i - 1], dp[2][i - 1]);
            dp[2][i] = MAX(dp[0][i - 1], dp[1][i - 1]);
        }

        for(int i = 0; i < 3; i++) {
            if(dp[i][N - 1] > result) {
                result = dp[i][N - 1];
            }
        }
        cout << result << '\n';
    }
    return 0;
}