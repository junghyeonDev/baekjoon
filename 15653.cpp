// https://www.acmicpc.net/problem/15644
// 구슬 탈출 4
// bfs, 시뮬레이션
// 구슬 탈출 3 : 구슬 탈출 2(13460번) 코드 복사 후 tracking 추가, tracking 을 visited 로 사용
// 구슬 탈출 4 : 구슬 탈출 3(15644번) 코드 복사 후 print_track 만 주석처리

#include <iostream>
#include <queue>
#include <tuple>
using namespace std;

typedef struct point {
    int x, y;
    bool operator==(const struct point& p) {
        return x == p.x && y == p.y;
    }
    bool operator!=(const struct point& p) {
        return !(*this == p);
    }
} Point;

int N, M, result = -1;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[11][11];
Point hole, red, blue, end_red, end_blue;
tuple<Point,Point,int> tracking[11][11][11][11]; // tracking 추가 tracking[{red,blue}] -> {before_red,before_blue}

void move(Point& point, Point& another, int direction) {
    int& x = point.x;
    int& y = point.y;
    int ddx = dx[direction], ddy = dy[direction];
    while(true) {
        x += ddx, y += ddy;
        // 범위 체크 : 벽이 모두 '#' 으로 되어있음이 보장되므로 불필요
        // if(!(1 <= x && x <= N && 1 <= y && y <= M)) { // 범위 벗어남
        //     x -= ddx, y -= ddy; // 한 칸 이전으로 이동 후 리턴
        //     break;
        // }
        if(point == hole) { // 움직이는 도중에 구멍에 빠짐
            break;
        }
        if(map[x][y] != '.' || point == another) { // 벽이거나 다른 구슬인 경우
            x -= ddx, y -= ddy; // 한 칸 이전으로 이동 후 리턴
            break;
        }
    }
}

void bfs() {
    queue<tuple<Point,Point,int>> q; // queue<red,blue,depth>
    q.push({red, blue, 0});
    while(!q.empty()) {
        Point cur_red, cur_blue;
        int cur_depth;
        tie(cur_red, cur_blue, cur_depth) = q.front();
        q.pop();
        // if(cur_depth == 10) {
        //     return;
        // }
        for(int i = 0; i < 4; i++) {
            // i 방향으로 red 이후 blue 이동 후 q 추가
            Point next_red = cur_red;
            Point next_blue = cur_blue;
            bool red_first;
            switch(i) { // cur_red 와 cur_blue 중 direction 방향에 따라 우선순위 결정
            case 0: red_first = (next_red.x < next_blue.x); break;
            case 1: red_first = (next_red.x > next_blue.x); break;
            case 2: red_first = (next_red.y < next_blue.y); break;
            case 3: red_first = (next_red.y > next_blue.y); break;
            }
            if(red_first) {
                move(next_red, next_blue, i);
                move(next_blue, next_red, i);
            } else {
                move(next_blue, next_red, i);
                move(next_red, next_blue, i);
            }
            // printf("red : (%d,%d)->(%d,%d), blue : (%d,%d)->(%d,%d), direction : %d\n", cur_red.x, cur_red.y, next_red.x, next_red.y, cur_blue.x, cur_blue.y, next_blue.x, next_blue.y, i);
            if(next_red == cur_red && next_blue == cur_blue || next_blue == hole) { 
                continue; // move 이후에도 변화가 없거나(무한반복) blue 가 구멍에 들어가면 제외
            }
            tuple<Point,Point,int>& t = tracking[next_red.x][next_red.y][next_blue.x][next_blue.y];
            if(get<0>(t).x != 0) {
                continue;
            }
            if(next_red == hole) {
                if(next_blue == hole) { // unreachable
                    return;
                }
                result = cur_depth + 1;
                end_red = next_red;
                end_blue = next_blue;
                tracking[next_red.x][next_red.y][next_blue.x][next_blue.y] = {cur_red, cur_blue, i};
                return;
            }
            t = {cur_red, cur_blue, i};
            q.push({next_red, next_blue, cur_depth + 1});
        }
    }
}

void print_track(Point cur_red, Point cur_blue) {
    static const char direction[4] = {'U', 'D', 'L', 'R'};
    tuple<Point,Point,int> t = tracking[cur_red.x][cur_red.y][cur_blue.x][cur_blue.y];
    Point before_red = get<0>(t);
    Point before_blue = get<1>(t);
    int move_direction = get<2>(t);
    // printf("(%d,%d),(%d,%d) <- (%d,%d), (%d,%d), %d\n", cur_red.x, cur_red.y, cur_blue.x, cur_blue.y, get<0>(t).x, get<0>(t).y, get<1>(t).x, get<1>(t).y, get<2>(t));
    if(before_red == red && before_blue == blue) {
        cout << direction[move_direction];
        return;
    }
    print_track(before_red, before_blue);
    cout << direction[move_direction];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            cin >> map[i][j];
            switch (map[i][j]) {
            case 'O': hole = {i, j}; break;
            case 'R': red = {i, j}; break;
            case 'B': blue = {i, j}; break;
            }
        }
    }
    map[red.x][red.y] = '.';
    map[blue.x][blue.y] = '.';
    bfs();
    cout << result << '\n';
    if(result == -1) {
        return 0;
    }
    // print_track(end_red, end_blue);
    return 0;
}