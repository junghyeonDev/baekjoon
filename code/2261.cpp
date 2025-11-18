// https://www.acmicpc.net/problem/2261
// 가장 가까운 두 점
// 스위핑
// set 은 중복 제외뿐만 아니라 내부적으로 정렬된 상태를 유지함 -> lower, upper bound 활용
// 스위핑은 좌->우(x축), candidate 는 하->상(y축) 정렬을 유지하여 시간복잡도를 획기적으로 줄임
// 분할 정복으로 풀이하는 경우 좌->우 정렬 이후 mid 를 기준으로
// mid 좌우 min(min_dist(좌),min_dist(우)) 범위에서 거리 확인

#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
#include <cmath>
#define INF 1e9
using namespace std;

struct Point {
    int x, y;
    // cmp_y : (y,x) 정렬 -> set<Point> candidate
    bool operator<(const Point &p) const {
        return (y == p.y ? x < p.x : y < p.y);
    }
};

int N, result = INF;
vector<Point> v;

bool cmp_x(const Point& p1, const Point& p2) { // (x,y) 정렬 -> vector<Point> 
    return (p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x);
}

int dist(const Point& p1, const Point& p2) {
    return ((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

void sweeping() {
    sort(v.begin(), v.end(), cmp_x); // (x,y) 정렬
    int start = 0; // candidate 의 첫 번째 요소의 idx
    set<Point> candidate = {v[start]}; // 중복 제외, operator< 에 의한 (y,x) 정렬 상태 유지
    for(int i = 1; i < N; i++) {
        int x = v[i].x, y = v[i].y;
        while((v[start].x - x) * (v[start].x - x) > result) { // x 좌표 차이만으로 result 이상이므로 candidate 에서 제외
            candidate.erase(v[start++]);
        }
        int d = (int)sqrt(result) + 1;
        Point lower_point = {-10000, y - d};
        Point upper_point = {10000, y + d};
        set<Point>::iterator lower = candidate.lower_bound(lower_point);
        set<Point>::iterator upper = candidate.upper_bound(upper_point);
        for(set<Point>::iterator iter = lower; iter != upper; iter++) {
            result = min(result, dist(*iter, v[i]));
        }
        candidate.insert(v[i]);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int x, y;
        cin >> x >> y;
        v.push_back({x, y});
    }
    sweeping();
    cout << result;
    return 0;
}