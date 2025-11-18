// https://www.acmicpc.net/problem/2268
// 수들의 합 7
// 세그먼트 트리

#include <iostream>
#include <algorithm>
using namespace std;
long long N, M, arr[1'000'005], segment_tree[4'000'005];

long long sum_segment_tree(int start, int end, int node, int left, int right) {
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

long long update_segment_tree(int start, int end, int node, int index, long long diff) {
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

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        long long op, a, b;
        cin >> op >> a >> b;
        if(op == 0) {
            if(a > b) {
                swap(a, b);
            }
            cout << sum_segment_tree(1, N, 1, a, b) << '\n';
        } else if(op == 1) {
            update_segment_tree(1, N, 1, a, b - arr[a]);
            arr[a] = b;
        }
    }
    return 0;
}