// https://www.acmicpc.net/problem/1739
// 도로 정비하기
// 강한 연결 요소, 2-sat
// (a,b) -> (c,d) 사이 네 경로를 각각 1,2,3,4 라 할 때
// (1 and 2) or (3 and 4) <=> (1 or 3) and (1 or 4) and (2 or 3) and (2 or 4) 로 변형
// 혹은 (not 1 or not 2) -> (3 and 4), (not 3 or not 4) -> (1 and 2)

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <stack>
#include <vector>
#define MAX 1000
#define NODE (MAX * 4)
#define ROW 0
#define COL 1
using namespace std;
int T, N, M, K, id;
stack<int> s;
vector<int> visited, finished, scc_idx;
vector<vector<int>> adj, scc_list;

int index(int n, int type, bool direction) {
    int idx = n - 1 + (type == COL ? N : 0);
    return 2 * idx + (direction ? 0 : 1);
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

    cin >> T;
    for(int t = 0; t < T; t++) {
        id = 0;
        visited.assign(NODE, 0);
        finished.assign(NODE, 0);
        scc_idx.assign(NODE, 0);
        adj.assign(NODE, {});
        scc_list.clear();
        cin >> N >> M >> K;
        for(int i = 0, a, b, c, d; i < K; i++) {
            cin >> a >> b >> c >> d;
            if(a == c && b == d) {
                continue;
            }
            bool horizontal = (b < d), vertical = (a < c);
            if(a == c) {
                adj[index(a, ROW, !horizontal)].push_back(index(a, ROW, horizontal)); // b -> d 확정
                continue;
            }
            if(b == d) {
                adj[index(b, COL, !vertical)].push_back(index(b, COL, vertical)); // a -> c 확정
                continue;
            }
            adj[index(a, ROW, !horizontal)].push_back(index(b, COL, vertical)); // not 1 -> 3
            adj[index(a, ROW, !horizontal)].push_back(index(c, ROW, horizontal)); // not 1 -> 4
            adj[index(d, COL, !vertical)].push_back(index(b, COL, vertical)); // not 2 -> 3
            adj[index(d, COL, !vertical)].push_back(index(c, ROW, horizontal)); // not 2 -> 4
            adj[index(b, COL, !vertical)].push_back(index(a, ROW, horizontal)); // not 3 -> 1
            adj[index(b, COL, !vertical)].push_back(index(d, COL, vertical)); // not 3 -> 2
            adj[index(c, ROW, !horizontal)].push_back(index(a, ROW, horizontal)); // not 3 -> 1
            adj[index(c, ROW, !horizontal)].push_back(index(d, COL, vertical)); // not 3 -> 2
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
        bool done = false;
        for(int i = 0; i < N + M; i++) {
            if(scc_idx[2 * i] == scc_idx[2 * i + 1]) {
                cout << "No\n";
                done = true;
                break;
            }
        }
        if(!done) {
            cout << "Yes\n";
        }
    }
    return 0;
}