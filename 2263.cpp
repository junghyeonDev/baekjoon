// https://www.acmicpc.net/problem/2263
// 트리의 순회
// 트리, 분할 정복, 재귀

#include <iostream>
using namespace std;
int N;
int post_to_in_root[100001], inorder[100001], postorder[100001];

// in, post : inorder, postorder 의 시작 index
void preorder(int in, int post, int len) {
    if(len <= 0) {
        return;
    }
    int in_root = post_to_in_root[postorder[post + len - 1]]; // inorder 의 root index
    int left = in_root - in; // in_root - in_start
    int right = (in + len - 1) - in_root; // in_end - in_root
    printf("%d ", inorder[in_root]);
    preorder(in, post, left);
    preorder(in_root + 1, post + left, right);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> inorder[i];
        post_to_in_root[inorder[i]] = i; // postorder 의 마지막 요소는 root 노드
    }
    for(int i = 0; i < N; i++) {
        cin >> postorder[i];
    }
    preorder(0, 0, N);
    return 0;
}