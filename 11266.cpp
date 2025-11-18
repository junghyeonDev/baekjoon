// https://www.acmicpc.net/problem/11266
// 단절점
// 단절점과 단절선
// 단절점(Articulation Point, Cur Vertex) : 무방향 그래프에 대해 제거했을 때 connected component 의 수가 증가하는 정점
// 단절점이기 위한 조건 : 단절점의 두 이웃 정점 간에 단절점을 지나지 않는 우회 경로 존재x
// DFS Spanning Tree(DFS 스패닝 트리) : DFS 를 이용해 일반적인 그래프를 트리의 형태로 표현한 것
//  - 중복 방문을 허용하지 않는 DFS 에서 사용된 V - 1 개의 간선으로 이루어진 Spanning Tree
// dfs 과정에서
//  - 루트 노드인 경우 : 자식 노드가 2개 이상이면 단절점
//  - 아닌 경우 : 아직 방문하지 않은 인접 정점에서 현재 정점보다 빠른 정점으로의 경로가 존재하지 않으면 단절점

#include <iostream>
#include <algorithm>
#include <set>
#include <vector>
using namespace std;
int V, E, order = 0, visited[10001];
vector<int> adj[10001];
set<int> articulation_point;

int dfs(int node, int parent) {
    visited[node] = ++order;
    // printf("visit %d order %d\n", node, order);
    int min_order = order, child = 0;
    for(int next : adj[node]) {
        if(!visited[next]) {
            // printf("used edge : %d-%d\n", node, next);
            int next_order = dfs(next, node);
            if(node != parent && next_order >= visited[node]) {
                articulation_point.insert(node);
            }
            min_order = min(min_order, next_order);
            child++;
        } else {
            min_order = min(min_order, visited[next]);
        }
    }
    if(node == parent && child > 1) {
        articulation_point.insert(node);
    }
    // printf("node : %d, min_order : %d\n", node, min_order);
    return min_order;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> V >> E;
    for(int i = 0, A, B; i < E; i++) {
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    for(int i = 1; i <= V; i++) {
        if(!visited[i]) {
            dfs(i, i);
        }
    }
    cout << articulation_point.size() << '\n';
    for(int node : articulation_point) {
        cout << node << ' ';
    }
	return 0;
}