// https://www.acmicpc.net/problem/1272
// 특별 노드
// 트리에서의 다이나믹 프로그래밍

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N, root, weight[1001], result, dp[1001][1001];
vector<int> adj[1001];

// dp[node][special] : node 의 가장 가까운 특별 노드인 부모가 special 일 때 가중치 합의 최솟값
int get_dp(int node, int parent, int special) {
    int &ret = dp[node][special];
    if(ret) { // weight > 0
        return ret;
    }
    int sum1 = weight[node], sum2 = weight[node] - weight[special];
    for(int child : adj[node]) {
        if(child == parent) {
            continue;
        }
        sum1 += get_dp(child, node, node);
        sum2 += get_dp(child, node, special);
    }
    return ret = min(sum1, sum2);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> root;
    for(int i = 1; i <= N; i++) {
        cin >> weight[i];
    }
    for(int i = 0; i < N - 1; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    result = weight[root];
    for(int node : adj[root]) {
        result += get_dp(node, root, root);
    }
    cout << result;
    return 0;
}