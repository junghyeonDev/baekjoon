// https://www.acmicpc.net/problem/2254
// 감옥 건설
// 기하학, 볼록 다각형 내부의 점 판정, 볼록 껍질, 그라함 스캔(Graham Scan) 알고리즘

#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
};

int N, left_points, result, used[1000];
Point jail, points[1000];

istream& operator>> (istream &is, Point &p) {
    is >> p.x >> p.y;
    return is;
}

long long ccw(const Point &p1, const Point &p2, const Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

long long dist(const Point &p1, const Point &p2) {
    return (long long)(p1.x - p2.x) * (p1.x - p2.x) + (long long)(p1.y - p2.y) * (p1.y - p2.y);
}

bool cmp(int &n1, int &n2) {
    Point &p1 = points[n1], &p2 = points[n2];
    return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x; // (x,y) 오름차순 정렬
    // return p1.y == p2.y ? p1.x < p2.x : p1.y < p2.y; // (y,x) 오름차순 정렬
}

static Point pst; // 반시계 정렬 기준
bool cmp_ccw(int &n1, int &n2) {
    Point &p1 = points[n1], &p2 = points[n2];
    long long cp = ccw(pst, p1, p2); // 기준 : pst
    if(cp == 0) { // 일직선 위에 세 점이 있는 경우
        return dist(pst, p1) < dist(pst, p2); // 가까운 점 먼저
    }
    return cp > 0;
}

bool is_inside(vector<int> &v) {
    int unit_cp = ccw(points[v[v.size() - 1]], points[v[0]], jail) > 0 ? 1 : -1;
    for(int i = 0; i < v.size() - 1; i++) {
        long long cur_cp = ccw(points[v[i]], points[v[i + 1]], jail);
        if(unit_cp * cur_cp < 0) {
            return false;
        }
    }
    return true;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> jail;
    left_points = N;
    for(int i = 0; i < N; i++) {
        cin >> points[i];
    }
    while(left_points >= 3) {
        vector<int> v;
        for(int i = 0; i < N; i++) {
            if(!used[i]) {
                v.push_back(i);
            }
        }
        sort(v.begin(), v.end(), cmp);
        pst = points[v[0]]; // 기준 설정
        sort(v.begin() + 1, v.end(), cmp_ccw);
        stack<int> s;
        s.push(v[0]);
        s.push(v[1]);
        for(int i = 2; i < v.size(); i++) {
            while(s.size() >= 2) {
                int first = s.top();
                s.pop();
                int second = s.top();
                if(ccw(points[second], points[first], points[v[i]]) > 0) {
                    s.push(first);
                    break;
                }
            }
            s.push(v[i]);
        }
        vector<int> s_to_v;
        left_points -= s.size();
        while(!s.empty()) {
            used[s.top()] = 1;
            s_to_v.push_back(s.top());
            s.pop();
        }
        if(is_inside(s_to_v)) {
            result++;
        } else {
            break;
        }
    }
    cout << result;
    return 0;
}