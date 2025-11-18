// https://www.acmicpc.net/problem/9374
// 감시 카메라
// 기하학, 선분 교차 판정, 다각형의 넓이
// 시행 착오 : 꼭짓점의 개수가 N 일 때, camera 영역의 꼭짓점은 최대 N + 1 이다.
//           크게 생각하지 않고 points[1000], camera[1000] 으로 선언했는데
//           찾을 때까지 3시간 정도 걸렸다. 항상 경계 케이스를 우선 고려하자.

#include <iostream>
#include <cassert>
using namespace std;

struct Point {
    double x, y;
};

int T, N;
Point points[1000], camera[1001];

double area(int len, Point* vertex) {
    double A = 0;
    for(int i = 0; i < len; i++) {
        int j = (i + 1) % len;
        A += vertex[i].x * vertex[j].y - vertex[i].y * vertex[j].x;
    }
    return A / 2;
}

int ccw(Point &p1, Point &p2, Point &p3) {
    double cp = p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
    if(cp > 0) return 1;
    if(cp < 0) return -1;
    return 0;
}

Point get_intersection(Point p1, Point p2, Point p3, Point p4) {
    int denominator = (p1.x - p2.x) * (p3.y - p4.y) - (p1.y - p2.y) * (p3.x - p4.x);
    if(denominator == 0) {
        assert(0);
    }
    double x = ((long long)(p1.x * p2.y - p1.y * p2.x) * (p3.x - p4.x) - (long long)(p1.x - p2.x) * (p3.x * p4.y - p3.y * p4.x)) / (double)denominator;
    double y = ((long long)(p1.x * p2.y - p1.y * p2.x) * (p3.y - p4.y) - (long long)(p1.y - p2.y) * (p3.x * p4.y - p3.y * p4.x)) / (double)denominator;
    return {x, y};
}

double solve() {
    Point &p0 = points[0], &p1 = points[1];
    Point c = {p0.x + p1.x, p0.y + p1.y}; // camera

    // 오차를 줄이기 위해 scale 2배, intersection 을 위해 x,y:double    
    for(int i = 0; i < N; i++) {
        points[i].x *= 2;
        points[i].y *= 2;
    }

    // 증명 : P = {x,y} 에 대해 P' = {y,-x} 이면 vector(P'->P) = {x-y,y+x}
    Point p45 = {p1.x - p1.y + c.y, p1.y + p1.x - c.x}; // camera->p1 45도 반시계 회전한 반직선 위의 점
    Point p135 = {p0.x + p0.y - c.y, p0.y - p0.x + c.x}; // camera->p1 135도 반시계 회전한 반직선 위의 점

    int len = 0;
    camera[len++] = c;
    for(int i = 1; i < N; i++) {
        Point &pi = points[i], &pj = points[(i + 1) % N];
        // c->p45
        if(ccw(c, p45, pi) <= 0 && ccw(c, p45, pj) > 0) {
            camera[len++] = get_intersection(c, p45, pi, pj);
        }

        // p45 ~ p135 사이 영역에 속하는 vertex
        if(ccw(c, p45, pi) > 0 && ccw(c, p135, pi) <= 0) {
            camera[len++] = pi;
        }

        // c->p135
        if(ccw(c, p135, pi) <= 0 && ccw(c, p135, pj) > 0) {
            camera[len++] = get_intersection(c, p135, pi, pj);
        }
    }
    return area(len, camera) / area(N, points);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> N;
        for(int i = 0; i < N; i++) {
            cin >> points[i].x >> points[i].y;
        }
        cout.precision(10);
        cout << fixed << solve() << '\n';
    }
    return 0;
}