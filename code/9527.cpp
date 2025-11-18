// https://www.acmicpc.net/problem/9527
// 1의 개수 세기
// 수학, 누적 합, 비트마스킹
// 규칙 찾아 수학적으로 풀이함

#include <iostream>
using namespace std;
long long int A, B;

// 1 부터 num 을 이진수로 표현했을 때 1 의 개수를 반환
// num 이 1100 이면 0000 ~ 0111 & 1000 ~ 1011 & 1100 으로 나누어 계산
long long int count_binary_one(long long int num) {
    long long int cnt = 0, temp = num, result = 0, exp = 1, cur = 1;
    while(temp) {
        if(temp % 2) {
            cnt++;
        }
        temp /= 2;
    }
    result += cnt;
    while(num) {
        if(num % 2) {
            result += exp * (--cnt) + (exp / 2) * (cur - 1);
        }
        num /= 2;
        exp *= 2;
        cur++;
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> A >> B;
    cout << count_binary_one(B) - count_binary_one(A - 1);
    return 0;
}