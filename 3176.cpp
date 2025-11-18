// https://www.acmicpc.net/problem/3176
// 도로 네트워크
// LCA 알고리즘, 트리, 희소 배열
// N <= 1e5 개의 정점, N - 1 개의 간선으로 이루어진 그래프 -> 트리
// 트리의 서로 다른 두 노드 사이의 경로에서 min, max weight 출력

#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#define INF 1000001
using namespace std;

struct Edge {
    int to, weight;
};

int N, K, root = 1;
int height;
int depth[100001];
int ancestor[20][100001]; // 기본 sparse_table
int min_sparse[20][100001]; // 응용 sparse_table
int max_sparse[20][100001]; // 응용 sparse_table
vector<Edge> adj[100001];

void make_tree(int node, int parent, int weight) {
    depth[node] = depth[parent] + 1;
    ancestor[0][node] = parent;
    min_sparse[0][node] = max_sparse[0][node] = weight;
    for(Edge &edge : adj[node]) {
        if(edge.to == parent) {
            continue;
        }
        make_tree(edge.to, node, edge.weight);
    }
}

pair<int,int> solve(int node1, int node2) { // LCA 알고리즘 활용
    int min_weight = INF, max_weight = 0;
    if(depth[node1] != depth[node2]) {
        if(depth[node1] > depth[node2]) {
            swap(node1, node2);
        }
        for(int bit = height; bit >= 0; bit--) {
            if(depth[node1] <= depth[ancestor[bit][node2]]) {
                min_weight = min(min_weight, min_sparse[bit][node2]);
                max_weight = max(max_weight, max_sparse[bit][node2]);
                node2 = ancestor[bit][node2];
            }
        }
    }
    if(node1 != node2) {
        for(int bit = height; bit >= 0; bit--) {
            if(ancestor[bit][node1] != ancestor[bit][node2]) {
                min_weight = min(min_weight, min(min_sparse[bit][node1], min_sparse[bit][node2]));
                max_weight = max(max_weight, max(max_sparse[bit][node1], max_sparse[bit][node2]));
                node1 = ancestor[bit][node1];
                node2 = ancestor[bit][node2];
            }
        }
        min_weight = min(min_weight, min(min_sparse[0][node1], min_sparse[0][node2]));
        max_weight = max(max_weight, max(max_sparse[0][node1], max_sparse[0][node2]));
    }
    return {min_weight, max_weight};
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }
    fill(&min_sparse[0][0], &min_sparse[20 - 1][100001], INF);
    height = (int)floor(log2(N));
    depth[0] = -1;
    make_tree(root, 0, 0);
    for(int bit = 1; bit <= height; bit++) {
        for(int node = root + 1; node <= N; node++) {
            if(ancestor[bit - 1][node] != 0) {
                ancestor[bit][node] = ancestor[bit - 1][ancestor[bit - 1][node]];
                min_sparse[bit][node] = min(min_sparse[bit - 1][node], min_sparse[bit - 1][ancestor[bit - 1][node]]);
                max_sparse[bit][node] = max(max_sparse[bit - 1][node], max_sparse[bit - 1][ancestor[bit - 1][node]]);
            }
        }
    }
    cin >> K;
    for(int i = 0; i < K; i++) {
        int A, B;
        cin >> A >> B;
        pair<int,int> result = solve(A, B);
        cout << result.first << ' ' << result.second << '\n';
    }
    return 0;
}