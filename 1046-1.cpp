#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct Point {
    double x, y;
};

int N, M, wall, visited[50][50];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[50][50];
double light_area;
Point light;
vector<Point> potential_point;

void dfs(int x, int y) {
    visited[x][y] = 1;
    for(int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if(nx < 0 || nx >= N || ny < 0 || ny >= M) {
            continue;
        }
        // nx,ny 가 벽이면 dfs
        // 아니면 connected wall
    }
}

void calculate_potential_point() {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == '#' && !visited[i][j]) {
                dfs(i, j);
            }
        }
    }
}

void solve() {
    calculate_potential_point();


}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> map[i][j];
            if(map[i][j] == '*') {
                light = {(double)i, (double)j};
            } else if(map[i][j] == '#') {
                wall++;
            }
        }
    }
    solve();
    // 결과 출력(N*M - light - 벽)
    return 0;
}