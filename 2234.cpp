// https://www.acmicpc.net/problem/2234
// 성곽
// bfs, 비트마스킹
// 각 구역별로 bfs 하면서 구역별 넓이를 area 에 저장
// 또한 이동가능한 좌표를 combinable 에 저장

#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
#include <queue>
using namespace std;
int N, M, m[50][50], visited[50][50], area[25001];
int dx[4] = {0, -1, 0, 1}; // 서북동남, 좌상우하
int dy[4] = {-1, 0, 1, 0};
int cnt, max_area, max_combined_area;
vector<pair<pair<int,int>,pair<int,int>>> combinable;

void bfs(int start_x, int start_y) {
    int idx = ++cnt, cur_area = 0;
    queue<pair<int,int>> q;
    q.push({start_x, start_y});
    visited[start_x][start_y] = cnt;
    while(!q.empty()) {
        cur_area++;
        int x = q.front().first, y = q.front().second; q.pop();
        for(int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M || visited[nx][ny] == cnt) continue;
            if(m[x][y] & (1 << d)) { // wall
                combinable.push_back({{x, y}, {nx, ny}});
                continue;
            }
            q.push({nx, ny});
            visited[nx][ny] = cnt;
        }
    }
    area[idx] = cur_area;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> M >> N;
    for(int i = 0; i < N; i++) for(int j = 0; j < M; j++)
        cin >> m[i][j];
    for(int i = 0; i < N; i++) for(int j = 0; j < M; j++)
        if(!visited[i][j]) {
            bfs(i, j);
            max_area = max(max_area, area[cnt]);
        }
    for(auto &p : combinable) {
        pair<int,int> p1 = p.first, p2 = p.second;
        int x1 = p1.first, y1 = p1.second;
        int x2 = p2.first, y2 = p2.second;
        if(visited[x1][y1] != visited[x2][y2])
            max_combined_area = max(max_combined_area, area[visited[x1][y1]] + area[visited[x2][y2]]);
    }
    cout << cnt << '\n';
    cout << max_area << '\n';
    cout << max_combined_area << '\n';
    return 0;
}