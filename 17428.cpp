// https://www.acmicpc.net/problem/17428
// K번째 괄호 문자열
// dp
// 경우의 수 or K번째 순열 등을 dp 로 풀이하는 대표적 문제
// 더 간단한 문제 : 1256번, 더 어려운 문제 : 1023번

#include <iostream>
#include <memory.h>
#include <string>
using namespace std;
long long N, K, dp[26][26];

// 이전 문자열이 괄호문자열의 조건을 만족하는 중이라 할 때,
// 괄호 open, close 개를 각각 사용하여 만들 수 있는 괄호 문자열의 수 반환
long long get_dp(int open, int close) {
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
    int open = N / 2, close = N / 2; // N 은 짝수
    long long k = K;
    if(get_dp(open, close) <= k) {
        result = "-1";
        return result;
    }
    for(int i = 0; i < N; i++) {
        if(open > 0 && (open == close || k < get_dp(open - 1, close))) {
            result += '(';
            open--;
        } else {
            k -= get_dp(open - 1, close);
            result += ')';
            close--;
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