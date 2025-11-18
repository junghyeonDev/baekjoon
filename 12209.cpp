// https://www.acmicpc.net/problem/12200
// Super 2048 (Large)
// 구현, 시뮬레이션
// 2048 게임 구현 문제, 12208번 문제와 동일 코드

#include <iostream>
#include <string>
#include <map>
#include <memory.h>
using namespace std;
int T, N, board[21][21], merged[21][21];
string op;
map<string,int> md = {{"down", 0}, {"right", 1}, {"up", 2}, {"left", 3}};
int from[4], to[4], dd[4];
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, -1, 0, 1};

void move(int x, int y, int d) {
	while(true) {
		int nx = x + dx[d], ny = y + dy[d];
		if(nx <= 0 || nx > N || ny <= 0 || ny > N) break;
		if(board[nx][ny]) {
			if(board[nx][ny] == board[x][y] && !merged[nx][ny]) {
				board[x][y] = 0;
				board[nx][ny] *= 2;
				merged[nx][ny] = 1;
			}
			break;
		}
		board[nx][ny] = board[x][y], board[x][y] = 0;
		x = nx, y = ny;
	}
}

void solve(string direction) {
	memset(merged, 0, sizeof(merged));
	from[0] = from[1] = N; from[2] = from[3] = 1;
	to[0] = to[1] = 0; to[2] = to[3] = N + 1;
	dd[0] = dd[1] = -1; dd[2] = dd[3] = 1;
	int d = md[direction], rd = (d + 2) % 4;
	for(int i = from[d]; i != to[d]; i += dd[d]) {
		for(int j = 1; j <= N; j++) {
			if(d % 2 && board[j][i]) move(j, i, rd);
			if(!(d % 2) && board[i][j]) move(i, j, rd);
		}
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> T;
	for(int t = 1; t <= T; t++) {
		cin >> N >> op;
		for(int i = 1; i <= N; i++)
			for(int j = 1; j <= N; j++)
				cin >> board[i][j];
		solve(op);
		cout << "Case #" << t << ':' << '\n';
		for(int i = 1; i <= N; i++) {
			for(int j = 1; j <= N; j++)
				cout << board[i][j] << ' ';
			cout << '\n';
		}
	}
    return 0;
}