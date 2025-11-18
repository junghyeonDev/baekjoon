// https://www.acmicpc.net/problem/2243
// 사탕상자
// 세그먼트 트리, 이분 탐색

#include <iostream>
#include <algorithm>
#define MAX 1'000'000
using namespace std;
int N, A, B, C, segment_tree[MAX * 4 + 1];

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

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> A;
        if(A == 1) {
            cin >> B;
            int candy = binary_search(1, MAX, B);
            cout << candy << '\n';
            update_segment_tree(1, MAX, 1, candy, -1);
        } else {
            cin >> B >> C;
            update_segment_tree(1, MAX, 1, B, C);
        }
    }
    return 0;
}