// https://www.acmicpc.net/problem/27529
// 양 가두기
// 스위핑
// 둘레 : 모든 양을 포함하는 변이 축과 평행한 직사각형
// 넓이 : 위 직사각형의 네 꼭짓점에서 둘레를 변화시키지 않으면서 잘라낼 수 있을 만큼 잘라냄
//  - 좌표의 범위가 -1e9 ~ 1e9 이므로 정렬 후 sweeping
// 시행 착오
//  - {3 : (0,0), (1,1), (2,2)} 와 같은 테스트 케이스에서 양이 이동할 수 있는 경로가 존재x
//    이와 같은 문제를 해결하기 위해 네 꼭짓점 중 마주보지 않는 두 꼭짓점 위치에 대해
//    넓이를 잘라낼 때 경로가 사라지지 않음을 보장하기 위해 dummy 를 추가
//     ex) (0,0) 과 (1,1) 을 토대로 (1,0) 을 잘라낼 때, (0,1) 위치에 dummy 추가
//    이후 나머지 꼭짓점에 대해서는 추가된 dummy 까지 고려

#include <iostream>
#include <algorithm>
#include <vector>
#define INF ((long long)1e9)
using namespace std;

struct Point {
    long long x, y;
};

int N;
long long fence, area;
vector<Point> sheep;
Point max_xy = {-INF, -INF}, min_xy = {INF, INF};

bool cmp_xy(const Point &p1, const Point &p2) {
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x;
}

void solve() {
    fence = 2 * (max_xy.x - min_xy.x + 1 + max_xy.y - min_xy.y + 1);
    area = (max_xy.x - min_xy.x + 1) * (max_xy.y - min_xy.y + 1);

    // 정렬 후 x 에 대해 좌 -> 우 sweeping (초기 N 마리)
    sort(sheep.begin(), sheep.end(), cmp_xy);
    long long max_y = sheep[0].y, min_y = sheep[0].y;
    for(int i = 1; i < N; i++) {
        Point cur = sheep[i];
        if(cur.y > max_y) {
            area -= ((cur.y - max_y) * (cur.x - min_xy.x));
            sheep.push_back({cur.x, max_y}); // 경로 확보를 위해 추가
            max_y = cur.y;
        }
        if(cur.y < min_y) {
            area -= ((min_y - cur.y) * (cur.x - min_xy.x));
            sheep.push_back({cur.x, min_y}); // 경로 확보를 위해 추가
            min_y = cur.y;
        }
    }

    // 재정렬 후 x 에 대해 우 -> 좌 sweeping (N + 추가된 양)
    sort(sheep.begin(), sheep.end(), cmp_xy);
    N = sheep.size(); // 좌 -> 우 sweeping 에서 경로 확보를 위해 추가된 양까지 모두 포함
    max_y = sheep[N - 1].y, min_y = sheep[N - 1].y;
    for(int i = N - 2; i >= 0; i--) {
        Point cur = sheep[i];
        if(cur.y > max_y) {
            area -= ((cur.y - max_y) * (max_xy.x - cur.x));
            max_y = cur.y;
        }
        if(cur.y < min_y) {
            area -= ((min_y - cur.y) * (max_xy.x - cur.x));
            min_y = cur.y;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        long long x, y;
        cin >> x >> y;
        sheep.push_back({x, y});
        max_xy.x = max(max_xy.x, x);
        max_xy.y = max(max_xy.y, y);
        min_xy.x = min(min_xy.x, x);
        min_xy.y = min(min_xy.y, y);
    }
    solve();
    cout << fence << ' ' << area;
    return 0;
}