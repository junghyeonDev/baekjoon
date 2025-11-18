// https://www.acmicpc.net/problem/1939
// 중량제한
// 분리 집합 or 이분 탐색 + bfs
// 분리 집합 : 중량제한 높은 순으로 출발지와 도착지가 이어질 때까지 union, 마지막에 추가된 도로의 중량제한 출력
// 이분 탐색 + bfs : 0 ~ 1e9 에 대해 이분 탐색하여 출발지에서 도착지로 도착할 수 있는 지 확인

#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

struct Edge {
    int from, to, weight;
    bool operator<(const Edge &e) const { // weight 내림차순 정렬
        return weight > e.weight;
    }
};

int N, M, from, to, parent[10001], res;
vector<Edge> edges;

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

    cin >> N >> M;
    iota(parent, parent + N + 1, 0);
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        edges.push_back({from, to, weight});
    }
    cin >> from >> to;
    sort(edges.begin(), edges.end());
    for(Edge &e : edges) {
        union_parent(e.from, e.to);
        res = e.weight;
        if(find_parent(from) == find_parent(to)) break;
    }
    cout << res;
    return 0;
}