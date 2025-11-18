// https://www.acmicpc.net/problem/16572
// Pixel Triangles
// dp

#include <iostream>
#include <algorithm>
using namespace std;
int N, map[2001][2001], cnt = 0;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0, a, b, c; i < N; i++) {
        cin >> a >> b >> c;
        map[a][b] = max(map[a][b], c);
    }
    for(int i = 1; i <= 2000; i++) {
        for(int j = 1; j <= 2000; j++) {
            map[i][j] = max(map[i][j], max(map[i - 1][j] - 1, map[i][j - 1] - 1));
            if(map[i][j]) {
                cnt++;
            }
        }
    }
    cout << cnt;
    return 0;
}