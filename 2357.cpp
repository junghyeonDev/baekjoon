// https://www.acmicpc.net/problem/2357
// 최솟값과 최댓값
// 세그먼트 트리(Segment Tree)
// 2042번(구간 합 구하기) 코드에서 약간 수정

#include <iostream>
#include <algorithm>
#define INF 1000000001
using namespace std;
int N, M;
int arr[1000001];
pair<int,int> segment_tree[4000001];

pair<int,int> min_max(pair<int,int> p1, pair<int,int> p2) {
    return {min(p1.first, p2.first), max(p1.second, p2.second)};
}

// start, end : arr 의 시작, 끝 index
pair<int,int> init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = {arr[start], arr[start]};
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = min_max(init_segment_tree(start, mid, node * 2), 
                                        init_segment_tree(mid + 1, end, node * 2 + 1));
}

// start, end : arr 의 시작, 끝 index
// left, right : 구간 합을 구하려는 arr 범위
pair<int,int> min_max_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return {INF, 0};
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return min_max(min_max_segment_tree(start, mid, node * 2, left, right), 
                   min_max_segment_tree(mid + 1, end, node * 2 + 1, left, right));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1);
    for(int i = 0; i < M; i++) {
        int from, to;
        cin >> from >> to;
        pair<int,int> query = min_max_segment_tree(1, N, 1, from, to);
        cout << query.first << ' ' << query.second << '\n';
    }
    return 0;
}