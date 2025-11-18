// https://www.acmicpc.net/problem/2565
// 전깃줄
// dp

#include <iostream>
#include <vector>
#include <algorithm>
#define INF 101
using namespace std;
int N, result = INF, dp[100]; // dp[k] : wire[k] 를 마지막으로 가지는 가장 긴 서로 교차하지 않는 wire 부분 집합의 길이
vector<pair<int,int>> wire; // <from,to>

void solve() {
    sort(wire.begin(), wire.end());
    for(int i = 0; i < N; i++) {
        dp[i] = 1;
        for(int j = 0; j < i; j++) {
            if(wire[i].second > wire[j].second) { // i 와 j 가 교차하지 않는 경우
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        result = min(result, N - dp[i]);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int from, to;
        cin >> from >> to;
        wire.push_back({from, to});
    }
    solve();    
    cout << result;
    return 0;
}