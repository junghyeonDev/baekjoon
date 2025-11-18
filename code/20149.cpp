// https://www.acmicpc.net/problem/20149
// 선분 교차 3
// 선분 교차 판정, 교점 출력
// 참고 : https://wjs7347.tistory.com/17

#include <iostream>
#include <algorithm>
using namespace std;

void find_intersection(pair<long long,long long> p1, pair<long long,long long> p2, pair<long long,long long> p3, pair<long long,long long> p4) {
    long long denominator = (p1.first - p2.first) * (p3.second - p4.second) - (p1.second - p2.second) * (p3.first - p4.first);
    if(denominator == 0) { // 평행
        if(p2 == p3 && p1 <= p3) { // 교점이 하나
            printf("%lld %lld", p2.first, p2.second);
        }
        if(p4 == p1 && p3 <= p1) { // 교점이 하나
            printf("%lld %lld", p4.first, p4.second);
        }
        // 나머지 경우는 교점이 무한히 존재하므로 출력x
        return;
    }
    // 교점 존재 및 출력
    long long x = (p1.first * p2.second - p1.second * p2.first) * (p3.first - p4.first) - (p1.first - p2.first) * (p3.first * p4.second - p3.second * p4.first);
    long long y = (p1.first * p2.second - p1.second * p2.first) * (p3.second - p4.second) - (p1.second - p2.second) * (p3.first * p4.second - p3.second * p4.first);
    printf("%.9f %.9f", (double)x / denominator, (double)y / denominator);
}

int ccw(pair<long long,long long> p1, pair<long long,long long> p2, pair<long long,long long> p3) {
    long long S = p1.first * p2.second + p2.first * p3.second + p3.first * p1.second - (p2.first * p1.second + p3.first * p2.second + p1.first * p3.second);
    if(S > 0) return 1;
    if(S == 0) return 0;
    return -1;
}

void solve(pair<long long,long long> p1, pair<long long,long long> p2, pair<long long,long long> p3, pair<long long,long long> p4) {
    int line1_ccw = ccw(p1, p2, p3) * ccw(p1, p2, p4);
    int line2_ccw = ccw(p3, p4, p1) * ccw(p3, p4, p2);
    if(line1_ccw == 0 && line2_ccw == 0) { // 평행 혹은 각 선분의 끝 점이 맞닿아 있을 때
        if(p1 > p2) swap(p1, p2);
        if(p3 > p4) swap(p3, p4);
        if(p3 <= p2 && p1 <= p4) { // 교차점 존재, 무한히 존재할 수 있음
            cout << 1 << '\n';
            find_intersection(p1, p2, p3, p4);
        } else { // 두 선분이 평행하지만 떨어져있음
            cout << 0 << '\n';
        }
        return;
    }
    if(line1_ccw <= 0 && line2_ccw <= 0) { // 교차 혹은 한 점이 다른 선분의 중간에 존재
        cout << 1 << '\n';
        find_intersection(p1, p2, p3, p4);
    } else { // 교차x
        cout << 0 << '\n';
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    pair<long long,long long> p[4];
    for(int i = 0; i < 4; i++) {
        cin >> p[i].first >> p[i].second;
    }
    solve(p[0], p[1], p[2], p[3]);
    return 0;
}