// https://www.acmicpc.net/problem/1049
// 기타줄
// 그리디

#include <iostream>
#define MIN(x,y) ((x) < (y) ? (x) : (y))
#define INF 10000000
using namespace std;
int N, M, price = INF, set_price = INF;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int sp, p;
        cin >> sp >> p;
        set_price = MIN(set_price, sp);
        price = MIN(price, p);
    }
    set_price = MIN(set_price, 6 * price);
    cout << MIN(set_price * (N / 6) + price * (N % 6), set_price * (N / 6 + 1));
    return 0;
}