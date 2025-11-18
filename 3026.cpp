// https://www.acmicpc.net/problem/3026
// V
// dp
// X >= 100000 인 경우, bruteforce 로 해결가능
// X < 100000 인 경우, dp

#include <iostream>
#include <string>
#include <vector>
#include <memory.h>
#define BRUTEFORCE 100000
using namespace std;
long long X, A, B, result;
long long shift[12], dp[2][2][12][100000];
bool available[10];
string str_available;
vector<int> v_A, v_B;

bool is_available(long long num) {
    bool result = true;
    while(num) {
        if(!available[num % 10]) {
            result = false;
            break;
        }
        num /= 10;
    }
    return result;
}

void num_to_vector(long long num, vector<int>& v) {
    while(num) {
        v.push_back(num % 10);
        num /= 10;
    }
}

// limit 보다 작거나 같은 수 중 digit 자리 수이고 나머지가 remain 인 것의 개수
// limited : digit 자릿값을 limit[digit] 까지만 확인해야 하는 지에 대한 여부
// formed : 현재 확인하고 있는 수가 유효한 수 인지에 대한 여부
//  - limit 이 11 이고 1 만 available 한 경우, 01 은 유효한 값임에도 0 을 포함한다. 이러한 경우를 구별하기 위한 요소이다.
// limited 와 formed 는 limit 보다 작은거나 같은 모든 수를 확인하기 위해 필요하다.
long long get_dp(bool limited, bool formed, int digit, int remain, vector<int>& limit) {
    if(digit == -1) { // 가능한 자릿수에 대해 모두 확인
        return remain == 0; // 문제 상황에 맞게 remain 이 0 이면 success 아니면 failure
    }
    long long &ret = dp[limited][formed][digit][remain];
    if(ret != -1) {
        return ret;
    }
    ret = 0;
    int check = limited ? limit[digit] : 9; // limited 인 경우 limit[digit] 까지, 아니면 0 ~ 9 까지 모두 확인
    for(int i = 0; i <= check; i++) { // 0 ~ check 까지의 수에 대해
        if(available[i] || (i == 0 && !formed && digit > 0)) { // i 가 사용가능한 경우에 대해(available 하거나 i 가 0 임에도 not formed 이고 digit 은 0 이 아닐 때)
            bool next_limited = (limited && i == check); // limit[digit] 까지만 확인하고 있고 현재 확인할 수가 limit[digit] 한 자리 아래로 이동하여도 limit 의 받아야함
            bool next_formed = (formed || i > 0); // 이미 formed 이거나 i > 0 이어서 더 이상 가짜 0 이 추가되지 않는 경우
            int next_digit = digit - 1; // 한 자리 아래 고려
            int next_remain = (remain - i * shift[digit] + X) % X; // 현재 digit 에 i 를 선택했을 때 remain 이 그대로 유지되지 위한 다음 remain 값(모듈러 연산을 고려함)
            ret += get_dp(next_limited, next_formed, next_digit, next_remain, limit); // 위 값에 대해 dp 진행
        }
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> X >> A >> B >> str_available;
    num_to_vector(--A, v_A); // --A 의 각 자릿수를 v_A 에 추가
    num_to_vector(B, v_B); // B 의 각 자릿수를 v_B 에 추가
    for(char c : str_available) { // available 전처리
        available[c - '0'] = true;
    }
    if(X >= BRUTEFORCE) { // bruteforce 로 처리 가능하다고 판단되는 경우
        long long cur = X * (A / X + (A % X == 0 ? 0 : 1));
        while(cur <= B) {
            if(is_available(cur)) {
                result++;
            }
            cur += X;
        }
        cout << result;
        return 0;
    }
    // shift 전처리
    shift[0] = 1 % X;
    for(int i = 1; i < 12; i++) {
        shift[i] = (shift[i - 1] * 10) % X;
    }
    // dp
    memset(dp, -1, sizeof(dp));
    result += get_dp(true, false, v_B.size() - 1, 0, v_B);
    memset(dp, -1, sizeof(dp));
    result -= get_dp(true, false, v_A.size() - 1, 0, v_A);
    cout << result;    
    return 0;
}