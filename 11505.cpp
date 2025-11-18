// https://www.acmicpc.net/problem/11505
// 구간 곱 구하기
// 세그먼트 트리(Segment Tree)
// 2042번(구간 합 구하기) 코드에서 약간 수정
// + 연산을 * 연산 및 MOD 연산으로 변경
// segment_tree 의 기본값을 1 로 변경
// update 과정에서
// from or to 가 0 인 경우, 기존 segment_tree[node] 활용이 불가하므로
// 자식 노드를 먼저 update 한 후 부모 노드를 update

#include <iostream>
#define MOD 1000000007
using namespace std;
int N, M, K;
long long arr[1000001]; // 수열, idx : 1 ~ N
long long segment_tree[4000001]; // 세그먼트(곱) 트리, idx : 1 ~

// start, end : arr 의 시작, 끝 index
long long init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = arr[start];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = (init_segment_tree(start, mid, node * 2)
                              * init_segment_tree(mid + 1, end, node * 2 + 1))
                              % MOD;
}

// start, end : arr 의 시작, 끝 index
// left, right : 구간 합을 구하려는 arr 범위
long long multiply_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return 1;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return (multiply_segment_tree(start, mid, node * 2, left, right)
         * multiply_segment_tree(mid + 1, end, node * 2 + 1, left, right))
         % MOD;
}

// start, end : arr 의 시작, 끝 index
// index : 수정하려는 노드의 index
// from, to : 기존 값과 수정 값
void update_segment_tree(int start, int end, int node, int index, long long from, long long to) {
    if(index < start || index > end) {
        return;
    }
    if(start == end) {
        segment_tree[node] = to;        
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree(start, mid, node * 2, index, from, to);
    update_segment_tree(mid + 1, end, node * 2 + 1, index, from, to);
    segment_tree[node] = (segment_tree[node * 2] * segment_tree[node * 2 + 1]) % MOD;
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
            update_segment_tree(1, N, 1, a, arr[a], b);
            arr[a] = b;
        } else if(op == 2) { // [a,b] 구간 합 출력
            cout << multiply_segment_tree(1, N, 1, a, (int)b) << '\n';
        }
    }
    return 0;
}