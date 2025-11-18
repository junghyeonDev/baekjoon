// https://www.acmicpc.net/problem/18870
// 좌표 압축
// 값/좌표 압축
// 오름차순, 중복제거 이후 lower_bound 로 각 요소의 idx 출력
// 모든 요소의 압축값을 출력하는 문제라 오히려 더 오래걸림

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N, arr[1000000];
vector<int> unique_sorted;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    unique_sorted.assign(N, 0);
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        unique_sorted[i] = arr[i];
    }
    sort(unique_sorted.begin(), unique_sorted.end()); // 오름차순 정렬
    unique_sorted.erase(unique(unique_sorted.begin(), unique_sorted.end()), unique_sorted.end()); // 중복요소 제거
    for(int i = 0; i < N; i++) {
        cout << lower_bound(unique_sorted.begin(), unique_sorted.end(), arr[i]) - unique_sorted.begin() << ' ';
    }
    return 0;
}