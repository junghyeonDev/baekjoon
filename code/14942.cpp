// https://www.acmicpc.net/problem/14942
// 개미
// 희소 배열

#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
using namespace std;

struct Edge {
    int to, weight;
};

int N, ant[100001];
vector<Edge> adj[100001];
int root = 1, height;
int depth[100001];
int ancestor[20][100001];
int dist[20][100001];

void dfs(int node, int parent, int weight) {
    depth[node] = depth[parent] + 1;
    ancestor[0][node] = parent;
    dist[0][node] = weight;
    for(Edge &e : adj[node]) {
        if(e.to == parent) {
            continue;
        }
        dfs(e.to, node, e.weight);
    }
}

void fill_sparse_table() {
    height = (int)floor(log2(N));
    depth[0] = -1;
    dfs(root, 0, -1);
    for(int bit = 1; bit <= height; bit++) {
        for(int node = 2; node <= N; node++) {
            if(ancestor[bit - 1][node] != 0) {
                ancestor[bit][node] = ancestor[bit - 1][ancestor[bit - 1][node]];
                dist[bit][node] = dist[bit - 1][node] + dist[bit - 1][ancestor[bit - 1][node]];
            }
        }
    }
}

int farthest_reachable_node(int node, int energy) {
    for(int bit = height; bit >= 0; bit--) {
        if(ancestor[bit][node] != 0 && energy >= dist[bit][node]) {
            energy -= dist[bit][node];
            node = ancestor[bit][node];
        }
    }
    return node;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> ant[i];
    }
    for(int i = 0, from, to, weight; i < N - 1; i++) {
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }
    fill_sparse_table();
    for(int i = 1; i <= N; i++) {
        cout << farthest_reachable_node(i, ant[i]) << '\n';
    }
    return 0;
}