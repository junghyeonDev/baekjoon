// https://www.acmicpc.net/problem/7420
// 맹독 방벽
// 볼록 껍질

#include <iostream>
#include <cmath>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    int x, y;
    Point operator+(Point &p) {
        return {x + p.x, y + p.y};
    }
    Point operator-(Point &p) {
        return {x - p.x, y - p.y};
    }
};

int N, L;
Point points[1001];
vector<int> convex_hull;
double length;

int ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

double dist(const Point &p1, const Point &p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x; // (x,y) 오름차순 정렬
}

bool cmp_ccw(const Point &p1, const Point &p2) {
    int cp = ccw(points[0], p1, p2); // 기준 : points[0]
    if(cp == 0) { // 일직선 위에 세 점이 있는 경우
        return dist(points[0], p1) < dist(points[0], p2); // 가까운 점 먼저
    }
    return cp > 0;
}

void graham_scan() {
    sort(points, points + N, cmp);
    sort(points + 1, points + N, cmp_ccw);
    stack<int> s;
    s.push(0);
    s.push(1);
    for(int i = 2; i < N; i++) {
        while(s.size() >= 2) {
            int first = s.top();
            s.pop();
            int second = s.top();
            if(ccw(points[second], points[first], points[i]) > 0) {
                s.push(first);
                break;
            }
        }
        s.push(i);
    }
    while(!s.empty()) {
        convex_hull.push_back(s.top());
        s.pop();
    }
    reverse(convex_hull.begin(), convex_hull.end());
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> L;
    for(int i = 0; i < N; i++) {
        cin >> points[i].x >> points[i].y;
    }
    graham_scan();
    int H = convex_hull.size();
    for(int i = 0; i < H; i++) {
        length += dist(points[convex_hull[i]], points[convex_hull[(i + 1) % H]]);
    }
    length += 2 * 3.141562 * L;
    cout << int(round(length));
    return 0;
}