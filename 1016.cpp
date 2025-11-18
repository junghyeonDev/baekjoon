// https://www.acmicpc.net/problem/1016
// 제곱 ㄴㄴ 수
// 에라토스테네스의 체
// from ~ to 중 1 보다 큰 제곱수로 나누어 떨어지지 않는 수의 개수

#include <iostream>
using namespace std;
long from, to, arr[1000001], cnt = 0;

int main() {
    cin >> from >> to;
    for(long i = 2; i * i <= to; i++) {
        long cur = from / (i * i) + (from % (i * i) ? 1 : 0);
        while(cur * i * i <= to) {
            arr[cur * i * i - from] = 1;
            cur++;
        }
    }
    for(long i = from; i <= to; i++) {
        if(arr[i - from] == 0) {
            cnt++;
        }
    }
    cout << cnt;
    return 0;
}