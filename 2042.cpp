// https://www.acmicpc.net/problem/2042
// 구간 합 구하기
// 세그먼트 트리(Segment Tree)
// 세그먼트 트리에서 한 단계 더 응용된 자료구조로
// 펜윅 트리(Fenwick Tree, Binary Indexed Tree) 를 사용할 수도 있다.

#include <iostream>
using namespace std;
int N, M, K;
long long arr[1000001]; // 수열, idx : 1 ~ N
long long segment_tree[4000001]; // 세그먼트 트리, idx : 1 ~

// start, end : arr 의 시작, 끝 index
long long init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = arr[start];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

// start, end : arr 의 시작, 끝 index
// left, right : 구간 합을 구하려는 arr 범위
long long sum_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return 0;
    }
    if(left <= start && end <= right) { // 범위 안에 있는 경우에 한해서만 더함
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return sum_segment_tree(start, mid, node * 2, left, right)
         + sum_segment_tree(mid + 1, end, node * 2 + 1, left, right);
}

// start, end : arr 의 시작, 끝 index
// index : 수정하려는 노드의 index
// diff : 수정 값에 대한 변화(delta) 값 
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

    cin >> N >> M >> K;
    for(int i = 1; i <= N; i++) { // initial value
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1); // arr 의 [1,N] 구간에 대해 segment_tree[1] 부터 구간 합 트리 생성
    for(int i = 0; i < M + K; i++) { // operation
        int op, a;
        long long b;
        cin >> op >> a >> b;
        if(op == 1) { // arr[a] 를 b 로 변경
            update_segment_tree(1, N, 1, a, b - arr[a]);
            arr[a] = b;
        } else if(op == 2) { // [a,b] 구간 합 출력
            cout << sum_segment_tree(1, N, 1, a, (int)b) << '\n';
        }
    }
    return 0;
}