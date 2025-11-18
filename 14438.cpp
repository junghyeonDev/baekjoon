// https://www.acmicpc.net/problem/14438
// 수열과 쿼리 17
// 세그먼트 트리

#include <iostream>
#include <algorithm>
#define INF 1e9
using namespace std;
int N, M, arr[100001], segment_tree[400001];

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = arr[start];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = min(init_segment_tree(start, mid, node * 2),
                                    init_segment_tree(mid + 1, end, node * 2 + 1));
}

int update_segment_tree(int start, int end, int node, int index, int value) {
    if(index < start || end < index) {
        return segment_tree[node];
    }
    if(start == end) {
        return segment_tree[node] = value;
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = min(update_segment_tree(start, mid, node * 2, index, value),
                                    update_segment_tree(mid + 1, end, node * 2 + 1, index, value));
}

int min_value(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return INF;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return min(min_value(start, mid, node * 2, left, right),
               min_value(mid + 1, end, node * 2 + 1, left, right));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1);
    cin >> M;
    for(int i = 0, op, a, b; i < M; i++) {
        cin >> op >> a >> b;
        if(op == 1) {
            update_segment_tree(1, N, 1, a, b);
            arr[a] = b;
        } else if(op == 2) {
            cout << min_value(1, N, 1, a, b) << '\n';
        }
    }
    return 0;
}