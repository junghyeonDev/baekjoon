// https://www.acmicpc.net/problem/1497
// 기타콘서트
// 비트마스킹, 브루트포스

#include <iostream>
#include <string>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, M, m[10][50], res = 1000;
    int max_song = 1; // 최소한 1개 이상의 song 필요 or 아래에서 song == 0 인 경우 continue
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        string name, song;
        cin >> name >> song;
        for(int j = 0; j < M; j++) {
            m[i][j] = song[j] == 'Y';
        }
    }
    for(int bit = 1; bit < (1 << N); bit++) {
        int song = 0;
        for(int j = 0; j < M; j++) {
            bool cur = false;
            for(int i = 0; i < N; i++) {
                if((bit & (1 << i))) {
                    cur = cur || m[i][j];
                }
            }
            if(cur) {
                song++;
            }
        }
        int cnt = 0;
        for(int i = 0; i < N; i++) {
            if(bit & (1 << i)) {
                cnt++;
            }
        }
        if(song > max_song) {
            max_song = song;
            res = cnt;
            continue;
        } else if(song == max_song) {
            res = min(res, cnt);
        }
    }
    cout << (res == 1000 ? -1 : res);
    return 0;
}