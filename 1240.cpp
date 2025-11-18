// https://www.acmicpc.net/problem/1240
// 노드사이의 거리
// bfs
// 노드가 N 개인 트리에서 bfs or dfs M 번

#include <iostream>
#include <tuple>
#include <vector>
#include <queue>
#include <memory.h>
using namespace std;
int N, M;
int visited[1001];
vector<pair<int,int>> adj[1001];

int bfs(int A, int B) {
    memset(visited, 0, sizeof(visited));
    queue<pair<int,int>> q;
    visited[A] = 1;
    q.push({A, 0});
    while(!q.empty()) {
        int cur, dist;
        tie(cur, dist) = q.front();
        q.pop();
        if(cur == B) {
            return dist;
        }
        for(auto &p : adj[cur]) {
            if(!visited[p.first]) {
                visited[p.first] = 1;
                q.push({p.first, dist + p.second});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N - 1; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }
    for(int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        cout << bfs(A, B) << '\n';
    }
    return 0;
}