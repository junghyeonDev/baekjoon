// https://www.acmicpc.net/problem/1030
// 프렉탈 평면
// 재귀, 구현

#include <iostream>
using namespace std;
int s, N, K, R1, R2, C1, C2, from, to;
bool map[50][50];

bool get_fractal(int x, int y, int length) {
    if(length == 1) {
        return false;
    }
    int idx_length = length / N;
    int idx_x = x / idx_length;
    int idx_y = y / idx_length;
    if(from <= idx_x && idx_x <= to && from <= idx_y && idx_y <= to) {
        return true;
    }
    return get_fractal(x % idx_length, y % idx_length, idx_length);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> s >> N >> K >> R1 >> R2 >> C1 >> C2;
    from = (N - K) / 2;
    to = from + K - 1;
    int length = 1;
    for(int i = 0; i < s; i++) {
        length *= N;
    }
    for(int i = R1; i <= R2; i++) {
        for(int j = C1; j <= C2; j++) {
            map[i - R1][j - C1] = get_fractal(i, j, length);
        }
    }
    for(int i = 0; i <= R2 - R1; i++) {
        for(int j = 0; j <= C2 - C1; j++) {
            cout << map[i][j];
        }
        cout << '\n';
    }
    return 0;
}