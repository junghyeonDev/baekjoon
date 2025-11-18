// https://www.acmicpc.net/problem/1833
// 고속철도 설계하기
// 최소 스패닝 트리

#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

struct Edge {
    int from, to, weight;
    bool operator<(const Edge &e) const {
        return weight < e.weight;
    }
};

int N, total_cost, parent[201];
vector<Edge> edges, result;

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
    for(Edge e : edges) {
        if(!is_cycle(e.from, e.to)) {
            total_cost += e.weight;
            union_parent(e.from, e.to);
            result.push_back(e);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    iota(parent + 1, parent + N + 1, 1);
    for(int i = 1; i <= N; i++) {
        for(int j = 1, w; j <= N; j++) {
            cin >> w;
            if(i < j) {
                if(w < 0) {
                    total_cost += (-w);
                    union_parent(i, j);
                    continue;
                }
                edges.push_back({i, j, w});
            }
        }
    }
    sort(edges.begin(), edges.end());
    kruskal();
    cout << total_cost << ' ' << result.size() << '\n';
    for(Edge &e: result) {
        cout << e.from << ' ' << e.to << '\n';
    }
    return 0;
}