// https://www.acmicpc.net/problem/4181
// Convex Hull
// 볼록 껍질
// 그라함 스캔에서 정렬 부분만 구현
// 동일한 직선 위의 모든 점을 출력하기 위해 cmp_ccw 함수 수정
// 마지막 직선 상의 점만 뒤집는 방법도 존재

#include <iostream>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
};

int N, len;
Point points[100000];

long long ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x; // (x,y) 오름차순 정렬
}

bool cmp_ccw(const Point &p1, const Point &p2) {
    long long cp = ccw(points[0], p1, p2); // 기준 : points[0]
    if(cp == 0) { // 일직선 위에 세 점이 있는 경우
        // 기존 : 가까운 것 우선
        // y 가 같으면 x 작은 것, 다르면 y 큰 것
        return (p1.y == p2.y ? p1.x < p2.y : p1.y > p2.y);
    }
    return cp > 0;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        long long x, y;
        char in;
        cin >> x >> y >> in;
        if(in == 'Y') {
            points[len++] = {x, y};
        }
    }
    sort(points, points + len, cmp);
    sort(points + 1, points + len, cmp_ccw);
    cout << len << '\n';
    for(int idx = 0; idx < len; idx++) {
        cout << points[idx].x << ' ' << points[idx].y << '\n';
    }
    return 0;
};