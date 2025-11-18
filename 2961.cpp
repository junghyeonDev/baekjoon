// https://www.acmicpc.net/problem/2961
// 도영이가 만든 맛있는 음식
// 브루트포스, 비트마스킹, 백트래킹
// 1 << 10 가지 경우 완전 탐색

#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, A[10], B[10], res = 1e9;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> A[i] >> B[i];
    }
    for(int bit = 1; bit < (1 << N); bit++) {
        int multi_A = 1, sum_B = 0;
        for(int i = 0; i < N; i++) {
            if(bit & (1 << i)) {
                multi_A *= A[i];
                sum_B += B[i];
            }
        }
        res = min(res, abs(multi_A - sum_B));
    }
    cout << res;
    return 0;
}