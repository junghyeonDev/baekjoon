// https://www.acmicpc.net/problem/2718
// 타일 채우기
// 다이나믹 프로그래밍(dynamic programming)

#include <iostream>
using namespace std;
int N, T, m;
int dp[1000][3]; // [][0] : 꽉 찬 것, [][1] : 상하 2개 빈 것, [][1] : 하단 2개 빈 것
// 1000은 임의의 수

void algorithm(int num) {
    dp[1][0] = 1;
    dp[1][1] = 1;
    dp[1][2] = 1;
    dp[2][0] = 5;
    dp[2][1] = 1;
    dp[2][2] = 2;
    for(int i = 3; i <= num; i++) {
        dp[i][0] = dp[i - 2][0] + dp[i - 1][0] + dp[i - 1][1] + 2 * dp[i - 1][2];
        dp[i][1] = dp[i - 1][0] + dp[i - 2][1];
        dp[i][2] = dp[i - 1][0] + dp[i - 1][2];
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    int* tc = new int[T];
    for(int i = 0; i < T; i++) {
        cin >> tc[i];
        if(m < tc[i]) {
            m = tc[i];
        }
    }
    algorithm(m);
    for(int i = 0; i < T; i++) {
        cout << dp[tc[i]][0] << '\n';
    }
    delete[] tc;
    return 0;
}