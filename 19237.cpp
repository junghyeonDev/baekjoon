// https://www.acmicpc.net/problem/19237
// 어른 상어
// 구현, 시뮬레이션

#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;

struct shark {
	bool alive;
	int x, y, d, idx, prior[5][4];
};

struct smell {
	int shark, time;
};

int N, M, K, map[21][21], T = 0, shark_left;
int dx[5] = {0, -1,1,0,0}; // 상하좌우
int dy[5] = {0, 0,0,-1,1}; // 상하좌우
smell smells[21][21];
shark sharks[401];

bool valid(int x, int y) { return 1 <= x && x <= N && 1 <= y && y <= N; }

void move_shark() {
	priority_queue<int,vector<int>,greater<>> nmap[21][21];
	for(int i = 1; i <= M; i++) if(sharks[i].alive) {
		shark &s = sharks[i];
		bool &alive = s.alive;
		int &x = s.x, &y = s.y, &d = s.d, &idx = s.idx;
		map[x][y] = 0;
		
		int nd = 0, nx, ny;
		for(int pd : s.prior[d]) { // 냄새 없는 곳 중에 우선순위 높은 것
			nx = x + dx[pd], ny = y + dy[pd];
			if(!valid(nx, ny) || smells[nx][ny].time > 0) continue;
			nd = pd;
			break;
		}
		if(!nd) for(int pd : s.prior[d]) { // 본인 냄새 중에 우선순위 높은 것
			nx = x + dx[pd], ny = y + dy[pd];
			if(!valid(nx, ny) || smells[nx][ny].shark != idx) continue;
			nd = pd;
			break;
		}
		nmap[nx][ny].push(idx);
		sharks[i].d = nd;
	}
	for(int x = 1; x <= N; x++) for(int y = 1; y <= N; y++) {
		if(nmap[x][y].empty()) continue;

		int idx = nmap[x][y].top(); nmap[x][y].pop();
		while(!nmap[x][y].empty()) {
			sharks[nmap[x][y].top()].alive = false; nmap[x][y].pop();
			shark_left--;
		}

		map[x][y] = idx;
		sharks[idx].x = x;
		sharks[idx].y = y;
	}
}

void reduce_smell() {
	for(int x = 1; x <= N; x++) for(int y = 1; y <= N; y++)
		if(smells[x][y].time > 0)
			smells[x][y].time--;
}

void leave_smell() {
	for(int i = 1; i <= M; i++) if(sharks[i].alive) {
		int x = sharks[i].x, y = sharks[i].y;
		smells[x][y] = {i, K};
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N >> M >> K;
	shark_left = M;
	for(int x = 1; x <= N; x++) for(int y = 1; y <= N; y++) {
		cin >> map[x][y];
		if(map[x][y]) {
			sharks[map[x][y]].alive = true;
			sharks[map[x][y]].x = x;
			sharks[map[x][y]].y = y;
			sharks[map[x][y]].idx = map[x][y];
			smells[x][y] = {map[x][y], K};
		}
	}
	for(int i = 1; i <= M; i++)
		cin >> sharks[i].d;
	for(int i = 1; i <= M; i++) for(int d = 1; d <= 4; d++) for(int j = 0; j < 4; j++)
		cin >> sharks[i].prior[d][j];
	while(T <= 1000 && shark_left > 1) {
		T++;
		move_shark();
		reduce_smell();
		leave_smell();
	}
	cout << (T == 1001 ? -1 : T);
	return 0;
}