// https://www.acmicpc.net/problem/1182
// 부분 수열의 합
// 브루트포스, 백트래킹, 재귀, O(2^N)

#include <iostream>
using namespace std;
int N, S, result;
int arr[20];

void recursive(int idx, int sum) {
    if(idx == N) {
        if(sum == S) {
            result++;
        }
        return;
    }
    recursive(idx + 1, sum);
    recursive(idx + 1, sum + arr[idx]);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> S;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    recursive(0, 0);
    cout << result + (S == 0 ? -1 : 0); // 문제 조건 : 크기가 양수인 부분수열 중에서 -> 공집함 제외
    return 0;
}