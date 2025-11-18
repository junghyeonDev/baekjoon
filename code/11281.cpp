// https://www.acmicpc.net/problem/11281
// 2-SAT - 4
// 강한 연결 요소, 2-sat
// 두 SCC 집합 P, Q 에 대해 P -> Q 이라 할 때
//  - P = false 이면, Q 의 값은 무관
//  - P = true 이면, Q 역시 true
// 따라서 SCC 단위의 위상 순서에 따라 먼저 방문하는 노드를 false 로 설정
// 만약 !x3 노드를 먼저 방문했다면 !x3 = false 이므로 x3 = true
// 위상 순서를 위해 타잔 알고리즘 사용

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <stack>
#include <vector>
#define MAX_N 10001
#define NODE (2 * MAX_N)
using namespace std;
int N, M, id = 0;
int visited[NODE], scc_idx[NODE], value[MAX_N];
bool finished[NODE];
stack<int> s;
vector<int> adj[NODE];
vector<vector<int>> scc_list;

int index(int n) {
    if(n < 0) return (-n) * 2 + 1;
    return n * 2;
}

int index_not(int n) {
    if(n < 0) return (-n) * 2;
    return n * 2 + 1;
}

int dfs(int node) {
    visited[node] = ++id;
    s.push(node);

    int parent = visited[node]; // 방문 가능한 정점 중 dfs 방문 순서가 가장 빠른 정점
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
        sort(scc.begin(), scc.end());
        scc_list.push_back(scc);
    }
    return parent;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0, x, y; i < M; i++) {
        cin >> x >> y;
        adj[index_not(x)].push_back(index(y)); // not x -> y
        adj[index_not(y)].push_back(index(x)); // not y -> x
    }
    for(int i = 2; i <= 2 * N + 1; i++) {
        if(!visited[i]) {
            dfs(i);
        }
    }
    for(int i = 0; i < scc_list.size(); i++) {
        for(int node : scc_list[i]) {
            scc_idx[node] = i;
        }
    }
    for(int i = 1; i <= N; i++) {
        if(scc_idx[index(i)] == scc_idx[index_not(i)]) {
            cout << 0;
            return 0;
        }
    }
    cout << 1 << '\n';
    memset(value, -1, sizeof(value));
    for(auto it = scc_list.rbegin(); it != scc_list.rend(); it++) {
        vector<int> &scc = *it;
        for(int node : scc) {
            if(value[node / 2] == -1) {
                value[node / 2] = (node % 2);
            }
        }
    }
    for(int i = 1; i <= N; i++) {
        cout << value[i] << ' ';
    }
    return 0;
}