// https://www.acmicpc.net/problem/1513
// 경로 찾기
// dp
// dp[x][y][cnt][last] : (x,y) 위치 포함 오락실을 cnt 개, 그중 직전에 방문한 오락실이 last 인 경로의 수

#include <iostream>
#include <memory.h>
#define MOD 1'000'007
using namespace std;
int N, M, C, map[51][51], dp[51][51][51][51], result[51];
int dx[2] = {1, 0};
int dy[2] = {0, 1};

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M >> C;
    for(int i = 1; i <= C; i++) {
        int x, y;
        cin >> x >> y;
        map[x][y] = i; // arcade 번호
    }
    dp[1][1][(map[1][1] ? 1 : 0)][map[1][1]] = 1;
    for(int x = 1; x <= N; x++) {
        for(int y = 1; y <= M; y++) {
            for(int cnt = 0; cnt <= C; cnt++) {
                for(int last = 0; last <= C; last++) {
                    int &cur = dp[x][y][cnt][last];
                    if(cur == 0) {
                        continue;
                    }
                    for(int d = 0; d < 2; d++) {
                        int nx = x + dx[d];
                        int ny = y + dy[d];
                        if(nx > N || ny > M) {
                            continue;
                        }
                        int ncnt = cnt + (map[nx][ny] ? 1 : 0);
                        int nlast = (map[nx][ny] ? map[nx][ny] : last);
                        if(ncnt > C || nlast < last) {
                            continue;
                        }
                        int &next = dp[nx][ny][ncnt][nlast];
                        next = (cur + next) % MOD;
                    }
                }
            }
        }
    }
    for(int cnt = 0; cnt <= C; cnt++) {
        for(int last = 0; last <= C; last++) {
            result[cnt] = (result[cnt] + dp[N][M][cnt][last]) % MOD;
        }
    }
    for(int cnt = 0; cnt <= C; cnt++) {
        cout << result[cnt] << ' ';
    }
    return 0;
}