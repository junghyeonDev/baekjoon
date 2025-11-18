// https://www.acmicpc.net/problem/2533
// 사회망 서비스(SNS)
// 트리에서의 다이나믹 프로그래밍

#include <iostream>
#include <vector>
#include <algorithm>
#define MAX 1000001
using namespace std;
int N, dp[MAX][2]; // dp[node][included]
vector<int> adj[MAX];

// inlcuded : 얼리어답터에 root 가 포함되었는 지
int get_dp(int root, bool included, int parent = 0) {
    int &ret = dp[root][included];
    if(ret != MAX) {
        return ret;
    }
    int sum_child_dp = 0;
    for(int child : adj[root]) {
        if(child == parent) {
            continue;
        }
        // root 노드 포함인 경우 : child 의 included 는 무관, 두 경우 중 최솟값을 채택
        // root 노드 미포함인 경우 : child 는 모두 included 여야함
        int child_dp = get_dp(child, !included, root);
        if(included) {
            child_dp = min(child_dp, get_dp(child, included, root));
        }
        sum_child_dp += child_dp;
    }
    return ret = (int)included + sum_child_dp; // included : root 노드 자신
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    fill(&dp[0][0], &dp[MAX - 1][2], MAX);
    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    cout << min(get_dp(1, false), get_dp(1, true));
    return 0;
}