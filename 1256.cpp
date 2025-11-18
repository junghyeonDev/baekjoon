// https://www.acmicpc.net/problem/1256
// 사전
// dp
// dp[n][m] : 'a' 와 'z' 가 n, m 개 있을 때 만들 수 있는 단어의 개수
// dp 완성 후 역추적하며 'a' or 'z' 출력

#include <iostream>
#include <algorithm>
#include <string>
#define MAX 1'000'000'000
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, M, K, dp[101][101];
    cin >> N >> M >> K; // K : 1 부터 시작
    for(int i = 0; i <= 100; i++) {
        for(int j = 0; j <= 100; j++) {
            if(i == 0 && j == 0) {
                dp[i][j] = 0;
            } else if(i == 0 || j == 0) {
                dp[i][j] = 1;
            } else {
                dp[i][j] = min(dp[i - 1][j] + dp[i][j - 1], MAX);
            }
        }
    }
    if(dp[N][M] < K) {
        cout << -1;
        return 0;
    }
    int a = N, z = M, k = K;
    string result;
    for(int i = 0; i < N + M; i++) {
        if(a == 0) {
            result += 'z';
            z--;
        } else if(z == 0) {
            result += 'a';
            a--;
        } else if(k <= dp[a - 1][z]) {
            result += 'a';
            a--;
        } else {
            k -= dp[a - 1][z];
            result += 'z';
            z--;
        }
    }
    cout << result;
    return 0;
}