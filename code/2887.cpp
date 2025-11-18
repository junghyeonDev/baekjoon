// https://www.acmicpc.net/problem/2887
// 행성 터널
// MST
// 두 행성 A(xA, yA, zA), B(xB, yB, zB) 사이 비용 : min(|xA-xB|, |yA-yB|, |zA-zB|)
// 모든 행성을 터널로 연결하는데 필요한 최소 비용 출력

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef struct edge {
    int from, to, weight;
    bool operator<(const struct edge& e) const { // 오름차순
        return weight < e.weight;
    }
} Edge;

int N, result, parent[100001];
vector<Edge> edges;
vector<pair<int,int>> planet[3]; // x,y,z 에 대해 <좌표,행성>

int get_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = get_parent(parent[node]); // 36ms 소모
}

void union_parent(int node1, int node2) {
    node1 = get_parent(node1);
    node2 = get_parent(node2);
    if(node1 != node2) {
        parent[node2] = node1;
    }
}

bool is_cycle(int node1, int node2) {
    return get_parent(node1) == get_parent(node2);
}

void kruskal() {
    for(Edge e : edges) {
        if(!is_cycle(e.from, e.to)) {
            // printf("%d->%d, cost : %d\n", e.from, e.to, e.weight);
            result += e.weight;
            union_parent(e.from, e.to);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        parent[i] = i;
    }
    for(int i = 0; i < N; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        planet[0].push_back({x, i});
        planet[1].push_back({y, i});
        planet[2].push_back({z, i});
    }
    for(int i = 0; i < 3; i++) {
        sort(planet[i].begin(), planet[i].end());
    }
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < planet[i].size() - 1; j++) {
            edges.push_back({planet[i][j].second, planet[i][j + 1].second, planet[i][j + 1].first - planet[i][j].first});
        }
    }
    sort(edges.begin(), edges.end());
    kruskal();
    cout << result;
    return 0;
}