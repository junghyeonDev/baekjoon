// https://www.acmicpc.net/problem/5639
// 이진 검색 트리
// 트리, 재귀

#include <iostream>
using namespace std;

typedef struct node {
    struct node* left;
    struct node* right;
    int value;
} Node;

void insert(int n, Node* cur) {
    Node* parent = cur;
    while(true) {
        if(cur == NULL) {
            cur = new Node;
            cur->value = n;
            cur->left = NULL;
            cur->right = NULL;
            if(cur->value < parent->value) {
                parent->left = cur;
            } else {
                parent->right = cur;
            }
            break;
        } else if(n < cur->value) {
            parent = cur;
            cur = cur->left;
        } else {
            parent = cur;
            cur = cur->right;
        }
    }
}

void postorder(Node* node) {
    if(node == NULL) {
        return;
    }
    postorder(node->left);
    postorder(node->right);
    cout << node->value << '\n';
    delete node;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    Node* root = new Node;
    cin >> root->value;
    int n;
    while(cin >> n) {
        insert(n, root);
    }

    postorder(root);
    return 0;
}