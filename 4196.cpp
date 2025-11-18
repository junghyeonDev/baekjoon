// https://www.acmicpc.net/problem/4196
// 도미노
// 강한 연결 요소, 위상 정렬, 방향 비순환 그래프
// Tarjan SCC 이후 in_degree == 0 인 SCC 의 수를 출력

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <stack>
#include <vector>
#define MAX 100001
using namespace std;
// SCC 변수
int T, N, M;
int id; // id : 각 정점의 방문 순서
int visited[MAX]; // 방문 순서대로 고유한 id 부요
bool finished[MAX]; // 각 정점이 SCC 에 포함되었는지
stack<int> s;
vector<vector<int>> adj, scc_list;
// 위상 정렬 변수
int scc_idx[MAX]; // SCC 처리 후 각 정점이 포함된 SCC 의 idx
int zero_in_degree, in_degree[MAX];

int dfs(int node) {
    visited[node] = ++id;
    s.push(node);

    int parent = visited[node];
    for(int next : adj[node]) {
        if(!visited[next]) {
            parent = min(parent, dfs(next));
        } else if(!finished[next]) {
            parent = min(parent, visited[next]);
        }
    }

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
        scc_list.push_back(scc);
    }
    return parent;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        // init
        id = zero_in_degree = 0;
        memset(visited, 0, sizeof(visited));
        memset(finished, false, sizeof(finished));
        while(!s.empty()) { s.pop(); }
        adj.clear();
        scc_list.clear();
        memset(scc_idx, -1, sizeof(scc_idx));
        memset(in_degree, 0, sizeof(in_degree));

        // input
        cin >> N >> M;
        adj.assign(N + 1, {});
        for(int i = 0; i < M; i++) {
            int A, B;
            cin >> A >> B;
            adj[A].push_back(B);
        }

        // dfs 탐색
        for(int i = 1; i <= N; i++) {
            if(!visited[i]) {
                dfs(i);
            }
        }

        // 위상 정렬
        for(int i = 0; i < scc_list.size(); i++) {
            for(int node : scc_list[i]) {
                scc_idx[node] = i;
            }
        }
        for(int i = 1; i <= N; i++) {
            for(int j : adj[i]) {
                if(scc_idx[i] != scc_idx[j]) { // i, j 가 서로 다른 SCC 일 때
                    in_degree[scc_idx[j]]++; // j 가 속한 SCC 의 in_degree 증가
                }
            }
        }
        for(int i = 0; i < scc_list.size(); i++) {
            if(in_degree[i] == 0) {
                zero_in_degree++;
            }
        }
        cout << zero_in_degree << '\n';
    }
    return 0;
}