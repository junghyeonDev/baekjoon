// https://www.acmicpc.net/problem/11055
// 가장 큰 증가하는 부분 수열
// 다이나믹 프로그래밍(dynamic programming)

// 정답 맞춘 이후 인터넷 참고한 이후 답안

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
        dp[i] = arr[i];
        for(int j = 1; j <= i; j++) {
            if(arr[i] > arr[j]) { // 증가 수열
                dp[i] = max(dp[i], dp[j] + arr[i]);
            }
        }
        result = max(result, dp[i]);
    }
    cout << result;
    return 0;
}

// 첫 번째 정답 답안

// #include <iostream>
// using namespace std;
// int N, result = 0;
// int dp[1001]; // 가장 큰 수가 k 일 때, 합이 dp[k]

// void modifyDP(int index, int value) {
//     if(result < value) {
//         result = value;
//     }
//     while(dp[index] < value && index <= 1000) {
//         dp[index++] = value;
//     }
// }

// int main() {
// 	cin.tie(NULL);
// 	cout.tie(NULL);
// 	ios_base::sync_with_stdio(false);

//     cin >> N;
//     for(int i = 0; i < N; i++) {
//         int input;
//         cin >> input;
//         if(dp[input] < dp[input - 1] + input) {
//             modifyDP(input, dp[input - 1] + input);
//         }
//     }
//     cout << result;
//     return 0;
// }