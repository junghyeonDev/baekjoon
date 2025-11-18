// https://www.acmicpc.net/problem/1395
// 스위치
// 세그먼트 트리, 느리게 갱신되는 세그먼트 트리

#include <iostream>
using namespace std;
int N, M; // N : 스위치 수, M : query 수 (N,M <= 100k)
bool lazy[400001]; // on/off 상태를 변경해야함을 의미하므로 true/false
int segment_tree[400001]; // 켜진 스위치의 수에 대한 Segment Tree

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = 0; // 초기 상태 : 꺼짐
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

void update_lazy(int start, int end, int node) {
    if(lazy[node]) { // [start,end] 구간 내 모든 스위치의 상태를 변경해야함을 의미
        segment_tree[node] = (end - start + 1) - segment_tree[node]; // on/off 상태 변경
        if(start != end) {
            lazy[node * 2] = !lazy[node * 2];
            lazy[node * 2 + 1] = !lazy[node * 2 + 1];
        }
        lazy[node] = false;
    }
}

// [left,right] 구간 내 스위치의 state 변경
void update_segment_tree_range(int start, int end, int node, int left, int right) {
    update_lazy(start, end, node);
    if(left > end || right < start) {
        return;
    }
    if(left <= start && end <= right) {
        segment_tree[node] = (end - start + 1) - segment_tree[node];
        if(start != end) {
            lazy[node * 2] = !lazy[node * 2];
            lazy[node * 2 + 1] = !lazy[node * 2 + 1];
        }
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree_range(start, mid, node * 2, left, right);
    update_segment_tree_range(mid + 1, end, node * 2 + 1, left, right);
    segment_tree[node] = segment_tree[node * 2] + segment_tree[node * 2 + 1];
}

// count_segment_tree
int count_light(int start, int end, int node, int left, int right) {
    update_lazy(start, end, node);
    if(left > end || right < start) {
        return 0;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return count_light(start, mid, node * 2, left, right)
         + count_light(mid + 1, end, node * 2 + 1, left, right);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    init_segment_tree(1, N, 1);
    for(int i = 0; i < M; i++) {
        int op, A, B;
        cin >> op >> A >> B;
        if(op == 0) { // [A,B] 구간에 대해 스위치 상태 반전
            update_segment_tree_range(1, N, 1, A, B);
        } else if(op == 1) { // [A,B] 구간에 대해 켜져있는 스위치 수 출력
            cout << count_light(1, N, 1, A, B) << '\n';
        }
    }
    return 0;
}