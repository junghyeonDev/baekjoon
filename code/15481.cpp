// https://www.acmicpc.net/problem/15481
// 그래프와 MST
// 최소 스패닝 트리, 최소 공통 조상, 희소 배열
// 크루스칼 + LCA
// 각 간선을 포함하는 MST 값을 출력
// 전체 그래프의 MST 에서 새로운 간선을 추가하므로서 생기는 cycle 을 제거하는 방식
// MST 로 구성한 sparse table 에서 LCA 알고리즘으로 최대 두 정점 사이의 간선 가중치의 최댓값을 구함

// 추가 아이디어
// 논리적 흐름을 살펴보면 Kruskal 알고리즘은 알고리즘을 시작하는 노드를 설정하지 않음
// 따라서 MST 구성 이후 추가적으로 sparse table 을 구성하기 위한 dfs 및 MST 를 구성하고 있는 adj 가 필요
// Prim 알고리즘을 사용하면 sparse table 과 동일한 root 에서 시작하여
// MST 구성 과정에서 동시에 sparse table 1<<0 을 구성할 수 있지 않을까(dfs 불필요)라는 생각이 듦

#include <iostream>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>
using namespace std;

struct Edge {
    int from, to, weight, idx; // result 출력 순서를 위해 idx 저장
    bool operator<(const Edge &e) const {
        return weight < e.weight;
    }
};

// input
int N, M;
vector<Edge> edges;
// kruskal
int parent[200001];
// lca
int root = 1, height, depth[200001];
int ancestor[20][200001]; // sparse_table
int max_weight[20][200001]; // sparse_table
vector<Edge> adj[200001];
// output
long long result[200001];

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

long long kruskal() {
    long long mst_weight = 0;
    iota(parent, parent + N + 1, 0);
    sort(edges.begin(), edges.end());
    for(auto &[from, to, weight, idx] : edges) {
        if(!is_cycle(from, to)) {
            mst_weight += weight;
            union_parent(from, to);
            adj[from].push_back({from, to, weight, idx});
            adj[to].push_back({to, from, weight, idx});
        }
    }
    return mst_weight;
}

void dfs(int node, int parent, int weight) {
    depth[node] = depth[parent] + 1;
    ancestor[0][node] = parent;
    max_weight[0][node] = weight;
    for(Edge &edge : adj[node]) {
        if(edge.to == parent) {
            continue;
        }
        dfs(edge.to, node, edge.weight);
    }
}

void fill_sparse_table() {
    height = (int)floor(log2(N));
    depth[0] = -1;
    dfs(root, 0, 0);
    for(int bit = 1; bit <= height; bit++) {
        for(int node = 2; node <= N; node++) {
            if(ancestor[bit - 1][node] != 0) {
                ancestor[bit][node] = ancestor[bit - 1][ancestor[bit - 1][node]];
                max_weight[bit][node] = max(max_weight[bit - 1][node], max_weight[bit - 1][ancestor[bit - 1][node]]);
            }
        }
    }
}

int max_weight_LCA(int node1, int node2) {
    int result = 0;
    if(depth[node1] != depth[node2]) {
        if(depth[node1] > depth[node2]) {
            swap(node1, node2);
        }
        for(int bit = height; bit >= 0; bit--) {
            if(depth[node1] <= depth[ancestor[bit][node2]]) {
                result = max(result, max_weight[bit][node2]);
                node2 = ancestor[bit][node2];
            }
        }
    }
    if(node1 != node2) {
        for(int bit = height; bit >= 0; bit--) {
            if(ancestor[bit][node1] != ancestor[bit][node2]) {
                result = max(result, max(max_weight[bit][node1], max_weight[bit][node2]));
                node1 = ancestor[bit][node1];
                node2 = ancestor[bit][node2];
            }
        }
        result = max(result, max(max_weight[0][node1], max_weight[0][node2]));
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1, from, to, weight; i <= M; i++) {
        cin >> from >> to >> weight;
        edges.push_back({from, to, weight, i});
    }
    long long mst_weight = kruskal();
    fill_sparse_table();
    for(Edge &edge : edges) {
        result[edge.idx] = mst_weight + edge.weight - max_weight_LCA(edge.from, edge.to);
    }
    for(int i = 1; i <= M; i++) {
        cout << result[i] << '\n';
    }
    return 0;
}