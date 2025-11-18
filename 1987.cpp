// https://www.acmicpc.net/problem/1987
// 알파벳
// 백트래킹, dfs

#include <iostream>
#include <string>
using namespace std;
int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};
int R, C, result = 1;
string map[20];
bool visited_alphabet['Z' - 'A'];

void dfs(int x, int y, int depth) {
    for(int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if(nx < 0 || nx >= R || ny < 0 || ny >= C || visited_alphabet[map[nx][ny] - 'A']) {
            continue;
        }
        visited_alphabet[map[nx][ny] - 'A'] = true;
        // printf("(%d,%d) -> (%d,%d), depth : %d\n", x, y, nx, ny, depth + 1);
        if(depth + 1 > result) {
            result = depth + 1;
            
        }
        dfs(nx, ny, depth + 1);
        visited_alphabet[map[nx][ny] - 'A'] = false;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> R >> C;
    for(int i = 0; i < R; i++) {
        cin >> map[i];
    }

    visited_alphabet[map[0][0] - 'A'] = true;
    dfs(0, 0, 1);
    cout << result;
    return 0;
}