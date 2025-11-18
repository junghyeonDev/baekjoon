// https://www.acmicpc.net/problem/12899
// 데이터 구조
// 세그먼트 트리
// 세그먼트 트리 구조를 활용하여 이분 탐색을 진행
// 2243번과 동일한 원리이지만 N 이 커서 search 와 update 를 동시에 진행하지 않으면 TLE
// remove_element = binary_search + update(-1)

#include <iostream>
#include <algorithm>
#define MAX 2'000'000
using namespace std;
int N, segment_tree[MAX * 4 + 1];

int sum_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return 0;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];  
    }
    int mid = (start + end) / 2;
    return sum_segment_tree(start, mid, node * 2, left, right)
         + sum_segment_tree(mid + 1, end, node * 2 + 1, left, right);
}

int update_segment_tree(int start, int end, int node, int index, int diff) {
    if(index < start || end < index) {
        return segment_tree[node];
    }
    segment_tree[node] += diff;
    if(start == end) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = update_segment_tree(start, mid, node * 2, index, diff)
                              + update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
}

// left ~ right 사이 idx 번째 사탕번호 반환
int binary_search(int left, int right, int idx) {
    if(left == right) {
        return right;
    }
    int mid = (left + right) / 2;
    int prefix_sum = sum_segment_tree(1, MAX, 1, left, mid);
    if(prefix_sum >= idx) {
        return binary_search(left, mid, idx);
    } else {
        return binary_search(mid + 1, right, idx - prefix_sum);
    }
}

// 총 요소 중 index 번째 요소 제거, update 에서의 index 와 다름
int remove_element(int start, int end, int node, int index) {
    if(index <= 0 || segment_tree[node] < index) {
        return -1;
    }
    segment_tree[node]--;
    if(start == end) {
        return end;
    }
    int mid = (start + end) / 2;
    if(index <= segment_tree[node * 2]) {
        return remove_element(start, mid, node * 2, index);
    } else {
        return remove_element(mid + 1, end, node * 2 + 1, index - segment_tree[node * 2]);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0, T, X; i < N; i++) {
        cin >> T >> X;
        if(T == 1) { // X 추가
            update_segment_tree(1, MAX, 1, X, 1);
        } else { // X 번째 수 제거
            // int removed = binary_search(1, MAX, X);
            // cout << removed << '\n';
            // update_segment_tree(1, MAX, 1, removed, -1);
            cout << remove_element(1, MAX, 1, X) << '\n';
        }
    }
    return 0;
}