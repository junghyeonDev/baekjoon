// https://www.acmicpc.net/problem/5670
// 휴대폰 자판
// 트라이
// radix tree 로도 해결 가능할 것 같다.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int ALPHABET = 26;
struct trie {
    trie* child[ALPHABET];
    int cnt_child;
    bool finish;

    trie() : cnt_child(0), finish(false) { // 생성자
        for(int i = 0; i < ALPHABET; i++) {
            child[i] = nullptr;
        }
    }

    ~trie() { // 소멸자
        for(int i = 0; i < ALPHABET; i++) {
            if(child[i]) {
                delete child[i];
            }
        }
    }

    void insert(const char* key) {
        if(*key == '\0') {
            finish = true;
            return;
        }
        int idx = *key - 'a';
        if(child[idx] == nullptr) {
            child[idx] = new trie;
            cnt_child++;
        }
        child[idx]->insert(key + 1);
    }

    // bool find(const char* key) {
    //     if(*key == '\0') {
    //         return finish;
    //     }
    //     int idx = *key - 'a';
    //     if(child[idx] == nullptr) {
    //         return false;
    //     }
    //     return child[idx]->find(key + 1);
    // }
};

trie* dictionary;
int result = 0;
// root 아래 단어의 수를 반환
// 직접 문자를 입력해야한 후 이동한 trie 자식 노드의 단어의 수만큼 result 증가
int solve(trie* root) {
    if(root->finish && root->cnt_child == 0) {
        return 1;
    }
    int num_path = root->cnt_child + (root->finish ? 1 : 0);
    int count_word = (root->finish ? 1 : 0);
    for(int i = 0; i < ALPHABET; i++) {
        trie* t = root->child[i];
        if(t == nullptr) {
            continue;
        }
        int child_count_word = solve(t);
        count_word += child_count_word;
        if(root == dictionary || num_path > 1) {
            result += child_count_word;
        }
    }
    return count_word;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N;
    while(cin >> N) {
        dictionary = new trie;
        for(int i = 0; i < N; i++) {
            string s;
            cin >> s;
            dictionary->insert(s.c_str());
        }
        result = 0;
        solve(dictionary);
        cout << fixed;
        cout.precision(2);
        cout << ((double)result / N) << '\n';
        delete dictionary;
    }
    return 0;
}