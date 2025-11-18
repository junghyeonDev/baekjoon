// https://www.acmicpc.net/problem/1046
// 그림자
// 

// 영역을 8개로 나눔 : 광원에 대해 상,하,좌,우,대각선4군데(각 영역마다 그림자or빛 판정에 사용되는 꼭짓점이 달라짐)
// 어찌저찌 shadow_start, shadow_end(map끝or다른벽) 구해냄(이것도 영역별로)
//  - 일단, shadow_start 는 벽(x,y)에 대해 광원에 대한 |가로차이|+|세로차이|가 작은 순으로 어느 영역인지에 따라 shadow_start 구함, 구하면서도 그림자영역인지 확인해야함
//  - (아이디어만 참고), 수학적으로는 광원과 shadow_start가 있으면 shadow_end 를 구할 수 있음
// shadow 판정 : shadow_start 와 shadow_end 를 지나는 선이 영역(x,y)의 판정에 사용하는 두 꼭짓점과 광원을 잇는 선이 교차되는지 기울기로(수학적으로 잘 식을 세우면 될듯)
//            : 영역의 꼭짓점 중 두 개와 광원 사이 기울기 및 가장 가까운 두 shadow_line(shadow_start+end) 필요
//            : shadow_line 은 "그림자가 시작하고 끝나는 두 점" 보다 기울기를 구성하는 가로 및 세로 길이가 정확도 측면에서 좋을듯
//            : 그럼 애매한 영역을 그룹화하는 개념에서 직접적으로 영역을 나누기보다 "그림자 시작점 + 가로,세로(부호 or direction(0~7) 존재)" 로 그림자 넓이를 계산하면서 같이 visited도 처리하면될듯
//  - 완전히 빛인 영역 혹은 그림자인 영역 판정가능
//  - 애매한 영역을 서로 그룹화, 그룹 : (아마도)하나의 삼각형 형태의 빛 or 그림자 영역을 가짐, 오차 작게 너비계산 가능

// (참고) 광원과 영역(x,y)의 네 꼭짓점 중 하나 사이의 기울기는 항상 (2m+1)/(2n+1) (m,n는 정수) 형태, 불가능한 기울기 존재(ex, 2/3 등)
//        -> 위 내용이 하나의 영역(1*1크기)이 서로 다른 두 shadow_line 가 통과할 수 없음을 의미하는가? 그렇다고 생각중(아님, 광원으로부터 먼 벽에 의한 그림자의 경우 가능)

#include <iostream>
#include <vector>
#include <queue> // priority_queue for wall
using namespace std;

typedef struct point {
    int x, y;
} Point;

typedef struct wall {
    Point p;
    bool operator<(const struct wall& w) const {
        return (p.x + p.y) > (w.p.x + w.p.y);
    }
} Wall;

typedef struct vertex {
    Point p;
    int direction; // 0 ~ 7
} Vertex;

typedef struct shadow_line {
    Vertex shadow_start;
    int del_x, del_y; // TODO : 자체 부호가 존재하거나 direction을 따로 추가
} Shadow_line;

typedef struct shadow {
   Shadow_line from, to;
} Shadow;

int N, M, map[51][51], visited[51][51];
int dx[8] = {0, -1, -1, -1, 0, 1, 1, 1}; // 8개 영역, 우측 방향에서 45도 씩 반시계 방향
int dy[8] = {1, 1, 0, -1, -1, -1, 0 ,1}; // 8개 영역, 우측 방향에서 45도 씩 반시계 방향
// d 영역의 Point (x,y) 에 대해 광원과의 기울기를 slope_point, 광원과 determining_direction[d][0,1]
// 사이의 기울기를 각각 slope1, slope2 라 할 때, slope1 < slope && slope < slope2
int determining_direction[8][2] = {{5, 3}, {7, 3}, {7, 5}, {1, 5}, {1, 7}, {3, 7}, {1, 3}, {5, 1}};
double shadow_area;
Point light = {-1, -1};
vector<Shadow> shadow[8]; // first shadow 이상 second shadow 이하 일 시 shadow
vector<Shadow_line> shadow_group;
priority_queue<Wall> walls;

int get_area_index(Point p) { // p 가 속하는 영역의 index 를 반환(0~7), p != light
    int unit_del_x = p.x - light.x;
    int unit_del_y = p.y - light.y; // +-1로 변경
    unit_del_x = unit_del_x > 0 ? 1 : (unit_del_x == 0 ? 0 : -1);
    unit_del_y = unit_del_y > 0 ? 1 : (unit_del_y == 0 ? 0 : -1);
    if(unit_del_x == 0) {
        return 2 - unit_del_y * 2; // 0 or 4
    }
    return 2 * unit_del_x + 4 + (unit_del_x > 0 ? (1) : (-1)) * unit_del_y; // 2 or 6 에서 +-1 or 0
}

// 
void calculate_with_shadow_start(Vertex shadow_start) {
    // shadow_start 로 광원 사이 직선그어서
    // 해당 직선이 지나가는 혹은 관련된 영역 전부 visit 및 그림자 계산

    // Shadow_line line = {shadow_start};
    int del_x = 2 * (shadow_start.p.x - light.x) + dx[shadow_start.direction];
    int del_y = 2 * (shadow_start.p.y - light.y) + dy[shadow_start.direction];
    printf("shadow_line slope : (%d)/(%d)\n", del_y, del_x);
    vector<Point> piercing; // test
    Point cur = shadow_start.p; // test
}

void determine_shadow(Wall w) {
    int area_index = get_area_index(w.p);
    int direction[2] = {determining_direction[area_index][0], determining_direction[area_index][1]};
    Vertex v0 = {w.p, direction[0]};
    Vertex v1 = {w.p, direction[1]};
    printf("(%d,%d), area : %d\n", w.p.x, w.p.y, area_index);
    // w 가 이미 그림자이면 pass
    calculate_with_shadow_start(v0);
    calculate_with_shadow_start(v1);
    shadow[area_index].push_back({{v0, 0, 0}, {v1, 0, 0}}); // v0, v1 에 대한 기울기 slope0 ~ slope1 는 그림자 영역
}

void sub_shadow(int len, int del_x, int del_y) { // 밝은 부분이 삼각형인 경우, 이것만 써서 가능할듯?

}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            char c;
            cin >> c;
            if(c == '*') { // 광원
                light.x = i;
                light.y = j;
                visited[i][j] = 2;
            } else if(c == '#') { // 벽
                walls.push({{i, j}});
                visited[i][j] = 1;
            }
            map[i][j] = c == '#'; // '#' -> 1, 나머지 -> 0
        }
    }
    if(light.x == -1 && light.y == -1) {
        cout << shadow_area;
        return 0;
    }
    while(!walls.empty()) { // 광원으로 부터 가까운 벽부터 shadow 판정
        Wall w = walls.top();
        walls.pop();
        determine_shadow(w);
    }
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            if(!visited[i][j] && ("TODO:빛영역이면")) {
                shadow_area -= 1;
            }
        }
    }
    cout << shadow_area;
    return 0;
}