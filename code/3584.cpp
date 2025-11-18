// https://www.acmicpc.net/problem/3584
// 가장 가까운 공통 조상
// 최소 공통 조상, bfs 사용하여 직접 구현
// LCA 알고리즘 사용x

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int T, N, target1, target2;
int parent[10001], visited[10001];
vector<int> child[10001];

// child 에 대해서만 dfs
bool dfs(int node, int target) {
    visited[node] = 1;
    if(node == target) {
        return true;
    }
    for(int next : child[node]) {
        if(dfs(next, target)) {
            return true;
        }
    }
    return false;
}

int get_LCA(int node1, int node2) {
    int LCA = node1;
    while(!dfs(LCA, node2)) {
        LCA = parent[LCA];
    }
    return LCA;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
    cin >> T;
    for(int t = 0; t < T; t++) {
        memset(visited, 0, sizeof(visited));
        cin >> N; // 노드의 수 : N
        for(int i = 0; i < N; i++) {
            child[i].clear();
        }
        for(int i = 0; i < N - 1; i++) { // 트리에서 간선의 수 : N - 1
            int A, B;
            cin >> A >> B;
            parent[B] = A; // A 가 B 의 부모
            child[A].push_back(B); // B 는 A 의 자식
        }
        cin >> target1 >> target2;
        cout << get_LCA(target1, target2) << '\n';
    }
    return 0;
}