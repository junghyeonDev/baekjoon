// https://www.acmicpc.net/problem/7453
// 합이 0인 네 정수
// 정렬, 이분 탐색

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N, result, arr[4][4000];

long long solve() {
    long long cnt = 0;
    vector<int> ab, cd;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            ab.push_back(arr[0][i] + arr[1][j]); // 가능한 ab 합
            cd.push_back(arr[2][i] + arr[3][j]); // 가능한 cd 합
        }
    }
    // 정렬 후 각 ab 에 대해 cd 이분 탐색
    sort(ab.begin(), ab.end());
    sort(cd.begin(), cd.end());
    for(int n : ab) {
        cnt += upper_bound(cd.begin(), cd.end(), -n) - lower_bound(cd.begin(), cd.end(), -n);
    }
    return cnt;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < 4; j++) {
            cin >> arr[j][i];
        }
    }
    cout << solve();
    return 0;
}