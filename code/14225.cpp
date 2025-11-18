// https://www.acmicpc.net/problem/14225
// 부분수열의 합
// 브루트포스

#include <iostream>
using namespace std;
int N, S;
int arr[20];
int res[2000001];

void recursive(int idx, int sum) {
    res[sum] = true;
    if(idx == N) return;
    recursive(idx + 1, sum);
    recursive(idx + 1, sum + arr[idx]);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    recursive(0, 0);
    while(res[++S]) {}
    cout << S;
    return 0;
}