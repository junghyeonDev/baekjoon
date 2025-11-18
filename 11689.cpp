// https://www.acmicpc.net/problem/11689
// GCD(n, k) = 1
// 정수론, 오일러 피 함수, 오일러 파이 함수

#include <iostream>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    long long N;
    cin >> N;
    double res = N;
    for(long long i = 2; i * i <= N; i++) {
        if(N % i) continue;
        while(N % i == 0) N /= i;
        res *= (1 - (1 / (double)i));
    }
    if(N != 1) res *= (1 - (1 / (double)N));
    cout << (long long)res;
    return 0;
}