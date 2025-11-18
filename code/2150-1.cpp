// https://www.acmicpc.net/problem/2150
// Strongly Connected Component
// 강한 연결 요소
// SCC(Strongly Connected Component, 강한 연결 요소)
//  -  방향 그래프에서 서로 다른 두 정점 u, v 에 대해 경로 u->v 와 v->u 가 모두 존재하는 정점들의 집합
//  - SCC 에 포함된 모든 정점들은 서로 항상 도달 가능하다.
//    위 성질로 인해 cycle 보다 더 포괄적인 개념으로 생각할 수 있다.
//     ex) A <=> B <=> C
//  - 서로 다른 SCC 의 두 정점 간에는 cycle 이 존재하지 않는다.
//    따라서 SCC 를 하나의 정점으로 생각했을 때 위상 정렬이 가능하다.
//    아래의 두 가지 알고리즘 모두 위상 정렬과 밀접한 연관이 있다.
//  - DFS 기반의 두 가지 선형 탐색 알고리즘 존재 : 타잔(Tarjan)의 알고리즘, 코사라주(Kosaraju)의 알고리즘
//     - Tarjan's Algorithm : O(V+E), 한 번의 dfs 과정에서 스택의 활용한다.
//       상대적으로 구현이 어렵지만 활용도가 높다.
//        ex) 타잔 알고리즘의 구현 과정은 단절점, 단절선 알고리즘의 구현에도 활용된다.
//       타잔 알고리즘에서 새로운 SCC(아래 코드에서 scc) 가 형성되는 시점은 dfs 의 종료 직전이다.
//       이 순서는 각 SCC 를 하나의 정점으로 고려했을 때 위상 정렬의 역순과 동일하다.
//     - Kosaraju's Algorithm : O(V+E), (순방향 dfs, 스택 삽입) + (역방향 dfs, 스택 제거)
//       방향 그래프와 역방향 그래프의 SCC 구성이 동일하다는 점을 이용한다.
// 아래 코드는 타잔(Tarjan)의 알고리즘을 활용한 코드이다.

#include <iostream>
#include <algorithm>
#include <stack>
#include <vector>
#define MAX 10001
using namespace std;
int V, E, id = 0; // id : 각 정점의 방문 순서
int visited[MAX]; // 방문 순서대로 고유한 id 부여
bool finished[MAX]; // 각 정점이 SCC 에 포함되었는지
stack<int> s;
vector<int> adj[MAX];
vector<vector<int>> scc_list; // Strongly Connected Component

// node 정점에서 방문 가능한 정점 중 가장 먼저 방문했던 정점의 id(방문 순서) 를 반환
// 이때 각 정점의 번호와 방문 순서는 무관하므로 혼동 주의(참고)
int dfs(int node) {
    // 필요한 초기값 부여
    visited[node] = ++id;
    s.push(node);

    // 인접 정점에 대해 탐색
    int parent = visited[node]; // 탐색 전 가장 빠른 방문 가능 정점은 자기 자신
    for(int next : adj[node]) {
        if(!visited[next]) { // 미방문 정점 -> dfs
            parent = min(parent, dfs(next));
        } else if(!finished[next]) { // 이미 방문했으나 SCC 에 포함되지 않은 정점 -> cycle -> SCC 처리
            parent = min(parent, visited[next]);
        }
    }

    // 탐색 결과가 자기 자신이라면 SCC 발견
    // 스택에서 node 가 나올 때까지 SCC 처리(node 자기 자신 포함)
    if(parent == visited[node]) {
        vector<int> scc;
        while(true) {
            int node_scc = s.top();
            s.pop();
            scc.push_back(node_scc);
            finished[node_scc] = true;
            if(node_scc == node) {
                break;
            }
        }
        sort(scc.begin(), scc.end());
        scc_list.push_back(scc);
    }
    return parent;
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
    }
    for(int i = 1; i <= V; i++) {
        if(!visited[i]) {
            dfs(i);
        }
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