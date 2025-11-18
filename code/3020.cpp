// https://www.acmicpc.net/problem/3020
// 개똥벌레
// 누적 합(imos법)

#include <iostream>
#define MAX_N 200'000
#define MAX_H 500'000
using namespace std;
int N, H, obstacle[MAX_H + 2]; // imos법 적용
int result = MAX_N, cnt = 0;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> H;
    for(int i = 0, l; i < N; i++) {
        cin >> l;
        if(i % 2) { // 종유석
            obstacle[H - l + 1]++;
            obstacle[H + 1]--;
        } else { // 석순
            obstacle[1]++;
            obstacle[l + 1]--;
        }
    }
    for(int h = 1; h <= H; h++) {
        obstacle[h] += obstacle[h - 1];
    }
    for(int h = 1; h <= H; h++) {
        if(result >= obstacle[h]) {
            if(result == obstacle[h]) {
                cnt++;
            } else {
                result = obstacle[h];
                cnt = 1;
            }
        }
    }
    cout << result << ' ' << cnt;
    return 0;
}