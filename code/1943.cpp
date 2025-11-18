// https://www.acmicpc.net/problem/1943
// 동전 분배
// dp, 배낭 문제(knapsack)
// 같은 동전에 의해 true 로 갱신된 값을 이미 지불 가능했던 것으로
// 착각하여 발생하는 오류를 방지하기 위해 goal 을 거꾸로 탐색해야 함에 주의

#include <iostream>
#include <memory.h>
using namespace std;
int T = 3, N, value[101], cnt[101], total;
bool dp[100001];

int solve() {
    if(total % 2 != 0) {
        return 0;
    }
    total /= 2;
    dp[0] = true;
    for(int coin = 1; coin <= N; coin++) {
        for(int goal = total; goal >= value[coin]; goal--) {
            if(dp[goal - value[coin]]) {
                for(int use = 0; use < cnt[coin]; use++) {
                    if(goal + value[coin] * use <= total) {
                        dp[goal + value[coin] * use] = true;
                    }
                }
            }
        }
    }
    return dp[total];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    for(int t = 0; t < T; t++) {
        memset(dp, false, sizeof(dp));
        total = 0;
        cin >> N;
        for(int i = 1; i <= N; i++) {
            cin >> value[i] >> cnt[i];
            total += value[i] * cnt[i];
        }
        cout << solve() << '\n';
    }
    return 0;
}