// https://www.acmicpc.net/problem/1026
// 보물
// 그리디

#include <iostream>
#include <algorithm>
using namespace std;
int N, S, A[50], B[50];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) cin >> A[i];
    for(int i = 0; i < N; i++) cin >> B[i];
    sort(A, A + N);
    sort(B, B + N, greater<int>());
    for(int i = 0; i < N; i++) S += A[i] * B[i];
    cout << S;
    return 0;
}