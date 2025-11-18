// https://www.acmicpc.net/problem/17070
// 파이프 옮기기 1
// dp

#include <iostream>
using namespace std;
int N, result;
int map[17][17];
int dp[17][17][3]; // [][][0] : 이전 칸에서 가로로 이동한 경우, [][][1] : 대각선, [][][2] : 아래

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            cin >> map[i][j];
        }
    }

    dp[1][2][0] = 1;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            if(i == 1 && j <= 2) {
                continue;
            }
            if(!map[i][j]) {
                dp[i][j][0] = dp[i][j - 1][0] + dp[i][j - 1][1];
                dp[i][j][2] = dp[i - 1][j][1] + dp[i - 1][j][2];
                if(!map[i - 1][j] && !map[i][j - 1]) {
                    dp[i][j][1] = dp[i - 1][j - 1][0] + dp[i - 1][j - 1][1] + dp[i - 1][j - 1][2];
                }
            }
        }
    }

    for(int i = 0; i < 3; i++) {
        result += dp[N][N][i];
    }
    cout << result;
    return 0;
}