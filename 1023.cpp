// https://www.acmicpc.net/problem/1023
// 괄호 문자열
// dp
// 길이 N, K 번째 괄호ㄴㄴ문자열 출력
// 시행 착오 : get_dp 의 가정이 이전 문자열이 괄호문자열이라는 것이므로
//           진행 과정 중에 있는 문자열이 괄호문자열인지(valid)에 따라
//           '(' 를 선택하지 않음으로서 건너뛰는 괄호ㄴㄴ문자열의 개수가 달라짐

#include <iostream>
#include <memory.h>
#include <string>
using namespace std;
long long N, K, dp[26][26];

// 이전 문자열이 괄호문자열의 조건을 만족하는 중이라 할 때,
// 괄호 open, close 개를 각각 사용하여 만들 수 있는 괄호 문자열의 수 반환
long long get_dp(int open, int close) {
    if(open < 0 || close < 0) { // 추가
        return 0;
    }
    long long &ret = dp[open][close];
    if(ret != -1) {
        return ret;
    }
    if(open > close) {
        return ret = 0;
    }
    if(open == 0) {
        return ret = 1;
    }
    ret = 0;
    if(open > 0) { // open parenthesis
        ret += get_dp(open - 1, close);
    }
    if(close > 0 && open != close) { // close parenthesis, 
        ret += get_dp(open, close - 1);
    }
    return ret;
}

string solve() {
    string result;
    if(N % 2 != 0) { // 모두 괄호ㄴㄴ문자열 -> bit 처리
        for(int i = 0; i < N; i++) {
            result = (((long long)1 << i) & K ? ')' : '(') + result;
        }
        return result;
    }

    bool valid = true;
    int half = N / 2, open = 0, close = 0; // result 의 '(', ')' 개수
    if(((long long)1 << N) - get_dp(half, half) <= K) {
        result = "-1";
        return result;
    }
    long long k = K;
    for(int i = 0; i < N; i++) {
        // cnt_open : 현재 상태에서 ( 를 선택하지 않을 때 점프하는 괄호ㄴㄴ문자열 개수
        long long cnt_open = ((long long)1 << (N - i - 1))
                           - (valid ? get_dp(half - open - 1, half - close) : 0);
        if(k == 0 || k < cnt_open) {
            result += '(';
            open++;
            // valid 에 영향x
        } else {
            k -= cnt_open;
            result += ')';
            close++;
            valid = valid && (open >= close);
        }
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> K;
    cout << solve();
    return 0;
}