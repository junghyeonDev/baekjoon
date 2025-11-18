// https://www.acmicpc.net/problem/1041
// 주사위
// 그리디
//   3
// 4 0 1 5
//   2

#include <iostream>
#include <algorithm>
#define INF 1000
using namespace std;
long long N, num[6];
long long one_plane, two_plane, three_plane;
long long sum_plane[3] = {INF, INF, INF};
int base[2] = {0, 5};
int beside[4][2] = {{2,1}, {1,3}, {3,4}, {4,2}};

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < 6; i++) {
        cin >> num[i];
    }
    if(N == 1) {
        long long sum = 0, m = 0;
        for(int i = 0; i < 6; i++) {
            sum += num[i];
            m = max(m, num[i]);
        }
        cout << sum - m;
        return 0;
    }
    for(int i = 0; i < 6; i++) {
        sum_plane[0] = min(sum_plane[0], num[i]);
    }
    for(int i = 0; i < 6; i++) {
        for(int j = 0; j < 6; j++) {
            if(i == j || i + j == 6 - 1) {
                continue;
            }
            sum_plane[1] = min(sum_plane[1], num[i] + num[j]);
        }
    }
    for(int i = 0; i < 2; i++) {
        for(int j = 0; j < 4; j++) {
            sum_plane[2] = min(sum_plane[2], num[base[i]] + num[beside[j][0]] + num[beside[j][1]]);
        }
    }
    three_plane = 4;
    two_plane = (N - 1) * 4 + (N - 2) * 4;
    one_plane = (N - 2) * (5 * N - 6);
    cout << one_plane * sum_plane[0] + two_plane * sum_plane[1] + three_plane * sum_plane[2];
    return 0;
}