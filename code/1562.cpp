// https://www.acmicpc.net/problem/1562
// 계단 수
// dp, O(n * 10 * (1<<10))

// 계단 수 : 인접한 모든 자리의 차이가 1, 0으로 시작x
// dp[n(1~n-1)][k(0~9)][b(1~1024-1)] 에 대해
// nk : k-1 or k+1
// nk가 b에 있다면 dp[n+1][nk][b], 없다면 dp[n+1][nk][b | binary[nk]] 에 dp[n][b][k] 를 더하고 MOD

#include <iostream>
#define MOD 1000000000
using namespace std;
int N, result;
int binary[10] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};
int dp[101][10][1024]; // [n][k][b] : 길이가 n(1~100) 이고 k 로 시작하는 계단 수
                       // b : 0~9가 사용되었는지 비트연산

void fill_dp() {
    for (int k = 0; k <= 9; k++) {
        dp[1][k][binary[k]] = 1;
    }
    for (int n = 1; n < N; n++) {
        for (int k = 0; k <= 9; k++) {
            for (int b = 1; b <= 1023; b++) {
                if (dp[n][k][b] == 0) {
                    continue;
                }
                int arr_k[2] = {k - 1, k + 1};
                for (int nk : arr_k) {
                    if (nk < 0 || nk > 9) {
                        continue;
                    }
                    int bi = binary[nk];
                    if (bi & b) {
                        bi = 0;
                    }
                    dp[n + 1][nk][bi | b] = (dp[n + 1][nk][bi | b] + dp[n][k][b]) % MOD;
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
    for(int k = 1; k <= 9; k++) {
        result = (result + dp[N][k][1023]) % MOD;
    }
    cout << result;
    return 0;
}