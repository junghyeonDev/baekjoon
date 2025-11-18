// https://www.acmicpc.net/problem/1011
// Fly me to the Alpha Centauri
// 수학

// 규칙 찾아서 수학 풀이
// 1 - 1
// 2 - 1 1
// 3 - 1 1 1
// 4 - 1 2 1
// 5 - 1 2 1 1
// 6 - 1 2 2 1
// 7 - 1 2 2 1 1
// 8 - 1 2 2 2 1
// 9 - 1 2 3 2 1
// 10 - 1 2 3 2 1 1
// 11 - 1 2 3 2 2 1
// 12 - 1 2 3 3 2 1
// 13 - 1 2 3 3 2 1 1
// 14 - 1 2 3 3 2 2 1
// 15 - 1 2 3 3 3 2 1
// 16 - 1 2 3 4 3 2 1
// 17 - 1 2 3 4 3 2 1 1

#include <iostream>
#include <cmath>
using namespace std;
long long int x, y;
int T;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int tc = 0; tc < T; tc++) {
        cin >> x >> y;
        long long int dist = y - x;
        long long int n = sqrt(dist);
        if(dist > n * n + n) { // y,x,dist 자체는 int 내 지만 n*n이 int 을 벗어남
            n++;
        }
        if(dist > n * n) {
            cout << 2 * n << '\n';
        } else {
            cout << 2 * n - 1 << '\n';
        }
    }
    return 0;
}