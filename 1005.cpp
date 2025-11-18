// https://www.acmicpc.net/problem/1005
// ACM Craft
// dp, 그래프, 위상 정렬, 방향 비순환 그래프

// try1 : dp x + 재귀 -> 바로 시간초과
// try2 : dp(초기화 0) + 재귀 -> 약 60% 시간초과
// try3 : 현재 dp(초기화 -1) + 재귀 -> 맞았습니다!! 148ms
//        건설 소모 시간이 0 일 수 있으므로 dp의 초기값이 0 이면
//        0이 초기값 0 인지 건설 후 시간이 0 인지 구별 불가능 -> -1 로 초기화

#include <iostream>
#include <vector>
#include <queue>
#include <memory.h>
#define FORWARD 0
#define BACKWARD 1
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;

int T, N, K, W, result;
int cost[1001];
int dp[1001];
vector<int> backward[1001];

int get_cost(int n) {
    if(dp[n] != -1) {
        return dp[n];
    }
    int result = 0;
    for(int base : backward[n]) {
        result = MAX(result, get_cost(base));
    }
    result += cost[n];
    dp[n] = result;
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int tc = 0; tc < T; tc++) {
        cin >> N >> K;
        for(int i = 1; i <= N; i++) {
            cin >> cost[i];
            dp[i] = -1;
            backward[i].clear();
        }
        for(int i = 0; i < K; i++) {
            int base, target;
            cin >> base >> target;
            backward[target].push_back(base);
        }
        cin >> W;
        result = get_cost(W);
        cout << result << '\n';
    }
    return 0;
}