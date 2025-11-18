// https://www.acmicpc.net/problem/12100
// 2048 (Easy)
// 구현, 브루트포스, 백트래킹, 시뮬레이션
// 상하좌우를 각각 0,1,2,3 으로 하여 아래에 따라 블록을 move
// 상0 좌2 (0,0) 시작 순서대로
// 하1 우3 (N-1,N-1) 시작 역순

#include <iostream>
#include <vector>
#include <algorithm>
#include <memory.h>
using namespace std;
bool combined[20][20];
int N, map[20][20], cur[20][20], result;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void move(int direction) {
    memset(combined, false, sizeof(combined));
    int cur_idx = (direction % 2 == 0 ? 0 : N * N - 1);
    while(0 <= cur_idx && cur_idx < N * N) {
        int cur_x = cur_idx / N;
        int cur_y = cur_idx % N;
        int value = cur[cur_x][cur_y];
        if(value == 0) {
            cur_idx += (direction % 2 == 0 ? 1 : -1);
            continue;
        }
        int nx = cur_x;
        int ny = cur_y;
        while(true) {
            nx += dx[direction]; // 방향대로 한 칸 이동
            ny += dy[direction];
            if(nx < 0 || nx >= N || ny < 0 || ny >= N || 
              (cur[nx][ny] != 0 && (cur[nx][ny] != value || combined[nx][ny]))) { // 벽이거나 합칧 수 없는 칸이면 한 칸 전으로 이동 후 break
                nx -= dx[direction];
                ny -= dy[direction];
                break;
            } else if(cur[nx][ny] == value && !combined[nx][ny]) { // 합칠 수 있는 경우 그대로 break
                break;
            }
        }
        if(nx == cur_x && ny == cur_y) { // 벽 or 원래 위치
            cur_idx += (direction % 2 == 0 ? 1 : -1);
            continue;
        }
        cur[cur_x][cur_y] = 0;
        if(cur[nx][ny] == value) { // 합칠 수 있는 경우 합침
            combined[nx][ny] = true;
            cur[nx][ny] = value * 2;
        } else { // 합칠 수 없으면 위치만 이동
            cur[nx][ny] = value;
        }
        cur_idx += (direction % 2 == 0 ? 1 : -1);
    }
}

void brute_force() {
    for(int i = 0; i < (1 << 5 * 2); i++) {
        for(int x = 0; x < N; x++) {
            for(int y = 0; y < N; y++) {
                cur[x][y] = map[x][y];
            }
        }
        int num_case = i;
        for(int j = 0; j < 5; j++) {
            move(num_case % 4);
            num_case /= 4;
        }
        for(int x = 0; x < N; x++) {
            for(int y = 0; y < N; y++) {
                result = max(result, cur[x][y]);
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int x = 0; x < N; x++) {
        for(int y = 0; y < N; y++) {
            cin >> map[x][y];
        }
    }
    brute_force();
    cout << result;
    return 0;
}