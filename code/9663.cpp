// https://www.acmicpc.net/problem/9663
// N-Queen
// 브루트포스, 백트래킹

#include <iostream>
using namespace std;
int N, result = 0;
int queen[15];

int abs_value(int n) {
    return n >= 0 ? n : (-1) * n;
}

bool valid_displacement(int x, int y, int depth) {
    bool result = true;
    for(int i = 1; i < depth; i++) {
        int x_queen = i;
        int y_queen = queen[i];
        if(y_queen != 0 && (y == y_queen || abs_value(y_queen - y) == abs_value(x_queen - x))) { // x가 depth이므로 x == x_queen는 불필요
            result = false;
            break;
        }
    }
    return result;
}

void back_tracking(int depth) {
    if(depth == N + 1) {
        result++;
        return;
    }
    for(int i = 1; i <= N; i++) {
        if(valid_displacement(depth, i, depth)) {
            queen[depth] = i;
            back_tracking(depth + 1);
            queen[depth] = 0;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    back_tracking(1);
    cout << result;
    return 0;
}