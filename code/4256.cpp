// https://www.acmicpc.net/problem/4256
// 트리
// 트리, 분할 정복, 재귀

#include <iostream>
using namespace std;
int T, N;
int pre_to_in_root[100001], preorder[100001], inorder[100001];

// pre, in : preorder, inorder 의 시작 index
void postorder(int pre, int in, int len) {
    if(len <= 0) {
        return;
    }
    int in_root = pre_to_in_root[preorder[pre]]; // inorder 의 root index
    int left = in_root - in;
    int right = (in + len - 1) - in_root;
    postorder(pre + 1, in, left);
    postorder(pre + 1 + left, in_root + 1, right);
    printf("%d ", inorder[in_root]);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int tc = 0; tc < T; tc++) {
        cin >> N;
        for(int i = 0; i < N; i++) {
            cin >> preorder[i];
        }
        for(int i = 0; i < N; i++) {
            cin >> inorder[i];
            pre_to_in_root[inorder[i]] = i; // preorder 의 시작 요소는 root 노드 
        }
        postorder(0, 0, N);
        printf("\n");
    }
    return 0;
}