// https://www.acmicpc.net/problem/13977
// 이항 계수와 쿼리
// 모듈로 곱셈 역원, 페르마의 소정리, 분할 정복을 이용한 거듭제곱

#include <iostream>
#define MAX 4'000'000
#define MOD 1'000'000'007LL
using namespace std;
int T, N, K;
long long factorial[MAX + 1];

// return (a^b) % MOD
long long power(long long a, long long b) {
    if(b == 0) {
        return 1;
    }
    long long half = power(a, b / 2);
    if(b % 2 == 0) {
        return half * half % MOD;
    }
    return half * half % MOD * a % MOD;
}

// return (N combination K) % MOD
long long combination(int N, int K) {
    return factorial[N] * power(factorial[N - K] * factorial[K] % MOD, MOD - 2) % MOD;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    factorial[0] = 1;
    for(int i = 1; i <= MAX; i++) {
        factorial[i] = (factorial[i - 1] * i) % MOD;
    }
    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> N >> K;
        cout << combination(N, K) << '\n';
    }
    return 0;
}