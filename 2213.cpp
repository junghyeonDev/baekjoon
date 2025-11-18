// https://www.acmicpc.net/problem/2213
// 트리의 독립집합
// 트리에서의 다이나믹 프로그래밍

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N, weight[10001], dp[10001][2], selected[10001];
vector<int> adj[10001], res;

int get_dp(int node, int parent, bool included) {
    int &ret = dp[node][included];
    if(ret) return ret;
    if(included)
        ret = weight[node];
    for(int next : adj[node]) {
        if(next == parent) continue;
        int cur = get_dp(next, node, false);
        if(!included)
            cur = max(cur, get_dp(next, node, true));
        ret += cur;
    }
    return ret;
}

void track(int node, int parent) {
    if(get_dp(node, parent, true) > get_dp(node, parent, false) && !selected[parent]) {
        res.push_back(node);
        selected[node] = 1;
    }
    for(int next : adj[node]) {
        if(next == parent) continue;
        track(next, node);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> weight[i];
    for(int i = 0, a, b; i < N - 1; i++) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    adj[0].push_back(1);
    get_dp(0, 0, 0);
    track(0, 0);
    sort(res.begin(), res.end());
    cout << get_dp(0, 0, 0) << '\n';
    for(int node : res)
        cout << node << ' ';    
    return 0;
}