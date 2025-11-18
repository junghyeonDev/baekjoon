// https://www.acmicpc.net/problem/1025
// 제곱수 찾기
// 브루트포스, 구현

#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;
int N, M, result = -1;
int map[10][10];

bool is_square(int n) {
    int sqrt_n = sqrt(n);
    return n == sqrt_n * sqrt_n;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            char c;
            cin >> c;
            map[i][j] = c - '0';
        }
    }
    for(int r = 0; r < N; r++) {
        for(int c = 0; c < M; c++) {
            for(int dr = -N + 1; dr < N; dr++) {
                for(int dc = -M + 1; dc < M; dc++) {
                    int cur_r = r, cur_c = c, cur = 1, num = 0;
                    while(cur_r >= 0 && cur_r < N && cur_c >= 0 && cur_c < M) {
                        num += map[cur_r][cur_c] * cur;
                        if(is_square(num)) {
                            result = max(result, num);
                        }
                        cur_r += dr;
                        cur_c += dc;
                        cur *= 10;
                        if(dr == 0 && dc == 0) { // 무한반복 방지
                            break;
                        }
                    }
                }
            }
        }
    }
    cout << result;
    return 0;
}