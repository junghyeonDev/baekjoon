// https://www.acmicpc.net/problem/1189
// 컴백홈
// 백트래킹

#include <iostream>
using namespace std;
int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};
int R, C, K, result, map[5][5], visited[5][5];

void backtracking(int r, int c, int depth) {
    if(r == 0 && c == C - 1 && depth == K) {
        result++;
    }
    for(int i = 0; i < 4; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if(nr < 0 || nr >= R || nc < 0 || nc >= C || map[nr][nc] || visited[nr][nc]) {
            continue;
        }
        visited[nr][nc] = 1;
        backtracking(nr, nc, depth + 1);
        visited[nr][nc] = 0;
    }
}

int main() {
    cin >> R >> C >> K;
    for(int i = 0; i < R; i++) {
        for(int j = 0; j < C; j++) {
            char c;
            cin >> c;
            map[i][j] = c == 'T'; // 'T' -> 1, '.' -> 0
        }
    }
    visited[R - 1][0] = 1;
    backtracking(R - 1, 0, 1);
    cout << result;
    return 0;
}