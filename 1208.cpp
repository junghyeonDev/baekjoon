// https://www.acmicpc.net/problem/1208
// 부분 수열의 합 2
// binary_search(이분 탐색, 이진 탐색), 중간에서 만나기

// 부분 수열의 합(1182) 에서 N 의 범위가 1~20 에서 1~40으로 변경, O(2^N)으론 불가능

// 풀이 1(아래의 방법)
// 수열을 반으로 나누고 각 수열에 대해 2^(N/2)가지의 sum_sub를 구함
// 한 수열의 값 n에 대해 S-n이 다른 수열에 존재하는지 이분 탐색

// 풀이 2
// |수열의 요소| <= 100k, |S| <= 1M, N <= 40, |sum| <= 4M
// 합 -4M ~ 4M -> 0 ~ 8M SHIFT
// 재귀, map, sort, 이진 탐색 등을 사용하지 않으므로 시간 매우 짧음

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N, S;
long long int result;
int arr[40];
vector<int> sum_sub[2];

void recursive(int bound, int idx, int sum) {
    if(idx == bound) {
        sum_sub[bound == N].push_back(sum);
        return;
    }
    recursive(bound, idx + 1, sum);
    recursive(bound, idx + 1, sum + arr[idx]);
}

void across() {
    for(int n : sum_sub[0]) {
        vector<int>::iterator begin = sum_sub[1].begin();
        vector<int>::iterator end = sum_sub[1].end();
        result += (upper_bound(begin, end, S - n) - lower_bound(begin, end, S - n));
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> S;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }

    if(N == 1) {
        result += (S == 0);
        result += (arr[0] == S);
    } else {
        int half = N / 2;
        // left : 0 ~ N / 2 - 1, right : N / 2 ~ N - 1
        recursive(half, 0, 0);
        recursive(N, half, 0);
        sort(sum_sub[0].begin(), sum_sub[0].end());
        sort(sum_sub[1].begin(), sum_sub[1].end());
        across(); // left : 0 ~ N / 2 - 1, right : N / 2 ~ N - 1
    }
    cout << result + (S == 0 ? -1 : 0); // 문제 조건 : 크기가 양수인 부분수열 중에서 -> 공집합 제외
    return 0;
}