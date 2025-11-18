// https://www.acmicpc.net/problem/13511
// 트리와 쿼리 2
// LCA
// LCA 알고리즘에서 각 노드에서 LCA 까지의 간선 수를 계산
// 두 노드 중 k 번 째 노드에 가까운 정점에서 k 혹은 (A-B 경로)-k 의 부모 노드를 출력

#include <iostream>
#include <cmath>
#include <tuple>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int to, weight;
};

int N, M, root = 1;
int height, power_of_two[20];
int depth[100001];
int ancestor[20][100001];
long long dist[20][100001];
vector<Edge> adj[100001];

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

// return length from each node to LCA and total distance(cost, weight)
tuple<int,int,long long> get_distance(int node1, int node2) {
    bool swapped = false;
    int length1 = 0, length2 = 0;
    long long distance = 0;
    if(depth[node1] != depth[node2]) {
        if(depth[node1] > depth[node2]) {
            swapped = true;
            swap(node1, node2);
        }
        for(int bit = height; bit >= 0; bit--) {
            if(depth[node1] <= depth[ancestor[bit][node2]]) {
                (swapped ? length1 : length2) += power_of_two[bit];
                distance += dist[bit][node2];
                node2 = ancestor[bit][node2];
            }
        }
    }
    if(node1 != node2) {
        for(int bit = height; bit >= 0; bit--) {
            if(ancestor[bit][node1] != ancestor[bit][node2]) {
                length1 += power_of_two[bit];
                length2 += power_of_two[bit];
                distance += dist[bit][node1];
                distance += dist[bit][node2];
                node1 = ancestor[bit][node1];
                node2 = ancestor[bit][node2];
            }
        }
        length1 += power_of_two[0];
        length2 += power_of_two[0];
        distance += dist[0][node1];
        distance += dist[0][node2];
    }
    return {length1, length2, distance};
}

int get_nth_parent(int node, int n) {
    for(int bit = height; bit >= 0; bit--) {
        if(n & (1 << bit)) {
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
    for(int i = 0; i < N - 1; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }
    height = (int)floor(log2(N));
    power_of_two[0] = 1;
    for(int i = 1; i <= height; i++) {
        power_of_two[i] = 2 * power_of_two[i - 1];
    }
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
        int op, A, B, k;
        cin >> op >> A >> B;
        int length1, length2;
        long long distance;
        tie(length1, length2, distance) = get_distance(A, B);
        if(op == 1) {
            cout << distance << '\n';
        } else { // op == 2
            cin >> k;
            k--;
            if(k < length1) {
                cout << get_nth_parent(A, k) << '\n';
            } else {
                cout << get_nth_parent(B, length1 + length2 - k) << '\n';
            }
        }
    }
    return 0;
}