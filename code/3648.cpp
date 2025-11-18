// https://www.acmicpc.net/problem/3648
// 아이돌
// 강한 연결 요소, 2-sat

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <stack>
#include <vector>
#define MAX 1001
#define NODE (2 * MAX)
using namespace std;
int N, M, id = 0;
int visited[NODE], finished[NODE], scc_idx[NODE];
stack<int> s;
vector<vector<int>> adj, scc_list;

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
        sort(scc.begin(), scc.end());
        scc_list.push_back(scc);
    }
    return parent;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    while(cin >> N >> M) {
        id = 0;
        memset(visited, 0, sizeof(visited));
        memset(finished, 0, sizeof(finished));
        memset(scc_idx, 0, sizeof(scc_idx));
        adj.assign(2 * N + 2, {});
        scc_list.clear();
        for(int i = 0, a, b; i < M; i++) { // a,b 둘 중 최소 하나에는 영향
            cin >> a >> b;
            adj[index_not(a)].push_back(index(b));
            adj[index_not(b)].push_back(index(a));
        }
        adj[index_not(1)].push_back(index(1)); // 가상의 심사위원이 1, 1 로 투표했다고 생각, 1 은 무조건 합격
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
        bool result = true;
        for(int i = 1; i <= N && result; i++) {
            if(scc_idx[index(i)] == scc_idx[index_not(i)]) {
                result = false;
                break;
            }
        }
        cout << (result ? "yes" : "no") << '\n';
    }
    return 0;
}