// https://www.acmicpc.net/problem/11400
// 단절선
// dfs, 단절점과 단절선

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int V, E, visited[100001]; // node : 1 ~ V
vector<int> adj[100001];
vector<pair<int,int>> bridge; // 단절선

// node 에서 방문할 수 있는 노드 중 방문 순서의 최솟값을 반환한다.
// 이때, 부모 노드로의 재방문은 제외한다.
// 각 자식 노드에 대해 자식 노드의 방문 순서가 node 보다 크면 해당 간선으로 이동하지 않으면 
// 다른 경로로는 위 자식 노드로 이동할 수 없다는 의미이므로 해당 간선은 단절선이 된다.
int dfs(int node, int parent, int order) {
    visited[node] = order;
    int min_order = order;
    for(int next : adj[node]) {
        if(next == parent) {
            continue;
        }
        if(!visited[next]) { // 미방문 정점 -> dfs
            int next_order = dfs(next, node, order + 1);
            if(next_order > order) {
                bridge.push_back({min(node, next), max(node, next)});
            }
            min_order = min(min_order, next_order);
        } else { // 이미 방문한 정점(사이클 존재)
            min_order = min(min_order, visited[next]);
        }
    }
    return min_order;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> V >> E;
    for(int i = 0; i < E; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    for(int i = 1; i <= V; i++) {
        if(!visited[i]) {
            dfs(i, 0, 1);
        }
    }
    sort(bridge.begin(), bridge.end());
    cout << bridge.size() << '\n';
    for(pair<int,int> &p : bridge) {
        cout << p.first << ' ' << p.second << '\n';
    }
    return 0;
}