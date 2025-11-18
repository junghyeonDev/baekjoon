// https://www.acmicpc.net/problem/7579.cpp
// 앱
// dp, 배낭 문제, knapsack 알고리즘
// try 1 : memory 와 cost 중 knapsack 알고리즘으로 캐싱하는 대상을 memory 로 풀이, memory 의 범위가 10M 이므로 메모리초과
// try 2 : N <= 100, cost <= 100, total_cost <= 10000 으로 O(10k * 0.1k) 로 풀이 성공

#include <iostream>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
int N, M, total_cost, result;
int memory[101]; // 각 프로세스가 사용중인 메모리, N <= 1'00
int cost[101]; // 각 프로세스의 비활성화 비용(비활성화 후 다시 활성화하는 경우를 고려)
int dp[10001][101]; // dp[k][n] : 무게(여기선 cost) k인 배낭에 n번 째 물건(process)까지의 최대가치

void knapsack(int max_weight) {
    for(int weight = 0; weight <= max_weight; weight++) {
        for(int i = 1; i <= N; i++) {
            // printf("(%d,%d)\n", weight, i);
            int item_weight = cost[i];
            int item_value = memory[i];
            if(item_weight > weight) { // 가방에 못 넣음
                dp[weight][i] = dp[weight][i - 1];
            } else { // 가방에 넣을 수 있음, 해당 item 을 가방에 넣는 경우와 안넣는 경우 비교
                dp[weight][i] = MAX(dp[weight][i - 1], item_value + dp[weight - item_weight][i - 1]);
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M; // N : 활성 프로세스 수, M : 확보해야할 메모리
    for(int i = 1; i <= N; i++) {
        cin >> memory[i];
        // total_memory += memory[i];
    }
    for(int i = 1; i <= N; i++) {
        cin >> cost[i];
        total_cost += cost[i];
    }
    knapsack(total_cost);
    for(int i = 0; i <= total_cost; i++) {
        if(dp[i][N] >= M) {
            result = i;
            break;
        }
    }
    cout << result;
    return 0;
}