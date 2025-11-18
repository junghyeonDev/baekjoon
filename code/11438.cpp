// https://www.acmicpc.net/problem/11438
// LCA 2
// LCA(Lowest Common Ancestor) 알고리즘

#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
int N, M, root = 1;
int height; // 2**16 = 65536 < 100000(n 최대 범위)
int depth[100001]; // 노드의 깊이(레벨)
int ancestor[20][100001]; // 희소 배열(sparse table), ancestor[bit][node] : node 의 (1<<bit) 번 째 부모 노드
vector<int> adj[100001];

void make_tree(int node, int parent) {
    depth[node] = depth[parent] + 1; // node 의 depth 설정
    ancestor[0][node] = parent; // node 의 (1<<0) 번 째 부모는 parent
    for(int next : adj[node]) { // dfs
        if(next == parent) { // 부모 노드는 pass
            continue;
        }
        make_tree(next, node);
    }
}

int LCA(int node1, int node2) {
    if(depth[node1] != depth[node2]) {
        if(depth[node1] > depth[node2]) {
            swap(node1, node2);
        }
        // depth[node1] < depth[node2] 인 상태에서
        // depth 가 깊은 node2 를 node1 과 같은 depth 까지 이동
        // 이때 bit = [height,0] 으로 log2(N) 의 시간복잡도로 이동
        for(int bit = height; bit >= 0; bit--) {
            if(depth[node1] <= depth[ancestor[bit][node2]]) {
                node2 = ancestor[bit][node2];
            }
        }
    }
    // depth[node1] == depth[node2] 인 상태에서
    // node1 과 node2 가 같아지도록 부모노드로 이동
    // 이때도 위와 같은 방법으로 log2(N) 의 시간복잡도로 이동
    int lca = node1;
    if(node1 != node2) {
        for(int bit = height; bit >= 0; bit--) {
            // (1<<bit) 만큼 부모노드로 이동했음 두 노드가 다르다면 LCA 에 가까워지도록 이동
            if(ancestor[bit][node1] != ancestor[bit][node2]) {
                node1 = ancestor[bit][node1];
                node2 = ancestor[bit][node2];
            }
            // 위에서 이동했다면 lca 에 가까워진 것, 안했다면 이동했을 위치가 lca
            lca = ancestor[bit][node1];
        }
    }
    return lca;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    height = (int)floor(log2(N)); // height 전처리, O(log2(N)) 과 관련
    depth[0] = -1; // 노드 번호 : 1 ~ N, depth[root] = 0 이 되도록 depth[0] = -1
    make_tree(root, 0); // root(1 고정) 부터 tree(sparse table) 생성
    for(int bit = 1; bit <= height; bit++) { // fill sparse table
        for(int node = root + 1; node <= N; node++) {
            if(ancestor[bit - 1][node] != 0) {
                ancestor[bit][node] = ancestor[bit - 1][ancestor[bit - 1][node]];
            }
        }
    }
    cin >> M;
    for(int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        cout << LCA(A, B) << '\n';
    }
    return 0;
}