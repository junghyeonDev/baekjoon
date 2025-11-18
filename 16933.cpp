// https://www.acmicpc.net/problem/16933
// 벽 부수고 이동하기 3
// bfs
// 낮 벽  부숨
// 낮 벽x 이동
// 밤 벽  기다림
// 밤 벽x 이동

#include <iostream>
#include <queue>
#include <tuple>
using namespace std;
int N, M, K, start_x = 0, start_y = 0, result = -1;
int map[1000][1000], visited[2][11][1000][1000]; // [낮][부순 벽][x][y]
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void bfs() {
	if(N == 1 && M == 1) {
		result = 1;
		return;
	}
	visited[1][0][start_x][start_y] = 1; // 시작 시(낮) 부순 벽은 0 개
	queue<tuple<int,int,int,bool>> q;
	q.push({start_x, start_y, 0, true});
	while(!q.empty()) {
		int x, y, wall, distance;
        bool daytime;
		tie(x, y, wall, daytime) = q.front();
		q.pop();
		distance = visited[daytime][wall][x][y];
		for(int i = 0; i < 4; i++) {
			int nx = x + dx[i];
			int ny = y + dy[i];
			int nwall = wall;
            bool ndaytime = !daytime;
			if(nx < 0 || nx >= N || ny < 0 || ny >= M) { // 인덱스 범위 체크
				continue;
			}
			if(map[nx][ny]) { // 벽인 경우
                if(daytime) { // 낮이면 부숨
				    nwall++;
                } else { // 밤이면 현재 위치에서 기다림
                    nx = x;
                    ny = y;
                }
			}
			if(nwall > K || visited[ndaytime][nwall][nx][ny]) { // 더 이상 벽을 부술 수 없거나 이미 방문한 경우
				continue;
			}
			if(nx == N - 1 && ny == M - 1) { // 도착
				result = distance + 1;
				return;
			}
			visited[ndaytime][nwall][nx][ny] = distance + 1;
			q.push({nx, ny, nwall, ndaytime});
		}
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N >> M >> K;
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < M; j++) {
			char c;
			cin >> c;
			map[i][j] = (c == '1'); // 0 : 이동가능, 1 : 벽(이동불가능)
		}
	}
	bfs();
	cout << result;
    return 0;
}