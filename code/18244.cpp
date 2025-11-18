// https://www.acmicpc.net/problem/18244
// 변형 계단 수
// dp

// 변형 계단 수는 0 으로 시작가능
// dp[n][k][c*s] : 자릿수가 n, 시작하는 수가 k, 연속해서 변화하고 있는 횟수가 c이고, 변화하는 부호(방향)이 s인 변형 계단 수
// n : 2 ~ N-1, k : 0~9, c : -2~+2(아래에선 1~2), sign : -1 or +1
// c == 1일 때, c -> 2(계속해서 증가 or 감소) or -1
// c == 2일 때, -1(증가->감소, 감소->증가)

#include <iostream>
#define MOD 1000000007
#define SHIFT 2
using namespace std;
int N, result;
int dp[101][10][2 * SHIFT + 1]; // [n][k][c] : 길이 n, 첫 번째 수 k, 연속해서 증가 or 감소 c(-2~2)

void fill_dp() {
    for(int k = 0; k <= 9; k++) {
        dp[1][k][0 + SHIFT] = 1;
        if(k > 0) {
            dp[2][k - 1][-1 + SHIFT] = 1;
        }
        if(k < 9) {
            dp[2][k + 1][1 + SHIFT] = 1;
        }
    }
    int sign[2] = {-1, 1};
    for(int n = 2; n < N; n++) {
        for(int k = 0; k <= 9; k++) {
            for(int c = 1; c <= SHIFT; c++) { // (-1)*c, c => -2 ~ 2
                for(int s : sign) {
                    if(dp[n][k][s * c + SHIFT] == 0) {
                        continue;
                    }
                    // 계속해서 증가 or 감소
                    if(c < SHIFT && k + s >= 0 && k + s <= 9) {
                        dp[n + 1][k + s][s * (c + 1) + SHIFT] += dp[n][k][s * c + SHIFT];
                        dp[n + 1][k + s][s * (c + 1) + SHIFT] %= MOD;
                    }
                    // 증가(감소) 멈추고 감소(증가)
                    int nk = k + (-1) * s;
                    if(nk < 0 || nk > 9) {
                        continue;
                    }
                    dp[n + 1][nk][(-1) * s + SHIFT] += dp[n][k][s * c + SHIFT];
                    dp[n + 1][nk][(-1) * s + SHIFT] %= MOD;
                }
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    fill_dp();
    for(int k = 0; k <= 9; k++) {
        for(int c = (-1) * SHIFT; c <= SHIFT; c++) {
            result += dp[N][k][c + SHIFT];
            result %= MOD;
        }
    }
    cout << result;
    return 0;
}