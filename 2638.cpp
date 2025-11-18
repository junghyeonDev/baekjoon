// https://www.acmicpc.net/problem/2638
// 치즈
// 그래프, dfs, bfs, 시뮬레이션
// 모눈종이의 맨 가장자리에는 치즈가 놓이지 않는 것으로 가정 -> 가장자리에서 dfs or bfs

#include <iostream>
#include <memory.h>
using namespace std;
int N, M, result, cheeze;
int map[101][101];
int visited[101][101];
int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};

void dfs(int x, int y) {
    visited[x][y] = 1;
    for(int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if(nx < 1 || nx > N || ny < 1 || ny > M) {
            continue;
        }
        if(map[nx][ny]) {
            map[nx][ny]++;
        } else if(!visited[nx][ny]) {
            dfs(nx, ny);
        }
    }
}

void melt() {
    memset(visited, 0, sizeof(visited));
    dfs(1, 1);
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            if(map[i][j] >= 3) {
                map[i][j] = 0;
                cheeze--;
            } else if(map[i][j] > 0) {
                map[i][j] = 1;
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            cin >> map[i][j];
            if(map[i][j]) {
                cheeze++;
            }
        }
    }

    while(cheeze != 0) {
        melt();
        result++;
    }
    cout << result;
    return 0;
}