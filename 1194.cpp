// https://www.acmicpc.net/problem/1194
// 달이 차오른다, 가자.
// bfs, 비트마스킹

#include <iostream>
#include <algorithm>
#include <cctype>
#include <queue>
#include <tuple>
using namespace std;
int N, M, start_x, start_y, visited[50][50][1 << 6];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[50][50];

int bfs() {
	queue<tuple<int,int,int,int>> q;
	visited[start_x][start_y][0] = 1;
	q.push({start_x, start_y, 0, 0});
	while(!q.empty()) {
		int x, y, key, dist;
		tie(x, y, key, dist) = q.front(); q.pop();
		for(int i = 0; i < 4; i++) {
			int nx = x + dx[i], ny = y + dy[i], nkey = key;
			if(nx < 0 || nx >= N || ny < 0 || ny >= M || map[nx][ny] == '#')
				continue;
			if(map[nx][ny] == '1')
				return dist + 1;
			if(islower(map[nx][ny]))
				nkey |= (1 << (map[nx][ny] - 'a'));
			if(visited[nx][ny][nkey] || isupper(map[nx][ny]) && !(key & (1 << (map[nx][ny] - 'A'))))
				continue;
			visited[nx][ny][nkey] = 1;
			q.push({nx, ny, nkey, dist + 1});
		}
	}
	return -1;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N >> M;
	for(int i = 0; i < N; i++) for(int j = 0; j < M; j++) {
		cin >> map[i][j];
		if(map[i][j] == '0')
			start_x = i, start_y = j;
	}
	cout << bfs();
	return 0;
} 