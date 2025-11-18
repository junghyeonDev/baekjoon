// https://www.acmicpc.net/problem/14428
// 수열과 쿼리 16
// 세그먼트 트리
//  1. 가장 작은 값의 인덱스로 세그먼트 트리 구성
//  2. min, max 세그먼트 트리에서의 update 함수 구현

#include <iostream>
#include <algorithm>
#define INF 1e9 + 1
using namespace std;
int N, M;
int arr[100001];
int segment_tree[400001]; // 구간 내 가장 작은 값의 인덱스를 저장

// arr[0] == INF
int get_min_value_index(int idx1, int idx2) {
    return arr[idx1] == arr[idx2] ? min(idx1, idx2) : (arr[idx1] < arr[idx2] ? idx1 : idx2);
}

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = start;
    }
    int mid = (start + end) / 2;
    int idx1 = init_segment_tree(start, mid, node * 2);
    int idx2 = init_segment_tree(mid + 1, end, node * 2 + 1);
    return segment_tree[node] = get_min_value_index(idx1, idx2);
}

int update_segment_tree(int start, int end, int node, int index) {
    if(index < start || end < index) { // 본 문제 핵심, 범위가 넘어가도 update 에 영향o
        return segment_tree[node];
    }
    if(start == end) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    int idx1 = update_segment_tree(start, mid, node * 2, index);
    int idx2 = update_segment_tree(mid + 1, end, node * 2 + 1, index);
    return segment_tree[node] = get_min_value_index(idx1, idx2);
}

// [left,right] 구간에 대해 가장 작은 값의 인덱스를 반환
int query(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return 0; // arr[0] == INF
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    int idx1 = query(start, mid, node * 2, left, right);
    int idx2 = query(mid + 1, end, node * 2 + 1, left, right);
    return get_min_value_index(idx1, idx2);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    arr[0] = INF;
    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1);
    cin >> M;
    for(int i = 0; i < M; i++) {
        int op, a, b;
        cin >> op >> a >> b;
        if(op == 1) {
            arr[a] = b;
            update_segment_tree(1, N, 1, a);
        } else if(op == 2) {
            cout << query(1, N, 1, a, b) << '\n';
        }
    }
    return 0;
}