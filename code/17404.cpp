// https://www.acmicpc.net/problem/17404
// RGB거리 2
// dp
// 1 ~ N 개의 집이 원형으로 배치된 상태에서 이웃한 집과 색이 다르게 하는 최소 비용
// 1번 집의 색에 따라 2~N까지 이전 집과 색이 다르게 색을 칠하며 MIN 값 dp 에 저장
// 마지막에 첫 번째 집과 N 번째 집의 색이 다른 최소 비용 출력

#include <iostream>
#define MIN(x,y) ((x) < (y) ? (x) : (y))
#define INF 10000000
using namespace std;
int N, result = INF;
int dp[3][1001][3], cost[1001][3];

void fill_dp() {
    for(int color_1st = 0; color_1st <= 2; color_1st++) {
        dp[color_1st][1][color_1st] = cost[1][color_1st]; // 첫 번째 집이 color 일 때 dp = cost
        for(int n = 2; n <= N; n++) {
            for(int color_nth = 0; color_nth <= 2; color_nth++) {
                dp[color_1st][n][color_nth] = INF; // initial value
                for(int another_color = 0; another_color <= 2; another_color++) {
                    if(color_nth == another_color || (n == 2 && another_color != color_1st)) { // another_color : n-1 번째 집의 색
                        continue; // 예외적으로 n == 2 일 때 another_color 가 첫 번째 집의 색이므로 another_color != color_1st 인 경우 continue, dp의 초항을 n == 2 일 때까지 초기화 할 수도 있음
                    }
                    dp[color_1st][n][color_nth] = MIN(dp[color_1st][n][color_nth], dp[color_1st][n - 1][another_color] + cost[n][color_nth]);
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
    for(int i = 1; i <= N; i++) {
        for(int j = 0; j < 3; j++) {
            cin >> cost[i][j];
        }
    }
    fill_dp();
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(i == j) {
                continue;
            }
            result = MIN(result, dp[i][N][j]);
        }
    }
    cout << result;
    return 0;
}