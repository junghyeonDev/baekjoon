// https://www.acmicpc.net/problem/11400
// 단절선
// dfs, 단절점과 단절선
// 11400-1 과 동일 알고리즘, 약간 다른 구현 방법

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int V, E, order = 0; // node : 1 ~ V
int visited[100001], id[100001];
vector<int> adj[100001];
vector<pair<int,int>> bridge; // 단절선

void dfs(int node, int parent) {
    // 방문 순서대로 visited, id 초기화
    visited[node] = id[node] = ++order;
    for(int next : adj[node]) {
        if(next == parent) { // 부모 노드가 아닌
            continue;
        }
        if(!visited[next]) { // 미방문 정점에 대해
            dfs(next, node); // dfs
            // dfs 과정에서 visited 가 바뀌지 않았다면(visited == id)
            // node->next edge 가 없었다면 next 로 이동 불가하다는 의미
            if(visited[next] == id[next]) {
                bridge.push_back({min(node, next), max(node, next)});
            }
        }
        visited[node] = min(visited[node], visited[next]);
    }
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
            dfs(i, 0);
        }
    }
    sort(bridge.begin(), bridge.end());
    cout << bridge.size() << '\n';
    for(pair<int,int> &p : bridge) {
        cout << p.first << ' ' << p.second << '\n';
    }
    return 0;
}