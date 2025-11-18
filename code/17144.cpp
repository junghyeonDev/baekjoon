// https://www.acmicpc.net/problem/17144
// 미세먼지 안녕!
// 구현

#include <iostream>
#include <queue>
#include <tuple>
using namespace std;

int R, C, T, result;
int map[51][51];
int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

bool is_out_of_map(int r, int c) {
    return r < 1 || r > R || c < 1 || c > C || map[r][c] == -1;
}

void diffusion(int r, int c, int value) {
    int diffusion_direction = 5;
    queue<int> direction;
    for(int i = 0; i < 4; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if(!is_out_of_map(nr, nc)) {
            direction.push(i);
        }
    }
    int value_diffusion = value / diffusion_direction;
    map[r][c] -= direction.size() * value_diffusion;
    while(!direction.empty()) {
        int nr = r + dr[direction.front()];
        int nc = c + dc[direction.front()];
        direction.pop();        map[nr][nc] += value_diffusion;
    }
}

typedef struct air {
    int row_up, row_down;
    int col = 1;
    // direction : 0,1,2,3 각각 상하좌우
    int cw[4] = {0, 3, 1, 2};
    int ccw[4] = {1, 3, 0, 2};
    void clean(int r, int c, int direction[4]) {
        int r_ac = r, c_ac = c;
        r += dr[direction[0]];
        c += dc[direction[0]];
        map[r][c] = 0; // 시작지점 정화
        int r_before, c_before;
        for(int i = 0; i < 4; i++) {
            while(true) {
                r_before = r;
                c_before = c;
                r += dr[direction[i]];
                c += dc[direction[i]];
                if(is_out_of_map(r, c)) { // 범위 이탈
                    r = r_before;
                    c = c_before;
                    break;
                }
                map[r_before][c_before] = map[r][c];
                if(i == 2 && r == r_ac) { // i : 2 -> 3
                    break;
                }
            }
        }
        map[r_before][c_before] = 0; // ac 가 밀어낸 부분 정화
    }
    void work() {
        clean(row_up, col , cw);
        clean(row_down, col, ccw);
    }
} air_cleaner;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    air_cleaner ac;
    cin >> R >> C >> T;
    for(int i = 1; i <= R; i++) {
        for(int j = 1; j <= C; j++) {
            cin >> map[i][j];
            if(map[i][j] == -1) {
                ac.row_up = i - 1;
                ac.row_down = i;
            }
        }
    }

    for(int t = 1; t <= T; t++) {
        queue<tuple<int,int,int>> q;
        for(int i = 1; i <= R; i++) {
            for(int j = 1; j <= C; j++) {
                if(map[i][j] > 0) {
                    q.push({i, j, map[i][j]});
                }
            }
        }
        while(!q.empty()) {
            tuple<int,int,int> t = q.front();
            q.pop();
            diffusion(get<0>(t), get<1>(t), get<2>(t));
        }
        ac.work();
    }

    for(int i = 1; i <= R; i++) {
        for(int j = 1; j <= C; j++) {
            result += map[i][j];
        }
    }
    result += 2; // air cleaner
    cout << result;
    return 0;
}