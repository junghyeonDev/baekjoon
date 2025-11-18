// https://www.acmicpc.net/problem/1466
// 그림 고치기
// 그래프 이론, 그래프 탐색, 분리 집합

#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
int N, M, parent[2500], visited[50][50];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[50][50];

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) {
        parent[node2] = node1;
    }
}

int index(int x, int y) {
    return x * M + y;
}

void dfs(int x, int y, int p) {
    visited[x][y] = 1;
    parent[index(x, y)] = p;
    for(int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if(nx < 0 || nx >= N || ny < 0 || ny >= M || map[nx][ny] != '#' || visited[nx][ny]) {
            continue;
        }
        dfs(nx, ny, p);
    }
}

void solve() {
    iota(parent, parent + N * M, 0);
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == '#' && !visited[i][j]) {
                dfs(i, j, index(i, j));
            }
        }
    }

    while(true) {
        bool union_occured = false;
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                // '.' 에 대해 상하 or 좌우로 같은 그룹의 '#' 로 둘러쌓여있으면 변경
                if(map[i][j] != '.') {
                    continue;
                }
                int near_parent[4] = {-1, -1, -1, -1};
                for(int d = 0; d < 4; d++) {
                    int x = i, y = j;
                    while(0 <= x && x < N && 0 <= y && y < M && map[x][y] == '.') {
                        x += dx[d];
                        y += dy[d];
                    }
                    if(0 <= x && x < N && 0 <= y && y < M) {
                        near_parent[d] = find_parent(index(x, y));
                    }
                }
                bool changed = false;
                if(near_parent[0] == near_parent[1] && near_parent[0] != -1) {
                    map[i][j] = '#';
                    changed = true;
                    union_parent(index(i, j), near_parent[0]);
                }
                if(near_parent[2] == near_parent[3] && near_parent[2] != -1) {
                    map[i][j] = '#';
                    changed = true;
                    union_parent(index(i, j), near_parent[2]);
                }

                // '.' -> '#' 변경으로 인한 인접한 칸에 대해 union 확인
                if(!changed) {
                    continue;
                }
                vector<int> need_union;
                for(int d = 0; d < 4; d++) {
                    int x = i + dx[d];
                    int y = j + dy[d];
                    if(0 <= x && x < N && 0 <= y && y < M && map[x][y] == '#') {
                        need_union.push_back(find_parent(index(x, y)));
                    }
                }
                if(need_union.size() < 2) {
                    continue;
                }
                for(int k = 1; k < need_union.size(); k++) {
                    union_parent(need_union[0], need_union[k]);
                    union_occured = true;
                }
            }
        }
        // 모든 '.' 을 확인했는데 변경이 없다면 break
        if(!union_occured) {
            break;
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
            cin >> map[i][j];
        }
    }
    solve();
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cout << map[i][j];
        }
        cout << '\n';
    }
    return 0;
}