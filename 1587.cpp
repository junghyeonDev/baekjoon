// https://www.acmicpc.net/problem/1587
// 이분 매칭
// 그리디

#include <iostream>
#include <algorithm>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int nA, nB, M, res = 0;
    cin >> nA >> nB >> M;
    for(int i = 0, A, B; i < M; i++) {
        cin >> A >> B;
        res = max(res, 1 + (A - 1) / 2 + (nA - A) / 2 + (B - 1) / 2 + (nB - B) / 2);
    }
    res = max(res, nA / 2 + nB / 2);
    cout << res;
    return 0;
}