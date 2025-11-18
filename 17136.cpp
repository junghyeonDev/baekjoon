// https://www.acmicpc.net/problem/17136
// 색종이 붙이기
// 브루브포스, 백트래킹

#include <iostream>
#include <algorithm>
#include <numeric>
#define INF 1e9
using namespace std;
int map[10][10], used[6], res = INF;

bool check(int x, int y, int l) {
	if(used[l] == 5 || max(x, y) + l > 10) return false;
	for(int i = x; i < x + l; i++) for(int j = y; j < y + l; j++)
		if(!map[i][j]) return false;
	return true;
}

void fill(int x, int y, int l, int n) {
	used[l] += (n == 0 ? 1 : -1);
	for(int i = x; i < x + l; i++) for(int j = y; j < y + l; j++)
		map[i][j] = n;
}

void solve(int cnt) {
	int total = accumulate(used, used + 6, 0);
	if(total >= res) return;
	if(cnt == 0) {
		res = min(res, total);
		return;
	}
	for(int i = 0; i < 10; i++) for(int j = 0; j < 10; j++) {
		if(!map[i][j]) continue;
		for(int l = 5; l >= 1; l--) {
			if(!check(i, j, l)) continue;
			fill(i, j, l, 0);
			solve(cnt - l * l);
			fill(i, j, l, 1);
		}
		return;
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	int cnt = 0;
	for(int i = 0; i < 10; i++) for(int j = 0; j < 10; j++) {
		cin >> map[i][j];
		cnt += map[i][j];
	}
	solve(cnt);
	cout << (res == INF ? -1 : res);
	return 0;
}