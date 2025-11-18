// https://www.acmicpc.net/problem/6549
// 히스토그램에서 가장 큰 직사각형
// 분할 정복

#include <iostream>
#include <algorithm>
using namespace std;
int N;
long long arr[100000];

long long max_mid_area(int left, int right, int mid) {
    int mid_to_left = mid; // mid->left 이동
    int mid_to_right = mid; // mid->right 이동
    long long height = arr[mid], area = arr[mid];
    while(left < mid_to_left && mid_to_right < right) { // 범위 내에서
        // 양쪽 중 높은 쪽으로 확장 후 height, area 갱신
        height = min(height, (arr[mid_to_left - 1] > arr[mid_to_right + 1] ? 
                              arr[--mid_to_left] :
                              arr[++mid_to_right]));
        area = max(area, height * (mid_to_right - mid_to_left + 1));
    }
    // mid_to_left, mid_to_right 중 한 쪽이 먼저 구간의 끝에 도달하면
    // 다른 한 쪽 역시 구간의 끝까지 탐색
    while(left < mid_to_left) {
        height = min(height, arr[--mid_to_left]);
        area = max(area, height * (mid_to_right - mid_to_left + 1));
    }
    while(mid_to_right < right) {
        height = min(height, arr[++mid_to_right]);
        area = max(area, height * (mid_to_right - mid_to_left + 1));
    }
    return area;
}

// n = right - left + 1 에 대해
// 시간복잡도 = O(n/2) + O(n) => O(NlogN)
long long max_area(int left, int right) {
    if(left == right) {
        return arr[left];
    }
    int mid = (left + right) / 2;
    return max(max(max_area(left, mid), 
                   max_area(mid + 1, right)), 
                   max_mid_area(left, right, mid));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    while(true) {
        cin >> N;
        if(N == 0) {
            break;
        }
        for(int i = 0; i < N; i++) {
            cin >> arr[i];
        }
        cout << max_area(0, N - 1) << '\n';
    }
    return 0;
}