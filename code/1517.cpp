// https://www.acmicpc.net/problem/1517
// 버블 소트
// 세그먼트 트리
// 특정 수열을 버블 소트할 때 발생하는 swap 횟수 출력 => Inversion Counting

#include <iostream>
#include <algorithm>
#include <vector>
#define MAX 1'000'000
using namespace std;
int N;
vector<pair<int,int>> v;
long long segment_tree[4 * MAX + 1], result = 0;

long long update_segment_tree(int start, int end, int node, int index, int diff) {
    if(index < start || end < index) {
        return segment_tree[node];
    }
    segment_tree[node] += diff;
    if(start == end) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = update_segment_tree(start, mid, node * 2, index, diff)
                              + update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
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

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1, num; i <= N; i++) {
        cin >> num;
        v.push_back({num, i});
    }
    sort(v.begin(), v.end(), greater<>());
    for(pair<int,int> &p : v) {
        result += sum_segment_tree(1, N, 1, 1, p.second);
        update_segment_tree(1, N, 1, p.second, 1);
    }
    cout << result;
    return 0;
}