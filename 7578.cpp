// https://www.acmicpc.net/problem/7578
// 공장
// 세그먼트 트리
// 두 개열의 순열을 같은 요소끼리 연결했을 때 교차점의 수 출력
// => 하나의 순열을 기준으로 값 압축, 다른 순열 순서대로 세그먼트 트리

#include <iostream>
using namespace std;
int N, arr1[500001], arr2[500001], idx[1000001];
int segment_tree[4 * 500000 + 1];

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = 0;
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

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

int update_segment_tree(int start, int end, int node, int index) {
    if(index < start || end < index) {
        return segment_tree[node];
    }
    segment_tree[node]++; // diff 1 고정
    if(start == end) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = update_segment_tree(start, mid, node * 2, index)
                              + update_segment_tree(mid + 1, end, node * 2 + 1, index);
}

long long solve() {
    init_segment_tree(1, N, 1);
    long long result = 0;
    for(int i = 1; i <= N; i++) {
        result += sum_segment_tree(1, N, 1, idx[arr2[i]], N);
        update_segment_tree(1, N, 1, idx[arr2[i]]);
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr1[i];
        idx[arr1[i]] = i; // 값 압축
    }
    for(int i = 1; i <= N; i++) {
        cin >> arr2[i];
    }
    cout << solve();
    return 0;
}