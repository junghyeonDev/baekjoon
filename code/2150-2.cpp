// https://www.acmicpc.net/problem/2150
// Strongly Connected Component
// 강한 연결 요소
// 아래 코드는 코사라주(Kosaraju)의 알고리즘을 활용한 코드이다.

#include <iostream>
#include <algorithm>
#include <stack>
#include <vector>
#include <memory.h>
#define MAX 10001
using namespace std;
int V, E;
int visited[MAX];
stack<int> s;
vector<int> adj[MAX], adj_rev[MAX];
vector<vector<int>> scc_list; // Strongly Connected Component

// 순방향 dfs, 끝나는 순서대로 stack 에 push
void dfs(int node) {
    visited[node] = 1;
    for(int next : adj[node]) {
        if(!visited[next]) {
            dfs(next);
        }
    }
    s.push(node);
}

// node 에서 역방향 dfs 로 방문하지 않은 정점 중 방문 가능한 정점을 같은 SCC 에 추가
void dfs_rev(int node, int idx) {
    visited[node] = 1;
    scc_list[idx].push_back(node);
    for(int next : adj_rev[node]) {
        if(!visited[next]) {
            dfs_rev(next, idx);
        }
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
        adj_rev[B].push_back(A);
    }
    for(int i = 1; i <= V; i++) {
        if(!visited[i]) {
            dfs(i); // 방문하지 않은 정점에 대해 순방향 dfs, 스택에 추가
        }
    }
    memset(visited, 0, sizeof(visited)); // 한 번더 dfs 하기 위해 visited 초기화
    while(!s.empty()) { // 스택이 빌 때까지
        int cur = s.top();
        s.pop();
        if(visited[cur]) {
            continue;
        }
        scc_list.resize(scc_list.size() + 1);
        dfs_rev(cur, scc_list.size() - 1);
    }
    for(vector<int> &scc : scc_list) {
        sort(scc.begin(), scc.end());
    }
    sort(scc_list.begin(), scc_list.end());
    cout << scc_list.size() << '\n';
    for(vector<int> &scc : scc_list) {
        for(int node : scc) {
            cout << node << ' ';
        }
        cout << "-1\n";
    }
    return 0;
}