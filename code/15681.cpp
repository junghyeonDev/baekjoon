// https://www.acmicpc.net/problem/15681
// 트리와 쿼리
// 그래프 이론, 그래프 탐색, dp
// 트리에서 노드의 수를 세는 문제이지만 그 횟수가 1e5, 노드의 수도 1e5 이므로 dp 를 사용

#include <iostream>
#include <queue>
#include <vector>
#include <memory.h>
using namespace std;
int N, R, Q;
vector<int> adj[100001];
int dp[100001], visited[100001];

int count_node(int root) {
    visited[root] = 1;
    int &ret = dp[root];
    if(ret != -1) {
        return ret;
    }
    ret = 1; // root 자신
    for(int next : adj[root]) {
        if(!visited[next]) {
            ret += count_node(next); // recursive -> dfs
        }
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> R >> Q;
    for(int i = 0; i < N - 1; i++) {
        int U, V;
        cin >> U >> V;
        adj[U].push_back(V);
        adj[V].push_back(U);
    }
    count_node(R);
    for(int i = 0; i < Q; i++) {
        int root;
        cin >> root;
        cout << dp[root] << '\n';
    }
    return 0;
}