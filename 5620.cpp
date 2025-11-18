// https://www.acmicpc.net/problem/5620
// 가장 가까운 두 점의 거리
// 스위핑
// 2261번(가장 가까운 두 점)과 동일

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