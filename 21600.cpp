// https://www.acmicpc.net/problem/21600
// 계단
// dp
// arr[i] > dp[i-1] -> dp[i] = dp[i-1] + 1
// arr[i] <= dp[i-1] -> dp[i] = arr[i]

#include <iostream>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
int N, result = 1;
int arr[100000];
int dp[100000]; // dp[i] : i index가 계단의 오른쪽 끝일 때 가장 높은 계단 높이

int main() {
    cin.tie(NULL);
    cout.tie(NULL);
    ios_base::sync_with_stdio(false);

    cin >> N >> arr[0];
    dp[0] = 1;
    for(int i = 1; i < N; i++) {
        cin >> arr[i];
        dp[i] = arr[i] > dp[i - 1] ? dp[i - 1] + 1 : arr[i];
        result = MAX(result, dp[i]);
    }
    cout << result;
    return 0;
}