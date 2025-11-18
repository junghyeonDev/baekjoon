// https://www.acmicpc.net/problem/1135
// 뉴스 전하기
// 트리에서의 다이나믹 프로그래밍

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <vector>
using namespace std;
int N, senior[50], dp[50];
vector<int> junior[50];

// idx 번 직원의 모든 직간접적 부하 모두에게 소식을 전하는데 걸리는 시간을 반환
int get_dp(int idx) {
    int &ret = dp[idx];
    if(ret != -1) {
        return ret;
    }
    if(junior[idx].size() == 0) {
        return ret = 0;
    }
    ret = 0;
    vector<int> time;
    for(int j : junior[idx]) {
        time.push_back(get_dp(j));
    }
    sort(time.begin(), time.end(), greater<>());
    for(int i = 0; i < time.size(); i++) {
        ret = max(ret, (i + 1) + time[i]);
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> senior[i];
        if(senior[i] != -1) {
            junior[senior[i]].push_back(i); 
        }
    }
    cout << get_dp(0);
    return 0;
}