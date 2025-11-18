// https://www.acmicpc.net/problem/9376
// 탈옥
// 0-1 bfs
// 사용된 테크닉 : map 의 가장자리에서 bfs 를 각각 시작하는 경우 상하좌우에 가상의 길을 추가하여 (0,0)에서 한 번에 처리할 수 있음
// 0-1 bfs 를 사용하는 것은 간단하게 파악할 수 있었으나
// 외부인과 두 명의 죄수의 위치에서 각각 bfs 한다는 아이디어를 떠올리기 쉽지 않음
// 죄수의 수가 항상 두 명이라는 조건에서 아이디어 착안 가능

#include <iostream>
#include <algorithm>
#include <deque>
#include <memory.h>
#define INF 1e9
using namespace std;

struct Point {
    int x, y;
    Point operator+(const Point &p) const {
        return {x + p.x, y + p.y};
    }
};

int T, H, W;
int visited[102][102][3]; // 시작점 값을 0 으로 하기 위해 -1 초기화
char map[102][102];
Point start[3]; // type : (0,0), prisoner1, prisoner2
Point d[4] = {{-1,0}, {1,0}, {0,-1}, {0,1}};

void bfs(int type) {
    deque<Point> dq;
    dq.push_back(start[type]);
    visited[start[type].x][start[type].y][type] = 0;
    while(!dq.empty()) {
        Point cur = dq.front();
        dq.pop_front();
        for(int i = 0; i < 4; i++) {
            Point next = cur + d[i];
            if(next.x < 0 || next.x > H + 1 || next.y < 0 || next.y > W + 1 || map[next.x][next.y] == '*' || visited[next.x][next.y][type] != -1) {
                continue;
            }
            if(map[next.x][next.y] != '#') {
                dq.push_front({next});
                visited[next.x][next.y][type] = visited[cur.x][cur.y][type];
            } else {
                dq.push_back({next});
                visited[next.x][next.y][type] = visited[cur.x][cur.y][type] + 1;
            }
        }
    }
}

int solve() {
    for(int i = 0; i < 3; i++) {
        bfs(i);
    }
    int result = INF;
    for(int i = 0; i <= H + 1; i++) {
        for(int j = 0; j <= W + 1; j++) {
            if(map[i][j] == '*' || visited[i][j][0] == -1 || visited[i][j][1] == -1 || visited[i][j][2] == -1) {
                continue;
            }
            result = min(result, visited[i][j][0] + visited[i][j][1] + visited[i][j][2] + (map[i][j] == '#' ? -2 : 0));
        }
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        memset(visited, -1, sizeof(visited));
        cin >> H >> W;
        int idx = 0;
        start[idx] = {0, 0};
        for(int i = 0; i <= H + 1; i++) {
            for(int j = 0; j <= W + 1; j++) {
                // map 의 가장자리에 가상의 길 추가
                if(i == 0 || i == H + 1 || j == 0 || j == W + 1) {
                    map[i][j] = '.';
                    continue;
                }
                cin >> map[i][j];
                if(map[i][j] == '$') {
                    start[++idx] = {i, j};
                }
            }
        }
        cout << solve() << '\n';
    }
    return 0;
}