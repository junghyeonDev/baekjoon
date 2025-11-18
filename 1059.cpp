// https://www.acmicpc.net/problem/1059
// 좋은 구간
// 수학, 구현, 정렬

#include <iostream>
#include <algorithm>
using namespace std;
int L, S[50], n;
int from, to;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> L;
    for(int i = 0; i < L; i++) cin >> S[i];
    cin >> n;
    sort(S, S + L);
    for(int i = 0; to < n; i++) {
        from = to;
        to = S[i];
    }
    if(to == n) {
        cout << 0;
    } else {
        cout << (n - from) * (to - n) - 1;
    }
    return 0;
}