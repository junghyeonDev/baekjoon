// https://www.acmicpc.net/problem/1077
// 넓이
// 선분 교차, 볼록 다각형 내부의 점 판정, 볼록 껍질, 다각형의 넓이
// 선분 교차 : 20149번(선분 교차 3) 참고
// 볼록 다각형 내부의 점 판정 : O(N) 사용
// 볼록 껍질 : 교점 집합(overlap) 의 Convex Hull 계산, Graham Scan 사용
// 다각형의 넓이 : 위에서 구한 Convex Hull 에 신발끈 공식 적용

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#define INF 10000
using namespace std;

struct Point {
    double x, y;
    bool operator>(Point &p) {
        return (x == p.x ? y > p.y : x > p.x);
    }
    bool operator<=(Point &p) {
        return x <= p.x && y <= p.y;
    }
    bool operator==(Point &p) {
        return x == p.x && y == p.y;
    }
};

int N, M;
vector<Point> A, B, overlap;

void swap(Point &p1, Point &p2) {
    Point temp = p1;
    p1 = p2;
    p2 = temp;
}

int ccw(Point &p1, Point &p2, Point &p3) {
    double cp = p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
    if(cp > 0) return 1;
    if(cp < 0) return -1;
    return 0;
}

double dist(Point &p1, Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp(Point p1, Point p2) {
    return p1.y == p2.y ? p1.x < p2.x : p1.y < p2.y; // (y,x) 오름차순 정렬    
}

Point pst;
bool cmp_ccw(Point &p1, Point &p2) {
    int cp = ccw(pst, p1, p2);
    if(cp == 0) {
        return dist(pst, p1) < dist(pst, p2);
    }
    return cp > 0;
}

vector<Point> get_convex_hull(vector<Point>& shape) {
    // 문제 조건(각 볼록 다각형의 넓이는 0이 아니다)에 의해 shape.size() > 2
    // Graham Scan
    sort(shape.begin(), shape.end(), cmp); // (y,x)
    pst = shape[0]; // 기준 설정
    sort(shape.begin() + 1, shape.end(), cmp_ccw); // 반시계 방향 정렬
    int arr_stack[110] = {0}, top = 2;
    arr_stack[0] = 0;
    arr_stack[1] = 1;
    int shape_size = shape.size();
    for(int i = 2; i < shape_size; i++) {
        while(top >= 2 && ccw(shape[arr_stack[top - 2]], shape[arr_stack[top - 1]], shape[i]) <= 0) {
            top--;
        }
        arr_stack[top++] = i;
    }
    vector<Point> convex_hull;
    for(int i = 0; i < top; i++) {
        convex_hull.push_back(shape[arr_stack[i]]);
    }
    return convex_hull;
}

Point get_valid_intersection(Point &p1, Point &p2, Point &p3, Point &p4) {
    double denominator = (p1.x - p2.x) * (p3.y - p4.y) - (p1.y - p2.y) * (p3.x - p4.x);
    if(denominator == 0) {
        if(p2 == p3 && p1 <= p3) return p2;
        if(p4 == p1 && p3 <= p1) return p4;
        return {INF, INF}; // 교점 무한히 존재
    }
    double x = (p1.x * p2.y - p1.y * p2.x) * (p3.x - p4.x) - (p1.x - p2.x) * (p3.x * p4.y - p3.y * p4.x);
    double y = (p1.x * p2.y - p1.y * p2.x) * (p3.y - p4.y) - (p1.y - p2.y) * (p3.x * p4.y - p3.y * p4.x);
    return {x / denominator, y / denominator};
}

Point get_intersection(Point p1, Point p2, Point p3, Point p4) {
    int line1_ccw = ccw(p1, p2, p3) * ccw(p1, p2, p4);
    int line2_ccw = ccw(p3, p4, p1) * ccw(p3, p4, p2);
    if(line1_ccw == 0 && line2_ccw == 0) { // 평행 or 
        if(p1 > p2) swap(p1, p2);
        if(p3 > p4) swap(p3, p4);
        if(p3 <= p2 && p1 <= p4) { // 교차점 존재
            return get_valid_intersection(p1, p2, p3, p4);
        }
        return {INF, INF};
    }
    if(line1_ccw <= 0 && line2_ccw <= 0) {
        return get_valid_intersection(p1, p2, p3, p4);
    }
    return {INF, INF};
}

bool is_inside(Point &p, vector<Point> &shape) {
    bool positive = false, negative = false;
    for(int i = 0; i < shape.size(); i++) {
        int cp = ccw(shape[i], shape[(i + 1) % shape.size()], p);
        if(cp > 0) {
            positive = true;
        }
        if(cp < 0) {
            negative = true;
        }
        if(positive && negative) { // 부호 다른 경우 발생
            return false;
        }
    }
    return true;
}
double get_area(vector<Point> &convex_hull) {
    double area = 0;
    int length = convex_hull.size();
    for(int i = 0; i < length; i++) {
        area += convex_hull[i].x * convex_hull[(i + 1) % length].y;
        area -= convex_hull[i].x * convex_hull[(i - 1 + length) % length].y;
    }
    return area / 2;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        double x, y;
        cin >> x >> y;
        A.push_back({x, y});
    }
    for(int i = 0; i < M; i++) {
        double x, y;
        cin >> x >> y;
        B.push_back({x, y});
    }
    A = get_convex_hull(A); // A convex hull
    N = A.size();
    B = get_convex_hull(B); // B convex hull
    M = B.size();
    for(int i = 0; i < N; i++) { // 도형 A 와 B 의 교점 추가
        for(int j = 0; j < M; j++) {
            Point intersection = get_intersection(A[i], A[(i + 1) % N], B[j], B[(j + 1) % M]);
            if(intersection.x != INF && intersection.y != INF) {
                overlap.push_back(intersection);
            }
        }
    }
    for(int i = 0; i < N; i++) { // B 내부에 존재하는 A 의 점 추가
        if(is_inside(A[i], B)) {
            overlap.push_back(A[i]);
        }
    }
    for(int i = 0; i < M; i++) { // A 내부에 존재하는 B 의 점 추가
        if(is_inside(B[i], A)) {
            overlap.push_back(B[i]);
        }
    }
    if(overlap.size() == 0) { // A 와 B 가 겹치지 않는 경우
        cout << std::setprecision(1) << std::fixed << 0.0;
        return 0;
    }
    overlap = get_convex_hull(overlap); // 볼록 껍질 구한 후
    cout << std::setprecision(13) << std::fixed << get_area(overlap); // 넓이 계산
    return 0;
}