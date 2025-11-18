// https://www.acmicpc.net/problem/9466
// 텀 프로젝트
// dfs
// dfs 를 진행하며 cycle 이 존재하는지 파악
// visited 를 enum 의 4 가지 경우로 나누어 처리하였음

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;

enum Visit {
    NOT_VISITED,
    IN_PROGRESS, // in dfs, still calculating
    IN_CYCLE,
    OUT_OF_CYCLE
};

int T, N, no_group, adj[100001], visited[100001];

void dfs(int node) {
    int next = adj[node];
    switch (visited[next]) {
    case NOT_VISITED:
        visited[node] = IN_PROGRESS;
        dfs(next);
        if(visited[node] == IN_PROGRESS) { // next 에 대해 dfs 했음에도 현재 노드는 아직 IN_PROGRESS => 현재 노드는 OUT_OF_CYCLE
            visited[node] = OUT_OF_CYCLE;
            no_group++;
        }
        break;
    case IN_PROGRESS: { // cycle detected
        int cur = next;
        while(cur != node) {
            visited[cur] = IN_CYCLE;
            cur = adj[cur];
        }
        visited[node] = IN_CYCLE;
        break;
    }
    default: // IN_CYCLE, OUT_OF_CYCLE
        visited[node] = OUT_OF_CYCLE;
        no_group++;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        memset(visited, 0, sizeof(visited));
        no_group = 0;
        cin >> N;
        for(int i = 1; i <= N; i++) {
            cin >> adj[i];
        }
        for(int i = 1; i <= N; i++) {
            if(!visited[i]) {
                dfs(i);
            }
        }
        cout << no_group << '\n';
    }
    return 0;
}