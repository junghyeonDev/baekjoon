// https://www.acmicpc.net/problem/5676
// 음주 코딩
// 세그먼트 트리

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <string>
using namespace std;
int N, K;
pair<int,int> arr[100001], segment_tree[400001];
string res;

pair<int,int> operator+(pair<int,int> p1, pair<int,int> p2) {
	return {p1.first + p2.first, p1.second + p2.second};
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

void update_segment_tree(int start, int end, int node, int index, int diff1, int diff2) {
	if(index < start || end < index) return;
	segment_tree[node] = segment_tree[node] + make_pair(diff1, diff2);
	if(start == end) return;
	int mid = (start + end) / 2;
	update_segment_tree(start, mid, node * 2, index, diff1, diff2);
	update_segment_tree(mid + 1, end, node * 2 + 1, index, diff1, diff2);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	// arr[i]~arr[j] 음수 홀짝, 0 존재여부
	while(cin >> N >> K) {
		res = "";
		memset(arr, 0, sizeof(arr));
		for(int i = 1, n; i <= N; i++) {
			cin >> n;
			if(n <= 0) (n < 0 ? arr[i].first : arr[i].second)++;			
		}
		init_segment_tree(1, N, 1);
		for(int i = 0, a, b; i < K; i++) {
			char op;
			cin >> op >> a >> b;
			if(op == 'C') { // arr[a] = b;
				pair<int,int> p = {0, 0};
				if(b <= 0) (b < 0 ? p.first : p.second)++;					
				int diff1 = p.first - arr[a].first, diff2 = p.second - arr[a].second;
				update_segment_tree(1, N, 1, a, diff1, diff2);
				arr[a] = p;
			} else if(op == 'P') { // arr[a] ~ arr[b]				
				pair<int,int> p = sum_segment_tree(1, N, 1, a, b);
				if(p.second > 0) res += '0';
				else res += (p.first % 2 ? '-' : '+');
			}
		}
		cout << res << '\n';
	}
	return 0;
}	