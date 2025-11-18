// https://www.acmicpc.net/problem/1648
// 격자판 채우기
// dp, 비스마스킹
// 초기 N * M 타일에 대해 현재 행 row, 각 행의 bitmask 를 통해 dp 구성
// bitmask 에 따라 타일을 채움에 있어 다음 행까지 영향을 미치므로 구현이 어려움
// 세로 혹은 가로 타일을 사용할 때, 현재 idx 번 타일에 대해 idx + M 에 영향을 미친다.
// 따라서 idx 와 [idx,idx+M) 까지에 대한 bitmask 에 대해 dp 를 구성할 수 있다.

#include <iostream>
#include <memory.h>
#define MAX 14
#define MOD 9901
using namespace std;
int N, M; // 1 <= N, M <= 14
int dp[MAX * MAX][1 << MAX];  // dp[idx][bitmask]

// idx : [0,N*M) 에 대해 idx - 1 까지의 모든 칸이 채워져 있음
// bitmask : [idx,idx+M) 번 칸의 상태
// idx+M 부터 마지막까지의 칸은 모두 비어있을 때 남은 빈 칸을 채우는 방법의 수를 반환
int get_dp(int idx, int bitmask) {
    if(idx >= N * M) {
        return (idx == N * M && bitmask == 0 ? 1 : 0);
    }
    int &ret = dp[idx][bitmask];
    if(ret != -1) {
        return ret;
    }
    if(bitmask & (1 << 0)) { // idx 가 채워져 있는 경우
        return ret = get_dp(idx + 1, bitmask >> 1) % MOD;
    }
    // idx 가 비어있는 경우
    ret = 0;
    // idx 를 가로 1*2 타일로 채우는 경우
    // 마지막 열이 아니고 idx + 1 가 비어있어야함
    if(idx % M != M - 1 && (bitmask & (1 << 1)) == 0) {
        ret += get_dp(idx + 2, bitmask >> 2);
    }
    // idx 를 세로 2*1 타일로 채우는 경우
    // dp 의 정의에 따라 idx + M 은 비어있음
    ret += get_dp(idx + 1, (bitmask >> 1) | (1 << (M - 1)));
    return ret % MOD;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> M;
    cout << get_dp(0, 0);
    return 0;
}