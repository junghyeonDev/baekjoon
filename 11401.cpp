// https://www.acmicpc.net/problem/11401
// 이항 계수 3
// 모듈로 곱셈 역원, 페르마의 소정리, 분할 정복을 이용한 거듭제곱
// nCk = n! / ((n-k)! * k!) 에서 나눗셈에 대한 MOD 연산의 분배 법칙 성립하지 않음
// 페르마의 소정리를 적용하면
// nCk = n * (n-1) * ... * (n-k+1) * (k!)^(p-2) mod(p), p : prime number
// 아래에서 P = MOD = 1000000007

#include <iostream>
#define MOD 1000000007 // prime number
using namespace std;
int N, K;

// div-and-conquer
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

long long combination(int n, int k) {
    long long n_factor = 1, k_factor = 1;
    for(int i = 0; i < k; i++) {
        n_factor = (n_factor * (n - i)) % MOD; // n * (n-1) * ... * (n-k+1)
        k_factor = (k_factor * (i + 1)) % MOD; // (k!)^(p-2)
    }
    return n_factor * power(k_factor, MOD - 2) % MOD;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    cout << combination(N, K);
    return 0;
}