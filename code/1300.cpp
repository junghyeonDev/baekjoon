// https://www.acmicpc.net/problem/1300
// K번째 수
// 이분 탐색

#include <iostream>
#include <algorithm>
using namespace std;
int N, K;

int solve() {
    int l = 1, r = K;
    while(l <= r) {
        int mid = (l + r) / 2;
        int cnt = 0;
        for(int i = 1; i <= N; i++) {
            cnt += min(N, mid / i);
        }
        if(cnt >= K) {
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return l;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    cout << solve();
    return 0;
}