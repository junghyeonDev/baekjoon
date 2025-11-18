// https://www.acmicpc.net/problem/13172
// Σ
// 유클리드 호제법(gcd, Euclidean Alogrithm)
// 확장 유클리드 알고리즘(xGCD, Extended Euclidean Alogrithm)
// 모듈러 역원(Modular Inverse)

// 페르마 소정리(Fermat's little theorem)
// 이용 시 b^(-1)X ≡ b^(1000000007 - 2) (mod 1000000007) -> 분할 정복

#include <iostream>
#define MOD 1000000007
using namespace std;
int M;
long long int result;

// 유클리드 호제법(or 알고리즘)
int gcd(int a, int b) { // a >= b
    if(b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// 확장 유클리드 알고리즘(xGCD, Extended Euclidean Alogrithm)
// return {gcd, {x, y}}, ax + by = gcd
pair<int,pair<int,int>> xGCD(int a, int b) {
    if(b == 0) {
        return {a, {1, 0}};
    }
    pair<int,pair<int,int>> p = xGCD(b, a % b);
    int g, x2, y2;
    g = p.first;
    x2 = p.second.first;
    y2 = p.second.second;
    return {g, {y2, x2 - (a / b) * y2}};
}

int mod_inverse(int n, int mod) {
    pair<int,pair<int,int>> EEA = xGCD(n, mod);
    if(EEA.first > 1) {
        return -1; // 존재x
    }
    return (EEA.second.first + mod) % mod; // 양수 보장
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> M;
    for(int i = 0; i < M; i++) {
        int N, S;
        cin >> N >> S;
        result += ((long long int)S * mod_inverse(N, MOD)) % MOD;
        result %= MOD;
    }
    cout << result;
    return 0;
}