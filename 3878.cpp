// https://www.acmicpc.net/problem/3878
// 점 분리
// 볼록 껍질, 선분 교차 판정, 볼록 다각형 내부의 점 판정
// 각 선분 쌍에 대해 선분 교차 판정
// 각 도형에 대해 꼭짓점의 수가 3 이상이면
// 다른 도형의 각 꼭짓점에 대해 볼록 다각형 내부의 점 판정

#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
    bool operator>(const Point &p) const {
        return x == p.x ? y > p.y : x > p.x;
    }
    bool operator<=(const Point &p) const {
        return x <= p.x && y <= p.y;
    }
};

int T, N, M;
vector<Point> black, white;

long long ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

long long dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x;
}

Point standard;
bool cmp_ccw(const Point &p1, const Point &p2) {
    long long cp = ccw(standard, p1, p2);
    if(cp == 0) {
        return dist(standard, p1) < dist(standard, p2);
    }
    return cp > 0;
}

vector<Point> graham_scan(vector<Point> &shape) {
    if(shape.size() <= 2) {
        return shape;
    }
    vector<Point> convex_hull;
    sort(shape.begin(), shape.end(), cmp);
    standard = shape[0];
    sort(shape.begin() + 1, shape.end(), cmp_ccw);
    stack<int> s;
    s.push(0);
    s.push(1);
    for(int i = 2; i < shape.size(); i++) {
        while(s.size() >= 2) {
            int first = s.top();
            s.pop();
            int second = s.top();
            if(ccw(shape[second], shape[first], shape[i]) > 0) {
                s.push(first);
                break;
            }
        }
        s.push(i);
    }
    while(!s.empty()) {
        convex_hull.push_back(shape[s.top()]);
        s.pop();
    }
    reverse(convex_hull.begin(), convex_hull.end());
    return convex_hull;
}

// p1p2 와 p3p4 의 교점이 존재하면 true 반환
bool is_intersect(Point p1, Point p2, Point p3, Point p4) {
    long long line1_ccw = ccw(p1, p2, p3) * ccw(p1, p2, p4);
    long long line2_ccw = ccw(p3, p4, p1) * ccw(p3, p4, p2);
    if(line1_ccw == 0 && line2_ccw == 0) {
        if(p1 > p2) swap(p1, p2);
        if(p3 > p4) swap(p3, p4);
        return p3 <= p2 && p1 <= p4;
    }
    return line1_ccw <= 0 && line2_ccw <= 0;
}

// p 가 shape 의 내부 혹은 위에 있으면 true 반환
bool is_inside(Point &p, vector<Point> &shape) {
    bool positive = false, negative = false;
    for(int i = 0; i < shape.size(); i++) {
        int cp = ccw(shape[i], shape[(i + 1) % shape.size()], p);
        if(cp > 0) positive = true;
        if(cp < 0) negative = true;
        if(positive && negative) {
            return false;
        }
    }
    return true;
}

bool is_separable(vector<Point> &shape1, vector<Point> &shape2) {
    int size1 = shape1.size(), size2 = shape2.size();
    // 모든 선분에 대해 선분 교차 판정
    // shape 가 점, 직선인 경우도 커버
    for(int i = 0; i < size1; i++) {
        for(int j = 0; j < size2; j++) {
            if(is_intersect(shape1[i], shape1[(i + 1) % size1], shape2[j], shape2[(j + 1) % size2])) {
                return false;
            }
        }
    }
    if(size1 <= 2 && size2 <= 2) {
        return true;
    }
    // 각 도형의 꼭짓점의 수가 3 이상이면 볼록 다각형 내부의 점 판정
    int in_shape1 = 0, in_shape2 = 0;
    if(size1 > 2) {
        for(int i = 0; i < size2; i++) {
            if(is_inside(shape2[i], shape1)) {
                // printf("(%d,%d) 가 shape1 내부에 존재\n", shape2[i].x, shape2[i].y);
                in_shape1++;
            }
        }
    }
    if(size2 > 2) {
        for(int i = 0; i < size1; i++) {
            if(is_inside(shape1[i], shape2)) {
                //printf("(%d,%d) 가 shape2 내부에 존재\n", shape1[i].x, shape1[i].y);
                in_shape2++;
            }
        }
    }
    return in_shape1 != size2 && in_shape2 != size1
        && in_shape1 == 0 && in_shape2 == 0;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        black.clear();
        white.clear();
        cin >> N >> M;
        for(int i = 0; i < N; i++) {
            Point p;
            cin >> p.x >> p.y;
            black.push_back(p);
        }
        for(int i = 0; i < M; i++) {
            Point p;
            cin >> p.x >> p.y;
            white.push_back(p);
        }
        black = graham_scan(black);
        white = graham_scan(white);
        cout << (is_separable(black, white) ? "YES" : "NO") << '\n';
    }
    return 0;
}