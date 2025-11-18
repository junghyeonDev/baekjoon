// https://www.acmicpc.net/problem/2143
// 두 배열의 합
// 누적 합, 이분 탐색

// try 1 : 각 배열 누적 합, A 배열 O(N^2) 순회, B 배열 map 에 저장 후 탐색
//  => 43216 KB, 476 ms
// try 2 : 모든 연속된 부분 수열의 합을 sum_A, sum_B 에 저장 후
//         각 sum_A 요소에 대해 정렬된 sum_B 에 upper_bound, lower_bound
//  => 8304 KB, 124 ms

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N, M, T;
long long int result;
int A[1001], B[1001];
vector<int> sum_A, sum_B;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T >> N;
    for(int i = 1; i <= N; i++) {
        cin >> A[i];
    }
    cin >> M;
    for(int i = 1; i <= M; i++) {
        cin >> B[i];
    }

    for(int i = 0; i <= N; i++) {
        int sum = 0;
        for(int j = i + 1; j <= N; j++) {
            sum += A[j];
            sum_A.push_back(sum);
        }
    }
    for(int i = 0; i <= M; i++) {
        int sum = 0;
        for(int j = i + 1; j <= M; j++) {
            sum += B[j];
            sum_B.push_back(sum);
        }
    }

    sort(sum_B.begin(), sum_B.end());
    for(int a : sum_A) {
        result += (upper_bound(sum_B.begin(), sum_B.end(), T - a)
                 - lower_bound(sum_B.begin(), sum_B.end(), T - a));
    }
    cout << result;
    return 0;
}