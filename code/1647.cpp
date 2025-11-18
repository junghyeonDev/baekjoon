// https://www.acmicpc.net/problem/1647
// 도시 분할 계획
// MST, kruskal
// kruskal에서 마지막 간선만 제외

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef struct edge{
    int start, end, weight;
    bool operator<(const struct edge& e) const { // 오름차순
        return weight < e.weight;
    }
} Edge;

int N, M, result;
int parent[100001];
vector<Edge> edges;

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) {
        parent[node2] = node1;
    }
}

bool is_cycle(int node1, int node2) {
    return find_parent(node1) == find_parent(node2);
}

void kruskal() {
    int heaviest = 0;
    for(Edge e : edges) {
        if(!is_cycle(e.start, e.end)) {
            result += e.weight;
            heaviest = e.weight;
            union_parent(e.start, e.end);
        }
    }
    result -= heaviest;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        edges.push_back({from, to, weight});
    }
    sort(edges.begin(), edges.end());
    for(int i = 1; i <= N; i++) {
        parent[i] = i;
    }
    kruskal();
    cout << result;
    return 0;
}