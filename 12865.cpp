// https://www.acmicpc.net/problem/12865
// 평범한 배낭
// 다이나믹 프로그래밍(dynamic programming), 배낭 문제(knapsack)

#include <iostream>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
int N, K;
int item[101][2]; // w, v
int dp[100001][101]; // dp[k][n] : 무게 k인 배낭에 n번 째 물건까지의 최대가치

void knapsack() {
    // weight == 0 일 때 dp 값은 0 (전역변수라 이미 0)
    for(int weight = 1; weight <= K; weight++) {
        for(int i = 1; i <= N; i++) {
            int item_weight = item[i][0];
            int item_value = item[i][1];
            if(item_weight > weight) {
                dp[weight][i] = dp[weight][i - 1];
            } else {
                dp[weight][i] = MAX(dp[weight][i - 1], item_value + dp[weight - item_weight][i - 1]);
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 1; i <= N; i++) {
        cin >> item[i][0] >> item[i][1];
    }
    knapsack();
    cout << dp[K][N];
    return 0;
}
