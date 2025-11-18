// https://www.acmicpc.net/problem/1029
// 그림 교환
// dfs
// dp 배열과 함수를 설계할 때 결과에 영향을 주는 요소가 무엇인지 고려하자.
// 아래 get_dp 함수에서 artist 값과 bitmask 만으로는 이전 거래에서 어떠한 가격으로
// 거래했는지 알 수 없고 이가 결과에 영향을 미친다. 따라서 3차원 dp 배열이 필요하다.
// 참고 : https://www.acmicpc.net/board/view/110992

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <string>
using namespace std;
int N, price[15][15], dp[10][15][1 << 15];
string s[15];

// artist : 현재 그림을 가지고 있는 사람
// bitmask : 그림 소유 경력
// 일 때 그림을 소유할 수 있는 사람의 수의 최댓값 반환
int get_dp(int artist, int bitmask, int cnt, int prev_price) {
	int &ret = dp[prev_price][artist][bitmask];
	if(ret != -1) return ret;
	ret = cnt;
    for(int i = 0; i < N; i++) {
		if(bitmask & (1 << i)) continue; // 조건 2 : 이미 구매한 적 있음
		if(price[artist][i] < prev_price) continue; // 조건 1 : 가격 비내림차순
		ret = max(ret, get_dp(i, bitmask | (1 << i), cnt + 1, price[artist][i]));
    }
	return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	memset(dp, -1, sizeof(dp));
    cin >> N;
    for(int i = 0; i < N; i++)
        cin >> s[i];
    for(int i = 0; i < N; i++) for(int j = 0; j < N; j++)
        price[i][j] = s[i][j] - '0';
    cout << get_dp(0, 1 << 0, 1, 0);
    return 0;
}