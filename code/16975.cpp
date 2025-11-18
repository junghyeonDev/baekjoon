// https://www.acmicpc.net/problem/16975
// 수열과 쿼리 21
// 세그먼트 트리, 느리게 갱신되는 세그먼트 트리

#include <iostream>
using namespace std;
int N, M;
long long arr[100001], segment_tree[400001], lazy[400001];

long long init_segment_tree(int start, int end, int node) {
    if(start == end) return segment_tree[node] = arr[start];
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

void update_lazy(int start, int end, int node) {
    if(lazy[node]) {
        segment_tree[node] += ((end - start + 1) * lazy[node]);
        if(start != end) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
}

long long sum_segment_tree(int start, int end, int node, int left, int right) {
    update_lazy(start, end, node);
    if(left > end || right < start) return 0;
    if(left <= start && end <= right) return segment_tree[node];
    int mid = (start + end) / 2;
    return sum_segment_tree(start, mid, node * 2, left, right)
         + sum_segment_tree(mid + 1, end, node * 2 + 1, left, right);
}

void update_segment_tree_range(int start, int end, int node, int left, int right, long long diff) {
    update_lazy(start, end, node);
    if(left > end || right < start) return;
    if(left <= start && end <= right) {
        segment_tree[node] += ((end - start + 1) * diff);
        if(start != end) {
            lazy[node * 2] += diff;
            lazy[node * 2 + 1] += diff;
        }
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree_range(start, mid, node * 2, left, right, diff);
    update_segment_tree_range(mid + 1, end, node * 2 + 1, left, right, diff);
    segment_tree[node] = segment_tree[node * 2] + segment_tree[node * 2 + 1];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> arr[i];
    init_segment_tree(1, N, 1);
    cin >> M;
    for(int i = 0, op; i < M; i++) {
        cin >> op;
        if(op == 1) {
            int l, r, n;
            cin >> l >> r >> n;
            update_segment_tree_range(1, N, 1, l, r, n);
        } else if(op == 2) {
            int idx;
            cin >> idx;
            cout << sum_segment_tree(1, N, 1, idx, idx) << '\n';
        }
    }
    return 0;
}