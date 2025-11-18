// https://www.acmicpc.net/problem/3297
// POLYGON
// 볼록 껍질, dp
// 주어진 정점과 원점으로 만들 수 있는 볼록 껍질 중 max vertex 출력
// 원점에 대해 반시계 방향 정렬 후 graham scan 의 first, second 아이디어와 동일하게
// 새로운 정점을 추가하여도 볼록함이 유지된다면 dp 에 저장
// 원점으로 돌아올 때까지 탐색 후 최댓값 출력

#include <iostream>
#include <algorithm>
using namespace std;

struct Point {
    int x, y;
};

int N, dp[101][101], result;
Point points[101];

int ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

int dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.y == p2.y ? p1.x < p2.x : p1.y < p2.y; // (y,x) 오름차순 정렬
}

bool cmp_ccw(const Point &p1, const Point &p2) {
    int cp = ccw(points[0], p1, p2); // 기준 : points[0]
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
    N++;
    points[0] = {0, 0}; // Origin 추가
    for(int i = 1; i < N; i++) {
        cin >> points[i].x >> points[i].y;
    }
    // sort(points, points + N, cmp); // 문제 조건에 의해 points[0] 은 {0,0} 고정
    sort(points + 1, points + N, cmp_ccw);
    for(int i = 1; i < N; i++) {
        dp[0][i] = 1; // dp[i][0] 까지 돌아오므로 1 시작
    }
    for(int second = 0; second < N; second++) {
        for(int first = second + 1; first < N; first++) {
            for(int vertex = first + 1; vertex <= N; vertex++) {
                // 기존의 dp[second][first] 가 유효하다면(존재한다면, dp[second][first] != 0)
                if(dp[second][first] == 0) {
                    continue;
                }
                // first 이후의 vertex 가 second, first 에 이어 추가되었을 때 볼록한 지 ccw 확인 후 추가
                if(ccw(points[second], points[first], points[vertex % N]) > 0) {
                    dp[first][vertex % N] = max(dp[first][vertex % N], dp[second][first] + 1);
                }
            }
        }
    }
    for(int i = 2; i < N; i++) {
        result = max(result, dp[i][0]);
    }
    cout << result;
    return 0;
}