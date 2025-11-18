// https://www.acmicpc.net/problem/1197
// 최소 스패닝 트리
// 풀이 3 - 크루스칼(Kruskal) 알고리즘

// union-find 알고리즘(Disjoint Set을 표현)에서 아래 방법에 대해 시간소모 차이 발생
// return get_parent(parent[node]); // 440ms 소모, parent 를 루트로 설정, O(1)
// return parent[node] = get_parent(parent[node]); // 36ms 소모, parent 를 바로 위 부모로 설정 O(1) ~ O(N)

// 최소 스패닝(신장) 트리(MST, Minimum Spanning Tree) : 주어진 그래프의 모든 정점들을 연결하는 부분 그래프 중에서 그 가중치의 합이 최소인 트리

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

int V, E, result;
int parent[10001];
vector<Edge> edges;

int get_parent(int node) { // find
    if(parent[node] == node) {
        return node;
    }
    // int p = get_parent(parent[node]);
    // parent[node] = p;
    // return p; // 아래와 동일, 대입연산자 =은 *this를 반환한다
    return parent[node] = get_parent(parent[node]); // 36ms 소모
    // return get_parent(parent[node]); // 440ms 소모
}

void union_parent(int node1, int node2) { // union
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
    for(Edge e : edges) { // 모든 간선에 대해
        if(!is_cycle(e.start, e.end)) {
            result += e.weight;
            union_parent(e.start, e.end);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> V >> E;
    for(int i = 0; i < E; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        edges.push_back({from, to, weight});
    }
    sort(edges.begin(), edges.end());
    for(int i = 1; i <= V; i++) {
        parent[i] = i;
    }
    kruskal();
    cout << result;
    return 0;
}