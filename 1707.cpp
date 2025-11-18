// https://www.acmicpc.net/problem/1707
// 이분 그래프
// bfs, dfs, 이분 그래프
// 모든 정점이 서로 연결되어 있지 않은 케이스도 있음 주의

#include <iostream>
#include <queue>
#include <vector>
#include <memory.h>
#define BLUE 1
#define RED 2
using namespace std;
int T, V, E;
vector<int> visited;
vector<vector<int>> adj;

bool is_bipartite_graph_bfs(int start) {
    queue<int> q;
    q.push(start);
    visited[start] = BLUE;
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        for(int next : adj[cur]) {
            if(!visited[next]) {
                q.push(next);
                visited[next] = (visited[cur] == BLUE ? RED : BLUE);
                continue;
            }
            if(visited[next] == visited[cur]) {
                return false;
            }            
        }
    }
    return true;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> V >> E;
        visited.assign(V + 1, 0);
        adj.assign(V + 1, {});
        for(int i = 0; i < E; i++) {
            int from, to;
            cin >> from >> to;
            adj[from].push_back(to);
            adj[to].push_back(from);
        }
        bool result = true;
        for(int i = 1; i <= V; i++) {
            if(visited[i]) {
                continue;
            }
            if(!is_bipartite_graph_bfs(i)) {
                result = false;
                break;
            }
        }
        cout << (result ? "YES" : "NO") << '\n';
    }
    return 0;
}