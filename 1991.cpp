// https://www.acmicpc.net/problem/1991
// 트리 순회
// 이진 트리 전위, 중위, 후위 순회

#include <iostream>

using namespace std;
int N;
int tree[26][2]; // [i][j], i : 'A' ~ 'Z', left child node : j = 0, right child node : j = 1

void preorder(int root) {
    if(root == -1) return;
    cout << (char)('A' + root);
    preorder(tree[root][0]);
    preorder(tree[root][1]);
}

void inorder(int root) {
    if(root == -1) return;
    inorder(tree[root][0]);
    cout << (char)('A' + root);
    inorder(tree[root][1]);
}

void postorder(int root) {
    if(root == -1) return;
    postorder(tree[root][0]);
    postorder(tree[root][1]);
    cout << (char)('A' + root);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        char root, left, right;
        cin >> root >> left >> right;
        tree[root - 'A'][0] = left == '.' ? -1 : left - 'A';
        tree[root - 'A'][1] = right == '.' ? -1 : right - 'A';
    }
    preorder(0);
    cout << '\n';
    inorder(0);
    cout << '\n';
    postorder(0);
    return 0;
}