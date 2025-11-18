// https://www.acmicpc.net/problem/19436
// 수열과 쿼리 37
// 세그먼트 트리

#include <iostream>
using namespace std;
int N, M;
pair<int,int> arr[100001], segment_tree[400001];

pair<int,int> operator+(pair<int,int> p1, pair<int,int> p2) {
	return {p1.first + p2.first, p1.second + p2.second};
}

pair<int,int> operator-(pair<int,int> p1, pair<int,int> p2) {
    return {p1.first - p2.first, p1.second - p2.second};
}

pair<int,int> init_segment_tree(int start, int end, int node) {
	if(start == end) return segment_tree[node] = arr[start];
	int mid = (start + end) / 2;
	return segment_tree[node] = init_segment_tree(start, mid, node * 2)
							  + init_segment_tree(mid + 1, end, node * 2 + 1);
}

pair<int,int> sum_segment_tree(int start, int end, int node, int left, int right) {
	if(left > end || right < start) return {0, 0};
	if(left <= start && end <= right) return segment_tree[node];
	int mid = (start + end) / 2;
	return sum_segment_tree(start, mid, node * 2, left, right)
		 + sum_segment_tree(mid + 1, end, node * 2 + 1, left, right);
}

void update_segment_tree(int start, int end, int node, int index, pair<int,int> diff) {
	if(index < start || end < index) return;
	segment_tree[node] = segment_tree[node] + diff;
	if(start == end) return;
	int mid = (start + end) / 2;
	update_segment_tree(start, mid, node * 2, index, diff);
	update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1, n; i <= N; i++) {
        cin >> n;
        (n % 2 ? arr[i].first : arr[i].second)++;
    }
    init_segment_tree(1, N, 1);
    cin >> M;
    for(int i = 0, op, a, b; i < M; i++) {
        cin >> op >> a >> b;
        if(op == 1) { // arr[a] = b
            pair<int,int> p = {0, 0};
            (b % 2 ? p.first : p.second)++;
            update_segment_tree(1, N, 1, a, p - arr[a]);
            arr[a] = p;
        } else { // arr[a] ~ arr[b]
            pair<int,int> p = sum_segment_tree(1, N, 1, a, b);
            cout << (op == 3 ? p.first : p.second) << '\n';
        }
    }
    return 0;
}