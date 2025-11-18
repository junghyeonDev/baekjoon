// https://www.acmicpc.net/problem/1020
// 디지털 카운터
// dp

#include <iostream>
#include <string>
#include <algorithm>
#include <memory.h>
#define INF 1e15
using namespace std;
string num;
int N, total;
int cnt[10] = {6, 2, 5, 5, 4, 5, 6, 3, 7, 5}; // 0 ~ 9 까지 선분 개수
long long num_ll, result, power_of_ten[15 + 1], dp[15 + 1][15 * 7 + 1];

// 길이가 length, 선분이 digital_count 인 수 중 가장 작은 수
long long get_dp(int length, int digital_count) {
    if(digital_count < 0) {
        return INF;
    }
    long long &ret = dp[length][digital_count];
    if(ret != -1) {
        return ret;
    }
    ret = INF;
    if(length == 0) {
        if(digital_count == 0) {
            ret = 0;
        }
        return ret;
    }
    for(int i = 0; i < 10; i++) {
        ret = min(ret, i * power_of_ten[length - 1] + get_dp(length - 1, digital_count - cnt[i]));
    }
    return ret;
}

void solve() {
    result = power_of_ten[N]; // 최대값
    for(int i = 1; i <= N; i++) { // num[-i:] 을 변화시켰을 때
        string fixed = num.substr(0, N - i); // num[:-i] 는 고정 후
        int cnt_fixed = 0;
        for(char c : fixed) {
            cnt_fixed += cnt[c - '0']; // 고정된 부분의 선분 개수 파악
        }
        for(int j = num[N - i] - '0' + 1; j < 10; j++) { // num[-i] 를 +1 씩 변화시키며 확인
            result = min(result, j * power_of_ten[i - 1] + get_dp(i - 1, total - cnt_fixed - cnt[j]) - num_ll % power_of_ten[i]);
        }
    }
    // overflow 가 발생하여 다시 0...0 부터 시작한 경우의 최소값
    result = min(result, power_of_ten[N] - num_ll + get_dp(N, total));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp)); // dp 초기화
    power_of_ten[0] = 1; // power_of_ten 전처리
    for(int i = 1; i <= 15; i++) {
        power_of_ten[i] = power_of_ten[i - 1] * 10;
    }
    cin >> num; // 007 과 같은 input 을 위해 string 사용
    num_ll = stoll(num); // long long 변환
    N = num.size(); // 길이
    for(char c : num) {
        total += cnt[c - '0']; // 필요한 선분 개수
    }
    solve();
    cout << result;
    return 0;
}