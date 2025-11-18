// https://www.acmicpc.net/problem/10254
// 고속도로
// 볼록 껍질(Graham Scan), 회전하는 캘리퍼스(Rotating Calipers)

#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
    Point operator+(Point &p) {
        return {x + p.x, y + p.y};
    }
    Point operator-(Point &p) {
        return {x - p.x, y - p.y};
    }
};

int T, N, H, result[2];
Point points[200000];

long long ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

long long dist(const Point &p1, const Point &p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp(const Point &p1, const Point &p2) {
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x; // (x,y) 오름차순 정렬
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

    cin >> T;
    for(int t = 0; t < T; t++) {
        // input
        cin >> N;
        for(int i = 0; i < N; i++) {
            cin >> points[i].x >> points[i].y;
        }
        // convex hull, graham scan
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
        // v : ccw convex hull
        vector<int> v;
        while(!s.empty()) {
            v.push_back(s.top());
            s.pop();
        }
        reverse(v.begin(), v.end());
        // rotating calipers
        H = v.size(); // size of convex hull
        long long max_dist = 0;
        int l = 0, r = 1;
        while(ccw(points[v[l]], points[v[(l + 1) % H]], points[v[(r + 1) % H]] - points[v[r]] + points[v[(l + 1) % H]]) > 0) {
            r++;
        }
        while(l < H && r < 2 * H) {
            long long cur_dist = dist(points[v[l]], points[v[r % H]]);
            // printf("l : %d, r : %d, cur_dist : %d\n", l, r, cur_dist);
            if(cur_dist > max_dist) {
                max_dist = cur_dist;
                result[0] = l;
                result[1] = r % H;
            }
            if(ccw(points[v[l]], points[v[(l + 1) % H]], points[v[r % H]] - points[v[(l + 1) % H]]) <= ccw(points[v[l]], points[v[(l + 1) % H]], points[v[(r + 1) % H]] - points[v[(l + 1) % H]])) {
                r++;
            } else {
                l++;
            }
        }
        // print result
        for(int i = 0; i < 2; i++) {
            cout << points[v[result[i]]].x << ' ' << points[v[result[i]]].y << ' ';
        }
        cout << '\n';
    }
    return 0;
}