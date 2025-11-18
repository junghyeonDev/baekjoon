// https://www.acmicpc.net/problem/13544
// 수열과 쿼리 3
// 머지 소트 트리
// 13537번(수열과 쿼리 1)에서 xor 연산만 추가

#include <iostream>
#include <vector>
#define MAX 100'000
using namespace std;
int N, arr[MAX + 1], M, last_ans = 0;
vector<int> merge_sort_tree[4 * MAX + 1];

void merge(vector<int> &left, vector<int> &right, vector<int> &result) {
    int l = 0, r = 0;
    while(l < left.size() || r < right.size()) {
        if(l == left.size()) {
            result.push_back(right[r++]);
            continue;
        }
        if(r == right.size()) {
            result.push_back(left[l++]);
            continue;
        }
        if(left[l] < right[r]) {
            result.push_back(left[l++]);
        } else {
            result.push_back(right[r++]);
        }
    }
}

void init(int start, int end, int node) {
    if(start == end) {
        merge_sort_tree[node].push_back(arr[start]);
        return;
    }
    int mid = (start + end) / 2;
    init(start, mid, node * 2);
    init(mid + 1, end, node * 2 + 1);
    merge(merge_sort_tree[node * 2], merge_sort_tree[node * 2 + 1], merge_sort_tree[node]);
}

int count(int start, int end, int node, int left, int right, int num) {
    if(end < left || right < start) {
        return 0;
    }
    if(left <= start && end <= right) {
        return merge_sort_tree[node].size()
            - (upper_bound(merge_sort_tree[node].begin(), merge_sort_tree[node].end(), num) - merge_sort_tree[node].begin());
    }
    int mid = (start + end) / 2;
    return count(start, mid, node * 2, left, right, num)
         + count(mid + 1, end, node * 2 + 1, left, right, num);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init(1, N, 1);
    cin >> M;
    for(int m = 0, a, b, c; m < M; m++) {
        cin >> a >> b >> c;
        last_ans = count(1, N, 1, a ^ last_ans, b ^ last_ans, c ^ last_ans);
        cout << last_ans << '\n';
    }
    return 0;
}