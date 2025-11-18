// https://www.acmicpc.net/problem/4991
// 로봇 청소기
// bfs, 브루트포스, 비트마스킹
// 더러운 칸의 수가 최대 10개이므로 로봇 청소기의 초기 위치를 포함하여 최대 11개 좌표에 대해
// 서로 간의 최단 거리를 계산하고 비트마스킹 및 dfs 로 브루트포스

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <queue>
#include <vector>
#define INF 1e9
using namespace std;
int N, M, dist[10][10], visited[20][20], res;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[20][20];
pair<int,int> robot;
vector<pair<int,int>> coor;

void bfs(int idx1, int idx2) {
    memset(visited, 0, sizeof(visited));
    int x1 = coor[idx1].first, y1 = coor[idx1].second;
    int x2 = coor[idx2].first, y2 = coor[idx2].second;
    queue<pair<int,int>> q;
    q.push({x1, y1});
    visited[x1][y1] = 1;
    while(!q.empty()) {
        int x = q.front().first, y = q.front().second; q.pop();
        if(x == x2 && y == y2) break;
        for(int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M || visited[nx][ny] || map[nx][ny] == 'x') continue;
            q.push({nx, ny});
            visited[nx][ny] = visited[x][y] + 1;
        }
    }
    dist[idx1][idx2] = dist[idx2][idx1] = visited[x2][y2] - 1;
}

void dfs(int idx, int bit, int cnt, int total) {
    if(cnt == coor.size()) {
        res = min(res, total);
        return;
    }
    for(int i = 0; i < coor.size() - 1; i++) {
        if(bit & (1 << i)) continue;
        dfs(i, bit | (1 << i), cnt + 1, total + dist[idx][i]);
    }    
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    while(true) {
        fill(&dist[0][0], &dist[10 - 1][10], INF);
        coor.clear();
        res = INF;
        cin >> M >> N; // M, N
        if(N == 0 && M == 0) break;
        for(int i = 0; i < N; i++) for(int j = 0; j < M; j++) {
            cin >> map[i][j];
            if(map[i][j] == 'o') robot = {i, j};
            else if(map[i][j] == '*') coor.push_back({i, j});
        }
        coor.push_back(robot);
        bool unreachable = false;
        for(int i = 0; i < coor.size(); i++) for(int j = i + 1; j < coor.size(); j++) {
            bfs(i, j);
            if(dist[i][j] == -1) {
                unreachable = true;
                break;
            }
        }
        if(unreachable) {
            cout << -1 << '\n';
            continue;
        }
        dfs(coor.size() - 1, 1 << (coor.size() - 1), 1, 0);
        cout << res << '\n';
    }
    return 0;
}