// https://www.acmicpc.net/problem/18870
// 좌표 압축
// 값/좌표 압축
// 정렬 이후 순회하며 값이 변할 때마다 압축값 증가

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N, result[1000000];
vector<pair<int,int>> arr;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0, num; i < N; i++) {
        cin >> num;
        arr.push_back({num, i});
    }
    sort(arr.begin(), arr.end());
    for(int i = 0, cnt = 0, j; i < N; i++, cnt++) {
        pair<int,int> &p = arr[i];
        for(j = i; arr[j].first == arr[i].first; j++) {
            result[arr[j].second] = cnt;
        }
        i = j - 1;
    }
    for(int i = 0; i < N; i++) {
        cout << result[i] << ' ';
    }
    return 0;
}