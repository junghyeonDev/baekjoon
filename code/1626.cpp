// https://www.acmicpc.net/problem/1626
// 두 번째로 작은 스패닝 트리
// 최소 스패닝 트리, 최소 공통 조상, 희소 배열
// 15481번(그래프와 MST) 문제에서 아이디어 얻을 수 있었음
// 본 문제에서는 MST 가중치 합이 다른 경우만 유효하게 취급함
// LCA 알고리즘에서 서로 다른 간선이지만 가중치가 같은 경우 무시하고
// 가장 큰 가중치 값, 다음으로 큰 가중치 값만 구하여 결과를 도출함
// 두 pair 값을 합치는 과정에서 merge_max_weight 함수를 이용해야함

#include <iostream>
#include <algorithm>
#include <cmath>
#include <memory.h>
#include <numeric>
#include <set>
#include <vector>
#define MAX 50'001
#define INF ((long long)1e12)
using namespace std;

struct Edge {
    int from, to, weight;
    bool operator<(const Edge &e) const {
        return weight < e.weight;
    }
};

// input
int N, M;
vector<Edge> edges;
// kruskal
int parent[MAX];
// lca
int root = 1, height, depth[MAX];
int ancestor[20][MAX]; // sparse_table
pair<int,int> max_weight[20][MAX]; // sparse_table
vector<Edge> adj[MAX];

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
    int cnt_union = 0;
    iota(parent, parent + N + 1, 0);
    sort(edges.begin(), edges.end());
    for(auto &[from, to, weight] : edges) {
        if(!is_cycle(from, to)) {
            mst_weight += weight;
            cnt_union++;
            union_parent(from, to);
            adj[from].push_back({from, to, weight});
            adj[to].push_back({to, from, weight});
        }
    }
    return cnt_union == N - 1 ? mst_weight : -1;
}

void dfs(int node, int parent, int weight) {
    depth[node] = depth[parent] + 1;
    ancestor[0][node] = parent;
    max_weight[0][node] = {weight, -1};
    for(Edge &edge : adj[node]) {
        if(edge.to == parent) {
            continue;
        }
        dfs(edge.to, node, edge.weight);
    }
}

pair<int,int> merge_max_weight(pair<int,int> &p1, pair<int,int> &p2) {
    auto &[n1, n2] = p1;
    auto &[n3, n4] = p2;
    set<int,greater<int>> s = {n1, n2, n3, n4};
    return {*s.begin(), *(++s.begin())};
}

void fill_sparse_table() {
    height = (int)floor(log2(N));
    depth[0] = -1;
    dfs(root, 0, -1);
    for(int bit = 1; bit <= height; bit++) {
        for(int node = 2; node <= N; node++) {
            if(ancestor[bit - 1][node] != 0) {
                ancestor[bit][node] = ancestor[bit - 1][ancestor[bit - 1][node]];
                max_weight[bit][node] = merge_max_weight(max_weight[bit - 1][node], max_weight[bit - 1][ancestor[bit - 1][node]]);
            }
        }
    }
}

pair<int,int> max_weight_LCA(int node1, int node2) {
    pair<int,int> result = {-1, -1};
    if(depth[node1] != depth[node2]) {
        if(depth[node1] > depth[node2]) {
            swap(node1, node2);
        }
        for(int bit = height; bit >= 0; bit--) {
            if(depth[node1] <= depth[ancestor[bit][node2]]) {
                result = merge_max_weight(result, max_weight[bit][node2]);
                node2 = ancestor[bit][node2];
            }
        }
    }
    if(node1 != node2) {
        for(int bit = height; bit >= 0; bit--) {
            if(ancestor[bit][node1] != ancestor[bit][node2]) {
                result = merge_max_weight(result, max_weight[bit][node1]);
                result = merge_max_weight(result, max_weight[bit][node2]);
                node1 = ancestor[bit][node1];
                node2 = ancestor[bit][node2];
            }
        }
        result = merge_max_weight(result, max_weight[0][node1]);
        result = merge_max_weight(result, max_weight[0][node2]);
    }
    return result;
}

long long second_minimum_spanning_tree() {
    long long mst_weight = kruskal();
    if(mst_weight == -1) {
        return -1;
    }
    fill_sparse_table();
    long long second_mst_weight = INF;
    for(Edge &edge : edges) {
        pair<int,int> edge_change = max_weight_LCA(edge.from, edge.to);
        int weight_change = edge_change.first;
        if(weight_change == edge.weight) {
            weight_change = edge_change.second;
            if(weight_change == -1) { // second 존재x
                continue;
            }
        }
        second_mst_weight = min(second_mst_weight, mst_weight + edge.weight - weight_change);
    }
    return second_mst_weight;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(max_weight, -1, sizeof(max_weight));
    cin >> N >> M;
    for(int i = 0, from, to, weight; i < M; i++) {
        cin >> from >> to >> weight;
        edges.push_back({from, to, weight});
    }
    long long result = second_minimum_spanning_tree();
    cout << (result == INF ? -1 : result);
    return 0;
}