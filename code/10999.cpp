// https://www.acmicpc.net/problem/10999
// 구간 합 구하기 2
// 세그먼트 트리(Segment Tree), 느리게 갱신되는 세그먼트 트리
// 2042번(구간 합 구하기) 코드에서 update_lazy, update_segment_tree_range 추가 및 sum_segment_tree 에 update_lazy 추가
// 주의 : 아래의 update 함수는 arr 을 변경하지 않음

// 느리게 갱신되는 세그먼트 트리(Segment Tree with Lazy Propagation)
//  : [a,b] 범위에 대해 c 의 값을 더하려면 기존의 update 함수를 N(=b-a+1)번 호출해야하므로 Nlog(N) 의 시간복잡도를 가짐
//    이는 arr 을 직접 update 할 때의 O(N) 보다 느리므로 이를 해결하기 위한 개념

#include <iostream>
using namespace std;
int N, M, K;
long long arr[1000001];
long long segment_tree[4000001], lazy[4000001];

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
void update_lazy(int start, int end, int node) {
    if(lazy[node] != 0) { // lazy 에 값이 있을 때
        segment_tree[node] += ((end - start + 1) * lazy[node]); // 자기 자신에게 값을 더하고
        if(start != end) { // 자식에게 전파
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
}

// start, end : arr 의 시작, 끝 index
// left, right : 구간 합을 구하려는 arr 범위
long long sum_segment_tree(int start, int end, int node, int left, int right) {
    update_lazy(start, end, node); // 추가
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

void update_segment_tree_range(int start, int end, int node, int left, int right, long long diff) {
    update_lazy(start, end, node);
    if(left > end || right < start) {
        return;
    }
    if(left <= start && end <= right) { // 현재 노드의 모든 자식 노드가 범위에 속하면
        segment_tree[node] += ((end - start + 1) * diff); // 해당 노드까지만 업데이트하고
        if(start != end) { // 자식 노드들은 lazy 값만 표시
            lazy[node * 2] += diff;
            lazy[node * 2 + 1] += diff;
        }
        return; // 더 이상 진행하지 않고 lazy 에 값을 보관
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

    cin >> N >> M >> K;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1);
    for(int i = 0; i < M + K; i++) {
        int op, a, b;
        cin >> op >> a >> b;
        if(op == 1) { // [a,b] 구간의 각 요소에 c 를 더함
            long long c;
            cin >> c;
            update_segment_tree_range(1, N, 1, a, b, c);
        } else if(op == 2) { // [a,b] 구간 합 출력
            cout << sum_segment_tree(1, N, 1, a, b) << '\n';
        }
    }
    return 0;
}