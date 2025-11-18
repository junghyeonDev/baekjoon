// https://www.acmicpc.net/problem/15712
// 등비수열
// 분할 정복을 이용한 거듭제곱
// 1. mod 가 소수라는 조건이 없으므로 페르마의 소정리를 사용할 수 없음
// 2. 모듈러 역원을 사용하려했으나 모듈러 역원을 구하지 못하는 경우 존재
// 3. S(n) 을 n 의 홀짝에 따라 S(n/2) 에 대해 표현하여 분할 정복

#include <iostream>
using namespace std;

long long power(long long n, long long k, long long mod) {
    if(k == 0) return 1;
    long long half = power(n, k / 2, mod);
    if(k % 2) return half * half % mod * n % mod;
    else return half * half % mod;
}

long long sum(long long r, long long n, long long mod) {
    if(n == 1) return 1;
    long long half = sum(r, n / 2, mod); // k = n / 2 에 대해 S(k)
    long long coef = (1 + power(r, n / 2, mod)) % mod; // 1 + r^k
    long long term = power(r, 2 * (n / 2), mod); // r^2k
    if(n % 2) return (half * coef % mod + term) % mod;
    else return half * coef % mod;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    long long a, r, n, mod;
    cin >> a >> r >> n >> mod;
    cout << a * sum(r, n, mod) % mod;
    return 0;
}