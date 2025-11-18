// https://www.acmicpc.net/problem/1086
// 박성원
// dp, 비트마스킹

#include <iostream>
#include <string>
#include <memory.h>
using namespace std;
// shift[i] : 10**i 를 num 에 곱할 때 모듈러 연산에 필요한 값
// modular[i] : 최대 50자리 자연수인 arr[i] 에 대해 arr[i] % K 의 값
// dp[bitmask][remain] : bitmask 의 arr 로 이루어진 순열로 숫자를 만들 때 나머지가 remain 인 경우의 수
int N, K, shift[51], modular[15];
long long num_case = 1, num_success, GCD, dp[1<<15][101];
string arr[15];

long long get_dp(int bitmask, int remain) {
    long long &ret = dp[bitmask][remain];
    if(ret != -1) {
        return ret;
    }
    ret = 0;
    for(int i = 0; i < N; i++) {
        if((bitmask & (1 << i)) == 0) { // bitmask 에 arr[i] 포함되지 않은 경우 pass
            continue;
        }
        // bitmask 에 포함된 num(=arr[i]) 에 대해 num 을 순열 마지막으로 한 경우만큼 ret 에 추가
        // remain 을 arr[i] 만큼 shift 후 modular[i] 추가
        ret += get_dp(bitmask - (1 << i), (remain * shift[arr[i].size()] + modular[i]) % K);
    }
    return ret;
}

long long gcd(long long n1, long long n2) {
    if(n1 == 0) {
        return n2;
    }
    return gcd(n2 % n1, n1);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        num_case *= (i + 1); // num_case : N!
    }
    cin >> K;
    shift[0] = 1 % K;
    for(int i = 1; i <= 50; i++) {
        shift[i] = (shift[i - 1] * 10) % K;
    }
    for(int i = 0; i < N; i++) {
        string& num = arr[i];
        int length = num.size();
        for(int idx_shift = 0; idx_shift < length; idx_shift++) {
            modular[i] = (modular[i] + (num[length - idx_shift - 1] - '0') * shift[idx_shift]) % K;
        }
    }
    dp[0][0] = 1; // arr 의 모든 수를 사용했을 때 나머지가 0 인 경우 success
    for(int i = 1; i < K; i++) {
        dp[0][i] = 0; // arr 의 모든 수를 사용했을 때 나머지가 0 이 아닌 경우 failure
    }
    num_success = get_dp((1 << N) - 1, 0);
    GCD = gcd(num_success, num_case);
    cout << num_success / GCD << '/' << num_case / GCD;
    return 0;
}