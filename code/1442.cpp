// https://www.acmicpc.net/problem/1442
// 멋진 수
// dp
// try 1 : num 의 1 을 기준으로 prefix 와 digit 으로 분리
// try 2 : prefix 에 따라 뒤에 붙는 bit 에 차이가 발생하므로 last_bit 와 consecutive 로 분리
// try 3 : prefix 자체가 cool 할 수 있으므로 is_cool 추가
// try 4 : num 이 8 = 1000(2) 일 때 0001 은 멋진 수가 아니므로 prefix 의 validity 로 is_valid 추가

#include <iostream>
#include <string>
#include <memory.h>
using namespace std;
int L, R, power_of_two[31], dp[2][2][2][33][33];

// is_valid : prefix 가 유효한지(ex 0000은 유효하지 않음)
// is_cool : 이전의 prefix 가 이미 멋진 수의 조건을 만족 했는지
// last_bit : prefix 의 마지막 bit(0 or 1)
// consecutive : last_bit 가 연속된 수
// digit : postfix 의 자릿수
int get_dp(bool is_valid, bool is_cool, int last_bit, int consecutive, int digit) {
    int &ret = dp[is_valid][is_cool][last_bit][consecutive][digit];
    if(ret != -1) {
        return ret;
    }
    ret = 0;
    if(digit == 0) {
        return ret = is_valid && (is_cool || consecutive >= 3);
    }
    if(is_valid && (is_cool || consecutive >= 3)) { // 이미 조건 만족한 경우
        return ret = power_of_two[digit];
    }
    // 기존 prefix 에 last_bit 추가
    ret += get_dp(is_valid || last_bit == 1, is_cool || (is_valid && (consecutive + 1 >= 3)), last_bit, consecutive + 1, digit - 1);
    // 기존 prefix 에 last_bit 아닌 다른 bit 추가(0 -> 1, 1 -> 0)
    ret += get_dp(is_valid || last_bit == 0, is_cool, last_bit == 0 ? 1 : 0, 1, digit - 1);
    return ret;
}

int count_cool_number(int num) {
    int result = 0;
    string binary_str;
    if(num < 7) { // 7 = 111(2) 이므로 7 미만은 멋진 수 x
        return 0;
    }
    int digit = 0;
    while(num) { // num 을 2 로 거듭 나누며 나머지가 1 일 때 prefix 와 digit 에 따라 get_dp
        binary_str += ('0' + num % 2);
        if(num % 2) { // 1 발견
            int prefix = num - 1; // 현재 num 의 마지막 비트 1 을 0 으로 치환
            bool is_valid = (prefix > 0), is_cool = false;
            int last_bit = prefix % 2, last_consecutive = 0;
            int bit, consecutive;
            while(prefix > 0) { // prefix 로 부터 is_cool, last_bit, last_consecutive 계산
                bit = prefix % 2;
                consecutive = 1;
                prefix /= 2;
                while(prefix % 2 == bit) { // 연속된 비트까지
                    consecutive++;
                    prefix /= 2;
                }
                if(consecutive >= 3) { // prefix 에 하나라도 셋 이상의 연속된 비트가 존재하면 cool
                    is_cool = true;
                }
                if(last_consecutive == 0) {
                    last_consecutive = consecutive;
                }
            }
            // prefix 에서 계산한 값으로 get_dp
            result += get_dp(is_valid, is_cool, last_bit, last_consecutive, digit);
        }
        num /= 2;
        digit++;
    }
    // num 자체가 멋진 수인지 확인
    if(binary_str.find("000") != string::npos || binary_str.find("111") != string::npos) {
        result++;
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> L >> R;
    power_of_two[0] = 1; // 2^k : power(2,k) 전처리
    for(int i = 1; i <= 30; i++) {
        power_of_two[i] = 2 * power_of_two[i - 1];
    }
    cout << count_cool_number(R) - count_cool_number(L - 1);
    return 0;
}