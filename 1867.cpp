// https://www.acmicpc.net/problem/1867
// 돌멩이 제거
// 이분 매칭, 쾨닉(쾨니그)의 정리, Minimum Vertex Cover
// Vertex Cover : 아래의 조건을 만족하는 그래프 정점의 부분집합
//  - 각 간선의 양 끝 정점 중 하나 이상이 Vertex Cover 에 포함되어야 한다.
// Minimum Vertex Cover(최소 정점 커버) : 크기가 가장 작은 Vertex Cover
// Bipartite Graph(이분 그래프) : 모든 정점에 대해 인접한 정점을 서로 다른 색으로 칠할 수 있는 그래프
// Kőnig's theorem : Bipartite Graph 에서 Minimum Vertex Cover 의 크기는 Maximum Matching 과 같다.

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, K;
int visited[501], match[501]; // col 에 대한 visited, match
vector<int> adj[501]; // adj[row] = { col... }

bool dfs(int row) {
    for(int col : adj[row]) {
        if(visited[col]) {
            continue;
        }
        visited[col] = 1;
        if(!match[col] || dfs(match[col])) {
            match[col] = row;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match));
    for(int row = 1; row <= N; row++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(row)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 0; i < K; i++) {
        int r, c;
        cin >> r >> c;
        adj[r].push_back(c);
    }
    cout << bipartite_matching();
    return 0;
}