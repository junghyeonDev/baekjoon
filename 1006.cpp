// https://www.acmicpc.net/problem/1006
// 습격자 초라기
// dp
// 선형 상태로 먼저 고려(dp), 14852번(타일 채우기 3)과 유사
// 원형의 경우 N 과 1 사이 연결 가능한 경우 4가지를 각각 고려하여 최소값을 계산

#include <iostream>
#include <algorithm>
#define IN 0
#define OUT 1
#define ALL 2
#define INF 100000
using namespace std;
int T, N, W, result;
int enemy[10002][2]; // [N][IN|OUT]
int dp[10001][3]; // N 번까지 - IN(0) : IN 까지 채움, OUT(1) : OUT 까지 채움, ALL(2) : IN,OUT 둘 다 채움

void fill_dp(int in_init, int out_init, int all_init) {
    dp[1][IN] = in_init;
    dp[1][OUT] = out_init;
    dp[1][ALL] = all_init;
    for(int i = 2; i <= N; i++) {
        // IN
        dp[i][IN] = dp[i - 1][ALL] + 1; // IN 만 별개로 채움
        if(enemy[i - 1][IN] + enemy[i][IN] <= W) { // 이전 IN - 현재 IN 연결 가능
            dp[i][IN] = min(dp[i][IN], dp[i - 1][OUT] + 1);
        }
        // OUT
        dp[i][OUT] = dp[i - 1][ALL] + 1; // OUT 만 별개로 채움
        if(enemy[i - 1][OUT] + enemy[i][OUT] <= W) { // 이전 OUT - 현재 OUT 연결 가능
            dp[i][OUT] = min(dp[i][OUT], dp[i - 1][IN] + 1);
        }
        // ALL
        dp[i][ALL] = min(dp[i][IN] + 1, dp[i][OUT] + 1); // dp[i][IN], dp[i][OUT] 에서 빈 곳을 별개로 채움
        if(enemy[i][IN] + enemy[i][OUT] <= W) { // 현재 IN - 현재 OUT 연결 가능
            dp[i][ALL] = min(dp[i][ALL], dp[i - 1][ALL] + 1);
        }
        if(i >= 2 && enemy[i - 1][IN] + enemy[i][IN] <= W && enemy[i - 1][OUT] + enemy[i][OUT] <= W) { // IN 과 OUT 각각 연결가능한 경우
            dp[i][ALL] = min(dp[i][ALL], dp[i - 2][ALL] + 2);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> N >> W;
        for(int i : {IN, OUT}) {
            for(int j = 1; j <= N; j++) {
                cin >> enemy[j][i];
            }
        }
        if(N == 1) { // N 이 1 인 경우 예외 처리
            cout << (enemy[1][IN] + enemy[1][OUT] <= W ? 1 : 2) << '\n';
            continue;
        }
        result = INF;
        // 각 케이스의 조건에 맞게 첫 번째 IN, OUT 값을 수정 -> fill_dp -> 초기값으로 재수정
        int &enemy_first_IN = enemy[1][IN]; // 첫 번째 IN 공간
        int &enemy_first_OUT = enemy[1][OUT]; // 첫 번째 OUT 공간
        int enemy_first_IN_init = enemy_first_IN; // 초기값
        int enemy_first_OUT_init = enemy_first_OUT; // 초기값
        // case 1 : N 과 1 사이 모두 끊어진 경우
        fill_dp(1, 1, (enemy[1][IN] + enemy[1][OUT] <= W ? 1 : 2));
        result = min(result, dp[N][ALL]);
        // case 2 : N 과 1 사이 IN 만 연결된 경우
        if(enemy[N][IN] + enemy[1][IN] <= W) {
            enemy_first_IN = INF;
            enemy_first_OUT = enemy_first_OUT_init;
            fill_dp(1, 1, 2);
            enemy_first_IN = enemy_first_IN_init;
            result = min(result, dp[N][OUT]);
        }
        // case 3 : N 과 1 사이 OUT 만 연결된 경우
        if(enemy[N][OUT] + enemy[1][OUT] <= W) {
            enemy_first_IN = enemy_first_IN_init;
            enemy_first_OUT = INF;
            fill_dp(1, 1, 2);
            enemy_first_OUT = enemy_first_OUT_init;
            result = min(result, dp[N][IN]);
        }
        // case 4 : N 과 1 사이 IN 과 OUT 모두 연결된 경우
        if(enemy[N][IN] + enemy[1][IN] <= W && enemy[N][OUT] + enemy[1][OUT] <= W) {
            enemy_first_IN = INF;
            enemy_first_OUT = INF;
            fill_dp(1, 1, 2);
            enemy_first_IN = enemy_first_IN_init;
            enemy_first_OUT = enemy_first_OUT_init;
            result = min(result, dp[N - 1][ALL]);
        }
        cout << result << '\n';
    }
    return 0;
}