// https://www.acmicpc.net/problem/1450
// 냅색문제
// 중간에서 만나기(meet in the middle)
// N = 30 일 때, 완전 탐색 : O(2^N) - TLE
// 수열을 반으로 쪼개어 각각 완전 탐색 : 대략 N * O(2^(N/2))

#include <iostream>
#include <vector>
using namespace std;
int N, C, arr[30];
vector<long long> left_half, right_half;

void recursive(int idx, int bound, long long sum) {
    if(sum > C) {
        return;
    }
    if(idx == bound) {
        (bound == N ? right_half : left_half).push_back(sum);
        return;
    }
    recursive(idx + 1, bound, sum);
    recursive(idx + 1, bound, sum + arr[idx]);
}

int meet_in_the_middle() {
    int half = N / 2;
    recursive(0, half, 0);
    recursive(half, N, 0);
    sort(left_half.begin(), left_half.end());
    sort(right_half.begin(), right_half.end());
    int cnt = 0;
    for(int n : left_half) {
        cnt += upper_bound(right_half.begin(), right_half.end(), C - n)
             - lower_bound(right_half.begin(), right_half.end(), 0);
    }
    return cnt;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> C;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    cout << meet_in_the_middle();
    return 0;
}