// https://www.acmicpc.net/problem/2942
// 퍼거슨과 사과
// 유클리드 호제법
// GCD 의 약수 완전 탐색

#include <iostream>
#include <algorithm>
using namespace std;

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int R, G;
    cin >> R >> G;
    int GCD = gcd(min(R, G), max(R, G));
    for(int i = 1; i * i <= GCD; i++) {
        if(GCD % i == 0) {
            cout << i << ' ' << R / i << ' ' << G / i << '\n';
            if(i * i != GCD) {
                int n = GCD / i;
                cout << n << ' ' << R / n << ' ' << G / n << '\n';
            }
        }
    }
    return 0;
}