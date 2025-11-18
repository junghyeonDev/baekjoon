// https://www.acmicpc.net/problem/16724
// 피리 부는 사나이
// 그래프 탐색, dfs, 분리 집합

#include <iostream>
#define IN_PROGRESS 1
#define VISITED 2
using namespace std;
int disjoint, N, M;
int map[1000][1000], visited[1000][1000];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void dfs(int x, int y) {
    visited[x][y] = IN_PROGRESS;
    int d = map[x][y];
    int nx = x + dx[d];
    int ny = y + dy[d];
    if(nx < 0 || nx >= N || ny < 0 || ny >= M) {
        return;
    }
    if(visited[nx][ny]) {
        if(visited[nx][ny] == IN_PROGRESS) {
            disjoint++;
        }
        visited[x][y] = VISITED;
        return;
    }
    dfs(nx, ny);
    visited[x][y] = VISITED;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            int d;
            char c;
            cin >> c;
            switch (c) {
            case 'U': d = 0; break;
            case 'D': d = 1; break;
            case 'L': d = 2; break;
            case 'R': d = 3; break;
            }
            map[i][j] = d;
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(!visited[i][j]) {
                dfs(i, j);
            }
        }
    }
    cout << disjoint;
    return 0;
}