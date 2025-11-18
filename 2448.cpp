#include <iostream>
using namespace std;
char arr[9999][9999];
int dr[8] = {0, 1, 1, 2, 2, 2, 2, 2};
int dc[8] = {0, -1, 1, -2, -1, 0, 1, 2};

void recursive(int r, int c, int N) {
    if(N == 3) {
        for(int i = 0; i < 8; i++) {
            arr[r + dr[i]][c + dc[i]] = 1;
        }
        return;
    }
    int nr = N / 2;
    int nc = N / 2;
    recursive(r, c, N / 2);
    recursive(r + nr, c - nc, N / 2);
    recursive(r + nr, c + nc, N / 2);
}

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N;
    cin >> N;
    int r = N, c = 2 * N;

    recursive(0, N - 1, N);

    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            cout << ((arr[i][j] == 1) ? '*' : ' ');
        }
        cout << '\n';
    }
    return 0;
}