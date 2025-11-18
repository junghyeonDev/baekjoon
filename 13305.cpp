// https://www.acmicpc.net/problem/13305
// 주유소
// 그리디

#include <iostream>
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N;
int dist[100000], price[100001];
long long int cost;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        cin >> dist[i];
    }
    for(int i = 0; i < N; i++) {
        cin >> price[i];
    }

    int cur = 0, cur_price = price[0];
    while(cur < N) {
        cur_price = MIN(cur_price, price[cur]);
        cost += (long long int)cur_price * dist[cur];
        cur++;
    }
    cout << cost;
    return 0;
}