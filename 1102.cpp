// https://www.acmicpc.net/problem/1102
// 발전소
// dfs + dp

#include <iostream>
#include <memory.h>
#define INF 1000000000
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N, P, result = INF;
int initial_state, initial_working;
int cost[16][16];
int dp[1<<16][16]; // dp[state][n] : state 상태에서 n개 킬때 최솟값

int dfs(int state, int n) {
    int &ret = dp[state][n];
    if(ret != -1) {
        return ret;
    }
    if(n <= 0) {
        return ret = 0;
    }
    ret = INF;
    for(int i = 0; i < N; i++) {
        if(state & (1 << i)) { // 작동중인 발전소 i 에서
            for(int j = 0; j < N; j++) {
                if(state & (1 << j)) {
                    continue;
                }
                // 고장난 발전소 j 를 킨 경우
                ret = MIN(ret, cost[i][j] + dfs(state | (1 << j), n - 1));
            }
        }
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> cost[i][j];
        }
    }
    char c;
    for(int i = 0; i < N; i++) {
        cin >> c;
        if(c == 'Y') {
            initial_state = (initial_state | (1 << i));
            initial_working++;
        }
    }
    cin >> P;

    memset(dp, -1, sizeof(dp));
    result = MIN(result, dfs(initial_state, P - initial_working));
    cout << (result == INF ? -1 : result);
    return 0;
}