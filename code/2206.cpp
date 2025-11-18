// https://www.acmicpc.net/problem/2206
// 벽 부수고 이동하기
// 너비 우선 탐색
// (1,1) -> (N,M)으로 이동하며 1번 벽을 부수고 이동가능할 때 최단거리
// (1,1)에서 BFS, (N,M)에서 BFS 후 각 벽에 대해 통과한다고 가정 시 벽에 인접 한 두 점
// (1,1) -> 점1 -> 벽 -> 점2 -> (N,M)의 최솟값 출력, 불가능 시 -1

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#define MAX(x,y) (((x)>(y))?(x):(y))
#define MIN(x,y) (((x)<(y))?(x):(y))
#define INF 1000000000
using namespace std;
int N, M, result = INF;
int map[1000][1000];
vector<pair<int,int>> walls;
int visited[1000][1000][2]; // [0] : (1,1)->(N,M), [1] : (N,M) -> (1,1)
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void bfs(int x_start, int y_start, int type) {
    queue<pair<int,int>> q;
    q.push({x_start, y_start});
    visited[x_start][y_start][type] = 1;
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int x = p.first;
        int y = p.second;
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M) {
                continue;
            }
            if(!visited[nx][ny][type] && !map[nx][ny]) {
                q.push({nx, ny});
                visited[nx][ny][type] = visited[x][y][type] + 1;
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            char c;
            cin >> c;
            if(c == '0') {
                map[i][j] = 0;
            } else {
                map[i][j] = 1;
                walls.push_back({i, j});
            }
        }
    }
    bfs(0, 0, 0); // (1,1) -> (N,M)
    if(visited[N - 1][M - 1][0] != 0) {
        result = visited[N - 1][M - 1][0];
    }
    bfs(N - 1, M - 1, 1); // (N,M) -> (1,1)
    
    for(pair<int,int> wall : walls) {
        int x = wall.first;
        int y = wall.second;
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M || !visited[nx][ny][0]) {
                continue;
            }
            for(int j = 0; j < 4; j++) {
                if(j == i) continue;
                int mx = x + dx[j];
                int my = y + dy[j];
                if(mx < 0 || mx >= N || my < 0 || my >= M || !visited[mx][my][1]) {
                    continue;
                }
                result = MIN(result, visited[nx][ny][0] + 1 + visited[mx][my][1]);
            }
        }
    }
    if(result == INF) {
        result = -1;
    }
    cout << result;
    return 0;
}