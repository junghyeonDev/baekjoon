// https://www.acmicpc.net/problem/11053
// 가장 긴 증가하는 부분 수열
// 다이나믹 프로그래밍(dynamic programming), O(n^2)

#include <iostream>
#include <vector>
using namespace std;
int N, result = 0;
int dp[1001]; // 길이가 k 인 부분 수열에서 가장 큰 수가 dp[k]

// num으로부터 배열 dp의 값 중 dp[n - 1] < num < dp[n] 이 되는 n을 반환, 중복값은 -1 반환, 최대값인 경우 result + 1 반환
int getIndexFromNum(int num) {
    for(int i = 1; i <= result; i++) {
        if(num == dp[i]) return -1;
        if(dp[i - 1] < num && num < dp[i]) {
            return i;
        }
    }
    return result + 1;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int input;
        cin >> input;
        int properIndex = getIndexFromNum(input);
        if(properIndex == result + 1) {
            result++;
            dp[result] = input;
        } else if(properIndex != -1) {
            dp[properIndex] = input;
        } // properIndex == -1 경우 pass
    }
    cout << result;
    return 0;
}