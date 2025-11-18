// https://www.acmicpc.net/problem/13306
// 트리
// 분리 집합, 오프라인 쿼리
// 오프라인 쿼리 : 쿼리의 순서를 재배치하는 테크닉
// 본 문제에서는 트리의 간선을 하나씩 제거하고 있음
// 이를 역순으로 진행하면 union-find 문제가 됨

#include <iostream>
#include <numeric>
#include <stack>
using namespace std;
int N, Q, parent[200001], tree_parent[200001], query[400001][3];
stack<bool> result;

int find_parent(int node) {
    if(parent[node] == node) return node;
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) parent[node2] = node1;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> Q;
    iota(parent, parent + N + 1, 0);
    Q += N - 1;
    for(int i = 2; i <= N; i++)
        cin >> tree_parent[i];
    for(int i = 0; i < Q; i++) {
        cin >> query[i][0] >> query[i][1];
        if(query[i][0] == 1) cin >> query[i][2];
    }
    for(int i = Q - 1; i >= 0; i--) {
        if(query[i][0] == 0) union_parent(query[i][1], tree_parent[query[i][1]]);
        else if(query[i][0] == 1) result.push(find_parent(query[i][1]) == find_parent(query[i][2]));
    }
    while(!result.empty()) {
        cout << (result.top() ? "YES" : "NO") << '\n';
        result.pop();
    }
    return 0;
}