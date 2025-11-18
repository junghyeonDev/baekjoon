// https://www.acmicpc.net/problem/15824
// 너 봄에는 캡사이신이 맛있단다
// 분할 정복을 이용한 거듭제곱

#include <iostream>
#include <algorithm>
#define MOD 1'000'000'007
using namespace std;
long long N, arr[300000], res = 0;

long long _pow(long long n, long long k) {
    if(k == 0) return 1;
    long long half = _pow(n, k / 2);
    if(k % 2) return half * half % MOD * n % MOD;
    else return half * half % MOD;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++)
        cin >> arr[i];
    sort(arr, arr + N);
    for(int i = 0; i < N; i++)
        res = (res + arr[i] * (_pow(2, i) - 1) - arr[i] * (_pow(2, N - i - 1) - 1) + MOD) % MOD;
    cout << res;
    return 0;
}