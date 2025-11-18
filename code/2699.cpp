// https://www.acmicpc.net/problem/2699
// 격자점 컨벡스헐
// 볼록 껍질
// deque 을 그라함 스캔에선 stack, 결과 출력 시 queue 로 사용
// convex hull 출력 순서
//  1. y 좌표가 가장 큰 점 중 x 가 가장 작은 점
//  2. 시계 방향

#include <iostream>
#include <deque>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
};

int T, N;
Point points[100000];
deque<int> d;

long long ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

long long dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp1(const Point &p1, const Point &p2) {
    return p1.y == p2.y ? p1.x < p2.x : p1.y > p2.y; // (y 내림차순, x 오름차순) 정렬
}

bool cmp2(const Point &p1, const Point &p2) {
    return p1.y == p2.y ? p1.x < p2.x : p1.y < p2.y; // (y,x) 오름차순 정렬
}

Point pst;
bool cmp_ccw(const Point &p1, const Point &p2) {
    long long cp = ccw(pst, p1, p2); // 기준 : pst
    if(cp == 0) {
        return dist(pst, p1) < dist(pst, p2);
    }
    return cp > 0;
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
        sort(points, points + N, cmp1); // (y 내림차순, x 오름차순) 정렬
        Point p_first = points[0];
        sort(points, points + N, cmp2); // (y,x) 오름차순 정렬
        pst = points[0];
        sort(points + 1, points + N, cmp_ccw);
        d.push_front(0);
        d.push_front(1);
        for(int i = 2; i < N; i++) {
            while(d.size() >= 2) {
                int first = d.front();
                d.pop_front();
                int second = d.front();
                if(ccw(points[second], points[first], points[i]) > 0) { // 조건 만족하면
                    d.push_front(first);
                    break;
                }
            }
            d.push_front(i);
        }
        while(points[d.front()].x != p_first.x || points[d.front()].y != p_first.y) {
            d.push_back(d.front());
            d.pop_front();
        }
        cout << d.size() << '\n';
        while(!d.empty()) {
            cout << points[d.front()].x << ' ' << points[d.front()].y << '\n';
            d.pop_front();
        }
    }
    return 0;
}