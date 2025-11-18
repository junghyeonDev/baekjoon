// https://www.acmicpc.net/problem/10790
// 달리기(Pipe Stream)
// 수학
// TODO : 재미있는 문제인 듯 하니 언젠가 다시 풀어보도록 하자
// HINT : v-t 그래프에서 v in [v1,v2], vt <= l 인 영역에서 격자점 => 최소 깊이의 이진 트리 => 선형 탐색
// k : 특정 지점을 확인 횟수
// k 번의 확인을 했을 때
// v(k) : 속도 범위의 상한, [v1,v(k)]
// n(k) : [v1,v(k)] 가 나누어(split, divide)질 수 있는 범위의 수
// vf(k) : 다음 번에 확인할 수 있는 최대 속도
// nf(k) : vf(k) 를 확인하였을 때, v(k) > vf(k) + t 이면 
//         [vf(k) + t, v(k)] 범위에 대해 확인 필요, 해당 범위가 나누어질 수 있는 범위의 수
// v(k), n(k), vf(k), nf(k) 에 대해 점화식을 세우고
// n(k) <= 0 이면 impossible, t * n(k) >= v(k) - v1 이면 k

#include <iostream>
#include <cmath>
using namespace std;
int T, l, v1, v2, t, s;
bool impossible;

int solve(double l, double v1, double v2, double t, double s) {
    double v, vf, n, nf;
    int k;
    v = v2, n = 1, k = 0; // initial value
    while(true) {
        if(n <= 0) {
            impossible = true;
            return 0;
        }
        vf = l / (s * (k + 1));
        nf = ceil(max((v - vf - t), 0.0) / t);
        if(t * n >= v - v1) {
            return k;
        }
        v = v - nf * t; // v(k + 1)
        n = 2 * (n - nf); // n(k + 1)
        k++;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int tc = 0; tc < T; tc++) {
        impossible = false;
        cin >> l >> v1 >> v2 >> t >> s;
        int res = solve(l, v1, v2, t, s);
        if(impossible) {
            cout << "impossible" << '\n';
            continue;
        }
        cout << res << '\n';
    }
    return 0;
}