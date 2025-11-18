// https://www.acmicpc.net/problem/2169
// 로봇 조종하기
// dp
// dp[x][y][이전 블럭에서 (x,y)로 이동한 방향] 으로 dp 를 설정하여 해결함.
// 본 문제에서는 위에서 아래로만 이동가능하므로 각 열을 독립적이다.
// 따라서 하나의 열에 대해 좌->우, 우->좌로 탐색하여 각 칸의 최댓값을 구하고 다음 열로 이동하는 방식으로도 해결가능.

#include <iostream>
#include <algorithm>
#define INF -1e9
using namespace std;
int N, M, m[1000][1000], dp[1000][1000][3];
int dx[3] = {0, 1, 0}; // 좌, 하, 우
int dy[3] = {-1, 0, 1};

int get_dp(int x, int y, int d) {
    int &ret = dp[x][y][d];
    if(ret != INF) return ret;
    if(x == 0 && y == 0) return ret = m[x][y];
    int bx = x - dx[d], by = y - dy[d];
    if(bx < 0 || bx >= N || by < 0 || by >= M) return ret;
    for(int bd = 0; bd < 3; bd++) {
        if((bd + 2) % 4 == d) continue;
        ret = max(ret, get_dp(bx, by, bd));
    }
    return ret = ret + m[x][y];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
    cin >> N >> M;
    for(int i = 0; i < N; i++) for(int j = 0; j < M; j++)
        cin >> m[i][j];
    for(int i = 0; i < N; i++) for(int j = 0; j < M; j++) for(int d = 0; d < 3; d++)
        dp[i][j][d] = INF;
    cout << max(get_dp(N - 1, M - 1, 1), get_dp(N - 1, M - 1, 2));
    return 0;
}