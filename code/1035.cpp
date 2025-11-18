// https://www.acmicpc.net/problem/1035
// 조각 움직이기
// bfs, 비트마스킹, 브루트포스
// 5 * 5 크기의 이차원 배열 -> 1 << 25 = 33554432

#include <iostream>
#include <queue>
#include <vector>
using namespace std;
int N = 5, visited[1 << 25], res;
int dx[4] = {-1,1,0,0};
int dy[4] = {0,0,-1,1};

bool is_connected(int bitmask) {
    vector<vector<int>> m(N, vector<int>(N, 0)), visited(5, vector<int>(N, 0));
    int cnt = 0, cnt_visited = 0, start_x, start_y;
    for(int idx = 0; idx < N * N; idx++) if(bitmask & (1 << idx)) {
        cnt++;
        start_x = idx / N, start_y = idx % N;
        m[start_x][start_y] = 1;
    }
    queue<pair<int,int>> q;
    q.push({start_x, start_y});
    visited[start_x][start_y] = 1;
    while(!q.empty()) {
        int x = q.front().first, y = q.front().second; q.pop();
        cnt_visited++;
        for(int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if(nx < 0 || nx >= N || ny < 0 || ny >= N || visited[nx][ny] || !m[nx][ny]) continue;
            q.push({nx, ny});
            visited[nx][ny] = 1;
        }
    }
    return cnt_visited == cnt;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
    int start = 0;
    for(int i = 0; i < 5; i++) for(int j = 0; j < 5; j++) {
        int idx = i * N + j;
        char c;
        cin >> c;
        if(c == '*') start |= (1 << idx);
    }
    queue<int> q;
    q.push(start);
    visited[start] = 1;
    while(!q.empty()) {
        int cur = q.front(); q.pop();
        if(is_connected(cur)) {
            res = visited[cur] - 1;
            break;
        }
        vector<int> p;
        for(int i = 0; i < N * N; i++) if(cur & (1 << i))
            p.push_back(i);
        for(auto &idx : p) {
            int x = idx / N, y = idx % N;
            for(int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d], nidx = nx * N + ny;
                if(nx < 0 || nx >= N || ny < 0 || ny >= N || cur & (1 << nidx)) continue;
                int next = cur - (1 << idx) + (1 << nidx);
                if(visited[next]) continue;
                q.push(next);
                visited[next] = visited[cur] + 1;
            }
        }
    }
    cout << res;
    return 0;
}