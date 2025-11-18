// https://www.acmicpc.net/problem/7469
// K번째 수
// 세그먼트 트리, 머지 소트 트리, 이분 탐색
// 문제의 조건에서 배열은 서로 다른 수로 구성되어있다.
// 따라서 [l,r] 구간에 대해 mid 보다 작은 수가 K 가 되도록하는 r 의 최솟값을 찾는다.
// 이때 최종 답안은 r - 1 이 되고 r - 1 이 [l,r] 구간에 존재함이 보장된다.

#include <iostream>
#include <vector>
using namespace std;
int N, arr[100001], M;
vector<int> merge_sort_tree[400001];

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
        if(left[l] < right[r]) 
            result.push_back(left[l++]);
        else
            result.push_back(right[r++]);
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

// num 보다 작거나 같은 수의 개수를 반환
int count(int start, int end, int node, int left, int right, int num) {
    if(end < left || right < start)
        return 0;
    if(left <= start && end <= right)
        return lower_bound(merge_sort_tree[node].begin(), merge_sort_tree[node].end(), num) - merge_sort_tree[node].begin();
    int mid = (start + end) / 2;
    return count(start, mid, node * 2, left, right, num)
         + count(mid + 1, end, node * 2 + 1, left, right, num);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++)
        cin >> arr[i];
    init(1, N, 1);
    for(int i = 0, a, b, k; i < M; i++) {
        cin >> a >> b >> k;
        int l = -1e9, r = 1e9;
        while(l <= r) {
            int mid = (l + r) / 2;
            if(count(1, N, 1, a, b, mid) < k)
                l = mid + 1;
            else
                r = mid - 1;
        }
        cout << r << '\n';
    }
    return 0;
}