// https://www.acmicpc.net/problem/1014
// 컨닝
// dp + 비트마스킹

#include <iostream>
#include <memory.h>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
int T, N, M;
int map[10][10]; // r : 0~N-1, c : 0~M-1
int dp[10][1<<10]; // dp[r][bofore] : r-1 행이 before(사람만 1로) 일 때 r 행부터 앉을 수 있는 최대 수

// before : 이전 행의 상태, cur : 현재 행의 상태, r : 현재 열
pair<bool,int> validity(int before, int cur, int r) {
    bool result = true;
    int cnt = 0; // cur 의 비트 1 수
    for(int i = 0; i < M; i++) {
        if(cur & (1 << i)) { // cur 의 i 열이 1 이면
            cnt++;
            if(map[r][i] == 0 || // (r,i) 에 책상을 둘 수 있는지
               (before & (1 << (i - 1))) ||  // 좌측 앞자리 확인
               (before & (1 << (i + 1))) ||  // 우측 앞자리 확인
               (cur & (1 << (i + 1)))) { // 우측 자리 확인, 인접 열 체크는 cur 만
                result = false;
                break;
            }
            i++; // 이미 cur 인접 열에서 체크했으니 건너뜀
        }
    }
    return {result, cnt};
}

int get_dp(int r, int before) {
    if(r == N) {
        return 0;
    }
    int &ret = dp[r][before];
    if(ret != -1) {
        return ret;
    }
    for(int cur = 0; cur < (1 << M); cur++) { // 현재 열에 있을 수 있는 각 경우에 대해 MAX 값 저장
        pair<bool,int> p = validity(before, cur, r);
        if(p.first) {
            ret = MAX(ret, p.second + get_dp(r + 1, cur));
        }
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int tc = 0; tc < T; tc++) {
        memset(dp, -1, sizeof(dp));
        cin >> N >> M;
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                char c;
                cin >> c;
                map[i][j] = (c == '.'); // '.' -> 1, 'x' -> 0
            }
        }
        cout << get_dp(0, 0) << '\n';
    }
    return 0;
}