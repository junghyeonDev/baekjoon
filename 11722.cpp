// https://www.acmicpc.net/problem/11722
// 가장 긴 감소하는 부분 수열
// 다이나믹 프로그래밍(dynamic programming)
#include <iostream>
using namespace std;
int N, result;
int arr[1001];
int dp[1001];

int max(int n1, int n2) {
    return n1 > n2 ? n1 : n2;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }

    for(int i = 1; i <= N; i++) {
        dp[i] = 1;
        for(int j = 1; j <= i; j++) {
            if(arr[i] < arr[j]) { // 감소 수열
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        result = max(result, dp[i]);
    }
    cout << result;
    return 0;
}