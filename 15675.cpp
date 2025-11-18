// https://www.acmicpc.net/problem/15675
// 괴도 강산
// 강한 연결 요소, 2-sat

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <stack>
#include <vector>
#define MAX 1000
#define NODE ((MAX + MAX) * 2)
#define ROW 0
#define COL 1
using namespace std;
int N, M;
char map[1001][1001];
int id = 0, visited[NODE], finished[NODE], scc_idx[NODE];
stack<int> s;
vector<int> adj[NODE];
vector<vector<int>> scc_list;

int index(int n, int type, bool used) {
    int idx = n + (type == COL ? N : 0);
    return idx * 2 + (used ? 0 : 1);
}

int dfs(int node) {
    visited[node] = ++id;
    s.push(node);

    int min_order = visited[node];
    for(int next : adj[node]) {
        if(!visited[next]) {
            min_order = min(min_order, dfs(next));
        } else if(!finished[next]) {
            min_order = min(min_order, visited[next]);
        }
    }

    if(min_order == visited[node]) {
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
    return min_order;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
            if(map[i][j] == '*') { // 보석
                adj[index(i, ROW, true)].push_back(index(j, COL, false)); // row i 사용 -> col j 사용x
                adj[index(j, COL, true)].push_back(index(i, ROW, false)); // col j 사용 -> row i 사용x
                adj[index(i, ROW, false)].push_back(index(j, COL, true)); // row i 사용x -> col j 사용
                adj[index(j, COL, false)].push_back(index(i, ROW, true)); // col j 사용x -> row i 사용
            } else if(map[i][j] == '#') { // 위치 추적기
                adj[index(i, ROW, true)].push_back(index(j, COL, true)); // row i 사용 -> col j 사용
                adj[index(j, COL, true)].push_back(index(i, ROW, true)); // col j 사용 -> row i 사용
                adj[index(i, ROW, false)].push_back(index(j, COL, false)); // row i 사용x -> col j 사용x
                adj[index(j, COL, false)].push_back(index(i, ROW, false)); // col j 사용x -> row i 사용x
            }
        }
    }
    for(int i = 0; i < 2 * (N + M); i++) {
        if(!visited[i]) {
            dfs(i);
        }
    }
    for(int i = 0; i < scc_list.size(); i++) {
        for(int node : scc_list[i]) {
            scc_idx[node] = i;
        }
    }
    for(int i = 0; i < N + M; i++) {
        if(scc_idx[2 * i] == scc_idx[2 * i + 1]) {
            cout << 0;
            return 0;
        }
    }
    cout << 1;
    return 0;
}