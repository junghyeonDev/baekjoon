// https://www.acmicpc.net/problem/1022
// 소용돌이 예쁘게 출력하기
// 수학, 구현
// ios_base::sync_with_stdio(false) + cin, cout 사용 or scanf, printf 사용

#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;
int r1, c1, r2, c2, max_length;
int map[50][5];
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, -1, 0, 1};

int get_tornado(int x, int y) {
    int level = max(abs(x), abs(y));
    if(level == 0) {
        return 1;
    }
    int cur = (2 * level - 1) * (2 * level - 1) + 1;
    int cur_x = level - 1;
    int cur_y = level;
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < level * 2; j++) {
            if(cur_x == x && cur_y == y) {
                return cur;
            }
            if(i == 0 && j == 0) {
                continue;
            }
            cur++;
            cur_x += dx[i];
            cur_y += dy[i];
        }
    }
    return cur;
}

int get_length(int num) {
    int length = 0;
    while(num) {
        num /= 10;
        length++;
    }
    return length;
}

int main() {
	// cin.tie(NULL);
	// cout.tie(NULL);
	// ios_base::sync_with_stdio(false);
    // cin >> r1 >> c1 >> r2 >> c2;
    scanf("%d %d %d %d", &r1, &c1, &r2, &c2);

    for(int i = r1; i <= r2; i++) {
        for(int j = c1; j <= c2; j++) {
            map[i - r1][j - c1] = get_tornado(i, j);
            max_length = max(max_length, get_length(map[i - r1][j - c1]));
        }
    }

    for(int i = 0; i <= r2 - r1; i++) {
        for(int j = 0; j <= c2 - c1; j++) {
            // cout.width(max_length); 
            // cout << map[i][j] << ' ';
            printf("%*d ", max_length, map[i][j]);
        }
        // cout << '\n';
        printf("\n");
    }
    return 0;
}