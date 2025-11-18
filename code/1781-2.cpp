// https://www.acmicpc.net/problem/1781
// 컵라면
// 분리 집합, 정렬
// 데드라인이 n 이라는 것은 1~n 일차 중 하루에 일을 배정하면 됨을 의미하므로 10775번(공항)과 같이 union-find 를 이용해 풀이할 수 있다.
// 이때, 얻을 수 있는 컵라면의 수의 최댓값을 구하기 위해 컵라면의 수 내림차순으로 순회한다.
// 참고 : https://www.acmicpc.net/problem/10775, https://www.acmicpc.net/source/77360931

#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;
int N, res, parent[200001];
vector<pair<int,int>> task;

int find_parent(int node) {
    if(parent[node] == node) return node;
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) parent[node1] = node2;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    iota(parent, parent + N + 1, 0);
    for(int i = 0, t, v; i < N; i++) {
        cin >> t >> v;
        task.push_back({-v, t}); // (컵라면 수 내림차순, 데드라인 무관)
    }
    sort(task.begin(), task.end());
    for(auto &[v, t] : task) {
        t = find_parent(t);
        if(t > 0) { // task 배정 가능
            res += (-v);
            union_parent(t, t - 1);
        }
    }
    cout << res;
    return 0;
}