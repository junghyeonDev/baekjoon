// https://www.acmicpc.net/problem/11054
// 가장 긴 바이토닉 부분 수열
// 다이나믹 프로그래밍(dynamic programming)
// 이차원 dp를 이용했지만 양방향으로 dp를 적용하는 방법도 존재
#include <iostream>
using namespace std;
int N, result;
int arr[1001];
int dp[1001][2]; // 0 : 증가, 1 : 감소

int max(int n1, int n2) {
    return n1 > n2 ? n1 : n2;
}

int max(int n1, int n2, int n3) {
    return max(max(n1, n2), n3);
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
        dp[i][0] = 1;
        dp[i][1] = 1;
        for(int j = 1; j <= i; j++) {
            if(arr[i] > arr[j]) { // 증가 수열
                dp[i][0] = max(dp[i][0], dp[j][0] + 1);
            }
            if(arr[i] < arr[j]) { // 감소 수열
                dp[i][1] = max(dp[i][1], dp[j][0] + 1, dp[j][1] + 1);
            }
        }        
        result = max(result, dp[i][0], dp[i][1]);
    }
    cout << result;    
    return 0;
}