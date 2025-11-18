// https://www.acmicpc.net/problem/3679
// 단순 다각형
// 볼록 껍질
// 그라함 스캔에서 정렬만 + 마지막 점과 기준점 사이의 직선 위의 점들만 reverse
// 원래 백준은 출력 마지막의 공백, '\n'이 AC 에 영향을 미치지 않지만
// 분 문제의 스페셜 저지는 그렇지 않았음

#include <iostream>
#include <algorithm>
using namespace std;

struct Point {
    int idx, x, y;
};

int T, N;
Point points[100000];

int ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x; // (x,y) 오름차순 정렬
}

int dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp_ccw(const Point &p1, const Point &p2) {
    int cp = ccw(points[0], p1, p2); // 기준 : points[0]
    if(cp == 0) { // 일직선 위에 세 점이 있는 경우
        return dist(points[0], p1) < dist(points[0], p2);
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
            points[i].idx = i;
            cin >> points[i].x >> points[i].y;
        }
        sort(points, points + N, cmp);
        sort(points + 1, points + N, cmp_ccw);
        // 기준점(points[0])과 마지막 점(points[N - 1])을 지나는 직선 위의 점들에 대해서는 reverse
        int len_reverse = 0;
        while(ccw(points[0], points[N - 1], points[N - 1 - len_reverse]) == 0) {
            len_reverse++;
        }
        reverse(points + N - len_reverse, points + N);
        for(int i = 0; i < N; i++) {
            cout << points[i].idx << ' ';
        }
        if(t + 1 < T) {
            cout << '\n';
        }
    }
    return 0;
};