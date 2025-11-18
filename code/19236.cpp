// https://www.acmicpc.net/problem/19236
// 청소년 상어
// 구현, 시뮬레이션, 백트래킹

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N = 4, M = 4, SHARK = 17, res = 0;
int dx[9] = {0, -1,-1,0,1,1,1,0,-1};
int dy[9] = {0, 0,-1,-1,-1,0,1,1,1};

void solve(vector<vector<pair<int,int>>> m) {
	for(int fish = 1; fish <= N * M; fish++) {
		bool done = false;
		for(int i = 0; i < N && !done; i++) for(int j = 0; j < M && !done; j++) {
			if(m[i][j].first == fish) {
				int &d = m[i][j].second;
				for(int k = 0; k < 8; k++) {
					int nx = i + dx[d], ny = j + dy[d];
					if(0 <= nx && nx < N && 0 <= ny && ny < M && m[nx][ny].first != SHARK) {
						swap(m[i][j], m[nx][ny]);
						break;
					}
					d = d % 8 + 1;
				}
				done = true;
			}
		}
	}
	bool moved = false;
	int X, Y, x, y, d;
	for(int i = 0; i < N; i++) for(int j = 0; j < M; j++)
		if(m[i][j].first == SHARK)
			X = i, Y = j, x = i, y = j, d = m[i][j].second;
	m[X][Y] = {0, 0};
	while(true) {
		x += dx[d], y += dy[d];
		if(!(0 <= x && x < N && 0 <= y && y < M)) break;
		if(m[x][y].first == 0) continue;
		pair<int,int> fish = m[x][y];
		m[x][y] = {SHARK, fish.second};
		moved = true;
		solve(m);
		m[x][y] = fish;
	}
	if(!moved) {
		int total = 0;
		for(int i = 0; i < N; i++) for(int j = 0; j < M; j++)
			total += m[i][j].first;
		res = max(res, (N * M) * (N * M + 1) / 2 - total);
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	vector<vector<pair<int,int>>> m(N, vector<pair<int,int>>(M));
	for(int i = 0; i < N; i++) for(int j = 0; j < M; j++)
		cin >> m[i][j].first >> m[i][j].second;
	m[0][0] = {SHARK, m[0][0].second};
	solve(m);
	cout << res;
	return 0;
}