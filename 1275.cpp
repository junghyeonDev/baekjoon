// https://www.acmicpc.net/problem/1275
// 커피숍2
// 세그먼트 트리

#include <iostream>
#include <algorithm>
using namespace std;
int N, Q;
long long arr[100001];
long long segment_tree[400001];

long long init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = arr[start];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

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

void update_segment_tree(int start, int end, int node, int index, long long diff) {
    if(index < start || end < index) {
        return;
    }
    segment_tree[node] += diff;
    if(start == end) {
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree(start, mid, node * 2, index, diff);
    update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> Q;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1);
    for(int i = 0; i < Q; i++) {
        int x, y, a;
        long long b;
        cin >> x >> y >> a >> b;
        cout << sum_segment_tree(1, N, 1, max(1, min(x, y)), min(N, max(x, y))) << '\n';
        if(1 <= a && a <= N) {
            update_segment_tree(1, N, 1, a, b - arr[a]);
            arr[a] = b;
        }
    }
    return 0;
}