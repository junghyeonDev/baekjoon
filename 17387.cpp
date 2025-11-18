// https://www.acmicpc.net/problem/17387
// 선분 교차 2
// 선분 교차 판정
// 외적을 통해 ccw => 교차 판정, 두 선분이 한 직선 위에 있는 경우에는 분기하여 포개어 지는지 판정

#include <iostream>
#include <algorithm>
using namespace std;

int ccw(pair<long long,long long> p1, pair<long long,long long> p2, pair<long long,long long> p3) {
    long long S = p1.first * p2.second + p2.first * p3.second + p3.first * p1.second - (p2.first * p1.second + p3.first * p2.second + p1.first * p3.second);
    if(S > 0) return 1;
    if(S == 0) return 0;
    return -1;
}

bool is_intersect(pair<long long,long long> p1, pair<long long,long long> p2, pair<long long,long long> p3, pair<long long,long long> p4) {
    int line1_ccw = ccw(p1, p2, p3) * ccw(p1, p2, p4);
    int line2_ccw = ccw(p3, p4, p1) * ccw(p3, p4, p2);
    if(line1_ccw == 0 && line2_ccw == 0) {
        if(p1 > p2) swap(p1, p2);
        if(p3 > p4) swap(p3, p4);
        return p3 <= p2 && p1 <= p4;
    }
    return line1_ccw <= 0 && line2_ccw <= 0;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    pair<long long,long long> p[4];
    for(int i = 0; i < 4; i++) {
        cin >> p[i].first >> p[i].second;
    }
    cout << is_intersect(p[0], p[1], p[2], p[3]);
    return 0;
}