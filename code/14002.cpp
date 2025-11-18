// https://www.acmicpc.net/problem/14002
// 가장 긴 증가하는 부분 수열 4
// LIS(최장 증가 부분 수열) 알고리즘, O(n^2) - 다이나믹 프로그래밍
// 11722 코드에서 감소 -> 증가 변경 후 기존 dp의 역순을 토대로 arr에서 LIS를 출력함

#include <iostream>
using namespace std;
int N, result;
int arr[1001];
int dp[1001];

int max(int n1, int n2) {
    return n1 > n2 ? n1 : n2;
}

void print_LIS() {
    int length = result;
    int* LIS = new int[length + 1];
    for(int i = N; i >= 1 && length >= 1; i--) {
        if(dp[i] == length && (length == result || arr[i] < LIS[length + 1])) {
            LIS[length--] = arr[i];
        }
    }
    for(int i = 1; i < result; i++) {
        cout << LIS[i] << ' ';
    }
    cout << LIS[result];
    delete[] LIS;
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
            if(arr[i] > arr[j]) { // 감소 수열
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        result = max(result, dp[i]);
    }
    cout << result << '\n';
    print_LIS();
    return 0;
}