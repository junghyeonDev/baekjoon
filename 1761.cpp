// https://www.acmicpc.net/problem/1761
// 정점들의 거리
// LCA

#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int to, weight;
};

int N, M, root = 1;
int height;
int depth[40001];
int ancestor[20][40001];
int dist[20][40001];
vector<Edge> adj[40001];

void make_tree(int node, int parent, int weight) {
    depth[node] = depth[parent] + 1;
    ancestor[0][node] = parent;
    dist[0][node] = weight;
    for(Edge &next : adj[node]) {
        if(next.to == parent) {
            continue;
        }
        make_tree(next.to, node, next.weight);
    }
}

int get_distance(int node1, int node2) {
    int distance = 0;
    if(depth[node1] != depth[node2]) {
        if(depth[node1] > depth[node2]) {
            swap(node1, node2);
        }
        for(int bit = height; bit >= 0; bit--) {
            if(depth[node1] <= depth[ancestor[bit][node2]]) {
                distance += dist[bit][node2];
                node2 = ancestor[bit][node2];
            }
        }
    }
    if(node1 != node2) {
        for(int bit = height; bit >= 0; bit--) {
            if(ancestor[bit][node1] != ancestor[bit][node2]) {
                distance += dist[bit][node1];
                distance += dist[bit][node2];
                node1 = ancestor[bit][node1];
                node2 = ancestor[bit][node2];
            }
        }
        distance += dist[0][node1];
        distance += dist[0][node2];
    }
    return distance;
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
    height = (int)floor(log2(N));
    depth[0] = -1;
    make_tree(root, 0, 0);
    for(int bit = 1; bit <= height; bit++) {
        for(int node = root + 1; node <= N; node++) {
            if(ancestor[bit - 1][node] != 0) {
                ancestor[bit][node] = ancestor[bit - 1][ancestor[bit - 1][node]];
                dist[bit][node] = dist[bit - 1][node] + dist[bit - 1][ancestor[bit - 1][node]];
            }
        }
    }
    cin >> M;
    for(int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        cout << get_distance(A, B) << '\n';
    }
    return 0;
}