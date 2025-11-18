// https://www.acmicpc.net/problem/2580
// 스도쿠
// 백트래킹, 비트마스킹
// 2239 코드에서 출력 시 공백만 추가, 2239 에서는 답 81자리를 나열 시 가장 작은 것 출력

#include <iostream>
#define LEN 9
using namespace std;
int map[LEN][LEN];
bool solved = false;
int status[3][LEN]; // bitmask, [0] : 행, [1] : 열, [2] : 3*3 사각형

bool available(int x, int y, int n) { // (x,y) 에 n 이 들어갈 수 있는지
    bool result = true;
    if((status[0][x] & (1 << n)) || // 행에 n 이 이미 있거나
       (status[1][y] & (1 << n)) || // 열에 n 이 이미 있거나
       (status[2][3 * (x / 3) + y / 3] & (1 << n))) { // 사각형에 n 이 이미 있으면
        result = false; // unavailable
    }
    return result;
}

void add_status(int x, int y, int n) {
    status[0][x] |= (1 << n);
    status[1][y] |= (1 << n);
    status[2][3 * (x / 3) + y / 3] |= (1 << n);
}

void remove_status(int x, int y, int n) {
    status[0][x] ^= (1 << n);
    status[1][y] ^= (1 << n);
    status[2][3 * (x / 3) + y / 3] ^= (1 << n);
}

pair<int,int> next(int x, int y) {
    y++;
    if(y == LEN) {
        y = 0;
        x++;
    }
    return {x, y};
}

void solve(pair<int,int> coor) {
    if(solved) {
        return;
    }
    int x = coor.first;
    int y = coor.second;
    while(map[x][y] != 0 && x < LEN) {
        pair<int,int> next_coor = next(x, y);
        x = next_coor.first;
        y = next_coor.second;
    }
    if(x == LEN) {
        solved = true;
        for(int i = 0; i < LEN; i++) { // print result
            for(int j = 0; j < LEN; j++) {
                printf("%d ", map[i][j]);
            }
            printf("\n");
        }
        return;
    }
    for(int i = 1; i <= 9; i++) {
        if(available(x, y, i)) {
            map[x][y] = i;
            add_status(x, y, i);
            solve(next(x, y));
            remove_status(x, y, i);
            map[x][y] = 0;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    for(int i = 0; i < LEN; i++) {
        for(int j = 0; j < LEN; j++) {
            char c;
            cin >> c;
            map[i][j] = c - '0';
            add_status(i, j, map[i][j]);
        }
    }
    solve({0, 0});
    return 0;
}