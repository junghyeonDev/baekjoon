// https://www.acmicpc.net/problem/1708
// 볼록 껍질
// 기하학, 볼록 껍질, 그라함 스캔(Graham Scan) 알고리즘

#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
};

int N;
Point points[100000];
stack<int> s;

long long ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

long long dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.y == p2.y ? p1.x < p2.x : p1.y < p2.y; // (y,x) 오름차순 정렬
}

bool cmp_ccw(const Point &p1, const Point &p2) {
    long long cp = ccw(points[0], p1, p2); // 기준 : points[0]
    if(cp == 0) { // 일직선 위에 세 점이 있는 경우
        return dist(points[0], p1) < dist(points[0], p2); // 가까운 점 먼저
    }
    return cp > 0;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> points[i].x >> points[i].y;
    }
    sort(points, points + N, cmp); // (y,x) 오름차순 정렬 후 points[0] 기준으로 설정
    sort(points + 1, points + N, cmp_ccw); // 1 ~ (N - 1) 에 대해 반시계 방향 정렬
    s.push(0);
    s.push(1);
    for(int i = 2; i < N; i++) {
        while(s.size() >= 2) { // ccw > 0 일 때까지 first 제거
            int first = s.top();
            s.pop(); // first 제거
            int second = s.top();
            if(ccw(points[second], points[first], points[i]) > 0) { // 조건 만족하면
                s.push(first); // 다시 first push 후 break
                break;
            }
            // ccw <= 0 이면 ccw > 0 가 될 때까지 while 문 반복
        }
        s.push(i);
    }
    cout << s.size();
    return 0;
}