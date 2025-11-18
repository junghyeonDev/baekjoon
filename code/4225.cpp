// https://www.acmicpc.net/problem/4225
// 쓰레기 슈트
// 볼록 껍질, 회전하는 캘리퍼스
// 볼록 껍질을 구한 뒤, 볼록 껍질의 각 변에 대해 가장 멀리있는 점과의 거리의 최솟값을 출력

#include <iostream>
#include <algorithm>
#include <cmath>
#include <stack>
#include <vector>
#define INF 1e6
using namespace std;

struct Point {
    int x, y;
    Point operator+(Point &p) {
        return {x + p.x, y + p.y};
    }
    Point operator-(Point &p) {
        return {x - p.x, y - p.y};
    }
    double abs() {
        return sqrt(x * x + y * y);
    }
};

int N;
double result;
Point points[100];
vector<int> convex_hull;

int ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

int dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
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

void rotating_calipers() {
    int H = convex_hull.size();
    int r = 1;
    for(int l = 0; l < H; l++) {
        while(ccw(points[convex_hull[l]], points[convex_hull[(l + 1) % H]], 
                points[convex_hull[(r + 1) % H]] - points[convex_hull[r % H]] + points[convex_hull[(l + 1) % H]]) > 0) {
            r++;
        }
        double width = (double)ccw(points[convex_hull[l]], points[convex_hull[(l + 1) % H]], points[convex_hull[r % H]] + points[convex_hull[(l + 1) % H]] - points[convex_hull[l]]) / (points[convex_hull[(l + 1) % H]] - points[convex_hull[l]]).abs();
        result = min(result, width);                
    }
    return;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    for(int t = 1; ; t++) {
        convex_hull.clear();
        result = INF;
        cin >> N;
        if(N == 0) {
            break;
        }
        for(int i = 0; i < N; i++) {
            cin >> points[i].x >> points[i].y;
        }
        graham_scan();
        rotating_calipers();
        cout.precision(2);
        cout << fixed << "Case " << t << ": " << ceil(100 * result) / 100 << '\n';
    }
    return 0;
}