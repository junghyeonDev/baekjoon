// https://www.acmicpc.net/problem/11049
// 행렬 곱셈 순서
// dp

#include <iostream>
#include <algorithm>
#include <memory.h>
#define INF ((1<<31) - 1)
using namespace std;
int N, mat[500][2], dp[500][500];

int get_dp(int from, int to) {
	int& ret = dp[from][to];
	if(ret != -1) {
		return ret;
	}
	if(from == to) {
		return ret = 0;
	}
	ret = INF;
	for(int i = from; i < to; i++) {
		ret = min(ret, get_dp(from, i) + get_dp(i + 1, to) + mat[from][0] * mat[i][1] * mat[to][1]);
	}
	return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	memset(dp, -1, sizeof(dp));

	cin >> N;
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < 2; j++) {
			cin >> mat[i][j];
		}
	}
	cout << get_dp(0, N - 1);
    return 0;
}