// https://www.acmicpc.net/problem/27172
// 수 나누기 게임
// 브루트포스, 소수 판정, 에라토스테네스의 체

// 에라토스테네스의 체와 동일한 방법 사용
// value(1~1M)를 가진 n1(1~N)에 대해 value*k <= 1M 를 가진 플레이어 n2가 있다면 n1은 승리, n2는 패배
// 시간복잡도 : sum (10^6) / n from n = 1 to 10^6 ~= 14M 으로 1초로 충분

#include <iostream>
using namespace std;
int N;
int arr[100001];
int result[100001];
int value[1000001];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
        value[arr[i]] = i;
    }
    for(int i = 1; i <= 1000000; i++) {
        if(value[i] == 0) {
            continue;
        }
        int next = 2 * i;
        while(next <= 1000000) {
            if(value[next]) {
                result[value[i]]++; // 승리
                result[value[next]]--; // 패배
            }
            next += i;
        }
    }
    for(int i = 1; i <= N; i++) {
        printf("%d ", result[i]);
    }
    return 0;
}