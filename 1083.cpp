// https://www.acmicpc.net/problem/1083
// 소트
// 그리디, 정렬

#include <iostream>
#include <algorithm>
using namespace std;
int N, arr[51], S;

void greedy_sort() {
    int cur = 0;
    while(S > 0 && cur < N) {
        int max_num = arr[cur];
        int max_idx = cur;
        for(int i = cur + 1; i <= cur + S && i < N; i++) {
            if(arr[i] > max_num) {
                max_num = arr[i];
                max_idx = i;
            }
        }
        for(int i = max_idx; i >= cur + 1; i--) {
            swap(arr[i], arr[i - 1]);
        }
        S -= (max_idx - cur);
        cur++;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    cin >> S;
    greedy_sort();
    for(int i = 0; i < N; i++) {
        cout << arr[i] << ' ';
    }
    return 0;
}