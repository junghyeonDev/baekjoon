// https://www.acmicpc.net/problem/2568
// 전깃줄 - 2
// LIS(nlogn, 이분탐색) + tracking
// 가장 긴 증가하는 부분 수열 5(12015번) 코드 수정

#include <iostream>
#include <vector>
#include <algorithm>
#include <memory.h>
using namespace std;
int N, length, result;
int arr[100001]; // arr[k](k>=1) : 길이가 k인 부분 수열 중 가장 큰 수의 최소값
int track[100001]; // track[k](k>=0) : wire[k] 가 부분 수열에 포함된 경우 부분 수열에서의 index(1부터), 이분 탐색에 의해 찾아진 arr 의 mid 값
vector<pair<int,int>> wire; // <from,to>

void binary_search(int wire_index, int key) {
    if(length == 0 || key > arr[length]) {
        length++;
        // printf("바로 추가 %d %d, length : %d\n", wire_index, key, length);
        arr[length] = key;
        track[wire_index] = length;
        return;
    }
    int start = 1, end = length, mid = 0;
    while(end - start >= 0) {
        mid = (start + end) / 2;
        if(key < arr[mid]) {
            end = mid - 1;
        } else {
            start = mid + 1;
        }
    }
    while(arr[mid] < key) { // arr[n]의 의미를 유지하기 위해 mid 값 조정
        mid++;
    }
    // printf("탐색후추가 %d %d, mid : %d\n", wire_index, key, mid);
    arr[mid] = key;
    track[wire_index] = mid;
}

void solve() {
    sort(wire.begin(), wire.end());
    for(int i = 0; i < wire.size(); i++) {
        binary_search(i, wire[i].second);
    }
    result = N - length;
}

void tracking() {
    bool selected[100001];
    memset(selected, false, sizeof(selected));
    int cur_wire_index = N;
    int cur_length = length;
    while(cur_length) {
        cur_wire_index--;
        if(track[cur_wire_index] == cur_length) {
            selected[cur_wire_index] = true;
            cur_length--;
        }
    }
    for(int i = 0; i < N; i++) {
        if(!selected[i]) {
            cout << wire[i].first << '\n';
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int from, to;
        cin >> from >> to;
        wire.push_back({from, to});
    }
    solve();
    cout << result << '\n';
    tracking();
    return 0;
}