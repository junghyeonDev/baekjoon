// https://www.acmicpc.net/problem/20303
// 할로윈의 양아치
// 그래프 이론, 분리집합(union-find), 배낭 문제(knapsack)

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N, M, K, group[30001][2]; // [0] : 아이의 수, [1] : 사탕 수
int parent[30001], dp[3001][30001];
vector<pair<int,int>> items;

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 == node2) {
        return;
    }
    parent[node2] = node1;
    group[node1][0] += group[node2][0];
    group[node1][1] += group[node2][1];
    group[node2][0] = group[node2][1] = 0;
}


int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M >> K;
    for(int i = 1; i <= N; i++) {
        group[i][0] = 1;
        cin >> group[i][1];
        parent[i] = i;
    }
    for(int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        union_parent(a, b);
    }
    for(int i = 1; i <= N; i++) {
        if(group[i][0] != 0) {
            items.push_back({group[i][0], group[i][1]});
        }
    }
    // knapsack
    for(int k = 1; k < K; k++) {
        for(int item = 0; item < items.size(); item++) {
            int people = items[item].first, candy = items[item].second;
            if(people > k) {
                dp[k][item] = dp[k][item - 1];
            } else {
                dp[k][item] = max(dp[k][item - 1], candy + dp[k - people][item - 1]);
            }
        }
    }
    cout << dp[K - 1][items.size() - 1];
    return 0;
}