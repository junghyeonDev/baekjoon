// https://www.acmicpc.net/problem/2559
// 수열
// 슬라이딩 포인터, 누적 합, 투 포인터

#include <iostream>
using namespace std;
int N, K;
int arr[100000];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }

    int num_first = arr[0], partial = 0, result;
    for(int i = 0; i < K; i++) {
        partial += arr[i];
    }
    result = partial;
    for(int i = K; i < N; i++) {
        partial = partial - num_first + arr[i];
        num_first = arr[i - K + 1];
        if(partial > result) {
            result = partial;
        }
    }
    cout << result;
    return 0;
}