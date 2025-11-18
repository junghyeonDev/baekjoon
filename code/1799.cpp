// https://www.acmicpc.net/problem/1799
// 비숍
// 백트래킹, O(2^(N/2)^2)
// 비숍은 대각선 방향으로만 이동이 가능하므로 최대 10*10 크기의 chess판을
// 서로 간섭하지 못하는 5*5 크기의 chess판 두 개로 나누어 생각할 수 있다
// 각 chess판에 대해 back_tracking => O(2^(N/2)^2)

#include <iostream>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
int N, result[2];
int chess[10][10];
bool bottom_left[20], bottom_right[20]; // 특정 (x,y)를 기준으로 좌하단 방향 or 우하단 방향 k 번째 대각선에 비숍을 둘 수 있는지

void back_tracking(int x, int y, int num, int type) { // type : (0,0) 기준 대각선 or (0,1) 기준 대각선
    if(y >= N) { // 다음 행으로 이동
        x++;
        y = (y % 2 == 0);
    }
    if(x >= N) { // (N-1,N-1) 까지 탐색 완료
        result[type] = MAX(result[type], num);
        return;
    }
    // (x,y)에 bishop을 둘 수 있고 두는 경우
    if(chess[x][y] && !bottom_left[x + y] && !bottom_right[x + (N - y - 1)]) {
        bottom_left[x + y] = bottom_right[x + (N - y - 1)] = true;
        back_tracking(x, y + 2, num + 1, type);
        bottom_left[x + y] = bottom_right[x + (N - y - 1)] = false;
    }
    // (x,y)에 bishop을 둘 수 있음과 무관히 두지 않는 경우
    back_tracking(x, y + 2, num, type);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> chess[i][j];
        }
    }
    back_tracking(0, 0, 0, 0);
    back_tracking(0, 1, 0, 1);
    cout << result[0] + result[1];
    return 0;
}