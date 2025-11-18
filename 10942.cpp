// https://www.acmicpc.net/problem/10942
// 팰린드롬?
// dp

#include <iostream>
using namespace std;
int N, M;
int arr[2001];
bool dp[2001][2001];

void algorithm() {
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

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    algorithm();
    cin >> M;
    for(int i = 0; i < M; i++) {
        int S, E;
        cin >> S >> E;
        cout << dp[S][E] << '\n';
    }
    return 0;
}