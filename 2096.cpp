// https://www.acmicpc.net/problem/2096
// 내려가기
// 다이나믹 프로그래밍(dynamic programming)

#include <iostream>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N;
int dp[2][3][2]; // [][][0] : max, [][][1] : min
int arr[100000][3];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < 3; j++) {
            cin >> arr[i][j];
        }
    }

    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 2; j++) {
            dp[0][i][j] = arr[0][i];
            dp[1][i][j] = arr[0][i];
        }
    }
    for(int i = 1; i < N; i++) {
        for(int j = 0; j < 3; j++) {
            for(int k = 0; k < 2; k++) {
                dp[0][j][k] = dp[1][j][k];
            }
        }
        bool b010 = dp[0][0][0] < dp[0][1][0];
        bool b120 = dp[0][1][0] < dp[0][2][0];
        if(b010) {
            dp[1][0][0] = arr[i][0] + dp[0][1][0];
            if(b120) {
                dp[1][1][0] = arr[i][1] + dp[0][2][0];
                dp[1][2][0] = arr[i][2] + dp[0][2][0];
            } else {
                dp[1][1][0] = arr[i][1] + dp[0][1][0];
                dp[1][2][0] = arr[i][2] + dp[0][1][0];
            }
        } else {
            dp[1][0][0] = arr[i][0] + dp[0][0][0];
            if(b120) {
                dp[1][1][0] = arr[i][1] + MAX(dp[0][0][0], dp[0][2][0]);
                dp[1][2][0] = arr[i][2] + dp[0][2][0];
            } else {
                dp[1][1][0] = arr[i][1] + dp[0][0][0];
                dp[1][2][0] = arr[i][2] + dp[0][1][0];
            }
        }
        bool b011 = dp[0][0][1] < dp[0][1][1];
        bool b121 = dp[0][1][1] < dp[0][2][1];
        if(b011) {
            dp[1][0][1] = arr[i][0] + dp[0][0][1];
            if(b121) {
                dp[1][1][1] = arr[i][1] + dp[0][0][1];
                dp[1][2][1] = arr[i][2] + dp[0][1][1];
            } else {
                dp[1][1][1] = arr[i][1] + MIN(dp[0][0][1], dp[0][2][1]);
                dp[1][2][1] = arr[i][2] + dp[0][2][1];
            }
        } else {
            dp[1][0][1] = arr[i][0] + dp[0][1][1];
            if(b121) {
                dp[1][1][1] = arr[i][1] + dp[0][1][1];
                dp[1][2][1] = arr[i][2] + dp[0][1][1];
            } else {
                dp[1][1][1] = arr[i][1] + dp[0][2][1];
                dp[1][2][1] = arr[i][2] + dp[0][2][1];
            }
        }
    }

    cout << MAX(dp[1][0][0], MAX(dp[1][1][0], dp[1][2][0])) << ' '
         << MIN(dp[1][0][1], MIN(dp[1][1][1], dp[1][2][1]));
    return 0;
}