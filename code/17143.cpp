// https://www.acmicpc.net/problem/17143
// 낚시왕
// 구현, 시뮬레이션
// 상하, 좌우의 움직임에 따라 2*(R-1), 2*(C-1) 단위로 위치가 반복되므로 move 함수 전에 MOD 연산 사용
// 아래에는 class + 동적할당으로 구현되어 있는데 struct 로 구현하여도 문제x

#include <iostream>
#include <vector>
using namespace std;

class shark;
int R, C, M, result;
int dr[5] = { 0, -1, 1, 0, 0 }; // 1,2,3,4 각각 상하우좌
int dc[5] = { 0, 0, 0, 1, -1 }; // 1,2,3,4 각각 상하우좌
shark* map[101][101];

class shark {
public:
    int r, c, s, d, z; // (r,c), 속력, 방향, 크기
    void move() { // 속력, 방향, 크기에 따라 이동
        int nr = r, nc = c;
        // printf("%d %d\n", r, c);
        // return;
        for (int i = 0; i < s; i++) {
            nr += dr[d];
            nc += dc[d];
            // printf("(%d,%d)\n", nr, nc);
            if (nr < 1 || nr > R) {
                nr -= 2 * dr[d];
                d = (d == 1 ? 2 : 1);
            }
            if (nc < 1 || nc > C) {
                nc -= 2 * dc[d];
                d = (d == 3 ? 4 : 3);
            }
        }
        // printf("%d : (%d,%d)->(%d,%d)로 이동 size : %d, d: %d \n", z, r, c, nr, nc, z, d);
        r = nr;
        c = nc;
        if (map[r][c] != NULL) { // 이미 다른 상어가 존재
            fight(map[r][c]);
            return;
        }
        map[r][c] = this;
    }
    void fight(shark* sh) { // 크기가 더 큰 상어가 생존
        if (this->z < sh->z) { // 서로 다른 두 상어가 같은 크기를 같은 경우는 없음
            // printf("%d 가 %d 를 먹음\n", sh->z, z);
            map[r][c] = sh;
            // delete this;
        }
        else {
            // printf("%d 가 %d 를 먹음\n", z, sh->z);
            map[r][c] = this;
            // delete sh;
        }
    }
    void hooked() { // 낚시왕에 낚인 경우
        // printf("hooked : %d\n", z);
        result += z;
        // delete map[r][c];
        map[r][c] = NULL;
    }
};

int main() {
    cin.tie(NULL);
    cout.tie(NULL);
    ios_base::sync_with_stdio(false);

    cin >> R >> C >> M;
    for (int i = 0; i < M; i++) {
        int r, c, s, d, z;
        cin >> r >> c >> s >> d >> z;
        if (d <= 2) { // 상하
            s %= 2 * (R - 1);
        } else { // 우좌
            s %= 2 * (C - 1);
        }
        shark* sh = new shark{ r,c,s,d,z };
        map[r][c] = sh;
        // cout << r << c << s << d << z << '\n';
    }

    for (int cur_c = 1; cur_c <= C; cur_c++) { // 낚시왕이 cur_c 로 이동
        for (int cur_r = 1; cur_r <= R; cur_r++) { // cur_c 인 row 에서 상어 낚시
            if (map[cur_r][cur_c] != NULL) {
                // printf("test : %d %d %d\n", cur_r, cur_c, map[cur_r][cur_c]->z);
                map[cur_r][cur_c]->hooked();
                break; // 각 row 에서 최대 한 마리만 낚시
            }
        }
        vector<shark*> v;
        for (int i = 1; i <= R; i++) {
            for (int j = 1; j <= C; j++) {
                if (map[i][j] != NULL) {
                    v.push_back(map[i][j]);
                    map[i][j] = NULL; // map 초기화
                }
            }
        }
        for (shark* sh : v) { // 상어 이동
            sh->move();
        }
        // return 0;
    }
    cout << result;
    return 0;
}