// https://www.acmicpc.net/problem/1072
// 게임
// 이분탐색 or 수학
// 프로그래밍적으론 이분탐색이 적합

// 이분탐색

#include <iostream>
#define MAX 1000000000
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    long long X, Y, Z;
    cin >> X >> Y;
    Z = 100 * Y / X;
    if(Z >= 99) {
        cout << -1;
        return 0;
    }
    int left = 0, right = MAX;
    while(left <= right) {
        int mid = (left + right) / 2;
        int cur_Z = (Y + mid) * 100 / (X + mid);
        if(cur_Z > Z) right = mid - 1; // mid 보다 더 많은 횟수를 이겨야 승률을 높일 수 있음
        else left = mid + 1; // mid 보다 더 적은 수를 이겨도 승률을 높일 수 있음
    }
    cout << left;
    return 0;
}

// 단순 수학적 풀이

// #include <iostream>
// using namespace std;

// int main() {
//     long long X, Y;
//     cin >> X >> Y;
//     long long Z = 100 * Y / X;
//     if(Z >= 99) {
//         cout << -1;
//         return 0;
//     }
//     double k = (double)((Z + 1) * X - 100 * Y) / (99 - Z);
//     cout << ((int)k == k ? (int)k : (int)k + 1);
//     return 0;
// }