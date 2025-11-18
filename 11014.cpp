// https://www.acmicpc.net/problem/11014
// 컨닝 2
// 이분 매칭, 쾨닉(쾨니그)의 정리
// 홀수 열과 짝수 열에 대해 하나의 그룹에서 시작한 간선은 다른 그룹으로 이어짐
//  -> 이분 매칭, minimum vertex cover

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int T, N, M, seat;
int dx[6] = {-1, -1, 0, 0, 1, 1};
int dy[6] = {-1, 1, -1, 1, -1, 1};
int visited[6400], match[6400];
char map[80][80];
vector<vector<int>> adj;

int to_index(int x, int y) {
    return x * M + y;
}

bool dfs(int cur) {
    for(int next : adj[cur]) {
        if(visited[next]) {
            continue;
        }
        visited[next] = 1;
        if(match[next] == -1 || dfs(match[next])) {
            match[next] = cur;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    memset(match, -1, sizeof(match));
    int matched = 0;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j += 2) {
            memset(visited, 0, sizeof(visited));
            if(dfs(to_index(i, j))) {
                matched++;
            }
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        seat = 0;
        int cnt = 0;
        cin >> N >> M;
        adj.assign(N * M, {});
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                cin >> map[i][j];
            }
        }
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                if(map[i][j] == 'x') {
                    continue;
                }
                seat++;
                for(int k = 0; k < 6; k++) {
                    int x = i + dx[k];
                    int y = j + dy[k];
                    if(x < 0 || x >= N || y < 0 || y >= M || map[x][y] == 'x') {
                        continue;
                    }
                    cnt++;
                    adj[to_index(i, j)].push_back(to_index(x, y)); // {i,j} -> {x,y}
                }
            }
        }
        cout << seat - bipartite_matching() << '\n';
    }
    return 0;
}