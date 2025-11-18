// https://www.acmicpc.net/problem/16930
// 달리기
// bfs
// if vistied[nx][ny] && visited[nx][ny] <= visited[x][y] 인 경우 해당 방향으로의 추가 탐색은 중단
// visited[nx][ny] 에 visited[x][y] + 1 의 값이 들어갈 것이므로 이미 더 빠른 경로가 존재하면 추가 탐색이 불 필요하다.
// 이 조건이 없으면 시간초과가 발생한다.

#include <iostream>
#include <queue>
using namespace std;
int N, M, K, visited[1001][1001];
int start_x, start_y, end_x, end_y;
char map[1001][1001];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void bfs() {
    queue<pair<int,int>> q;
    q.push({start_x, start_y});
    visited[start_x][start_y] = 1;
    if(start_x == end_x && start_y == end_y) {
        return;
    }
    while(!q.empty()) {
        auto &[x, y] = q.front();
        q.pop();
        for(int d = 0; d < 4; d++) {
            for(int k = 1; k <= K; k++) {
                int nx = x + k * dx[d];
                int ny = y + k * dy[d];
                if(nx <= 0 || nx > N || ny <= 0 || ny > M || map[nx][ny] == '#') {
                    break;
                }
                if(!visited[nx][ny]) {
                    visited[nx][ny] = visited[x][y] + 1;
                    if(nx == end_x && ny == end_y) { // 없으면 segfault
                        return;
                    }
                    q.push({nx, ny});
                } else if(visited[nx][ny] <= visited[x][y]) { // 없으면 시간초과
                    break;
                }
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M >> K;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            cin >> map[i][j];
        }
    }
    cin >> start_x >> start_y >> end_x >> end_y;
    bfs();
    cout << visited[end_x][end_y] - 1;
    return 0;
}