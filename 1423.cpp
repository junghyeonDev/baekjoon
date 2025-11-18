// https://www.acmicpc.net/problem/1423
// 원숭이 키우기
// dp

#include <iostream>
#include <algorithm>
#include <memory.h>
using namespace std;
int N, D;
long long character[51], power[51];
long long dp[51][101][101];

// day 일 남음, level 레벨을 선택, 이전 레벨에서 upgrade 명 올라왔을 때 추가로 얻을 수 있는 힘의 최댓값
long long get_dp(int level, int upgrade, int day) {
    long long &ret = dp[level][upgrade][day];
    if(ret != -1) {
        return ret;
    }
    if(level == N) {
        return ret = (character[level] + upgrade) * power[level];
    }
    ret = 0;
    int max_day = min((int)character[level] + upgrade, day);
    for(int i = 0; i <= max_day; i++) {
        ret = max(ret, get_dp(level + 1, i, day - i) + power[level] * (character[level] + upgrade - i));
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> character[i];
    }
    for(int i = 1; i <= N; i++) {
        cin >> power[i];
    }
    cin >> D;
    cout << get_dp(0, 0, D);
    return 0;
}