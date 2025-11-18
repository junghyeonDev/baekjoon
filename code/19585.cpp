// https://www.acmicpc.net/problem/19585
// 전설
// 트라이

// 트라이(Trie) 자료구조
//  - 자동 완성, 사전 검색 등의 기능에 특화되어있는 트리 형태의 자료구조
//  - 노드의 구성요소 : 자식 노드 node*[26], 현재 위치 단어 존재 여부 finish
//  - insert, find
//   ex) "word\0" : root -> w -> o -> r -> d -> '\0' 순서대로 탐색
//  - 탐색이 매우 빠르지만 많은 메모리를 사용함
//   -> Trie 의 공간 최적화 버전인 Radix Tree 도 존재

// Trie 내부의 find 함수말고 외부에서 hash_map 과 혼합된 형태로 탐색함
// color -> Trie, name -> hash_map 에 저장
// 이후 각 문자열(s)에 대해 color 의 root 부터 s 의 각 char 를 따라 순회
// 현재 위치의 finish == true 이면 이후 substr 이 hash_map 에 존재하면 'Yes'
// 그러한 경우가 s 전체에서 존재하지 않으면 'No' 출력

#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <memory.h>
#define MAX 1000
using namespace std;

const int ALPHABET = 26;
struct trie {
    trie* child[ALPHABET];
    bool finish;

    trie() : finish(false) { // 생성자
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

int C, N, Q;
trie *color;
unordered_set<string> name;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);    

    color = new trie;
    cin >> C >> N;
    string s;
    for(int i = 0; i < C; i++) {
        cin >> s;
        color->insert(s.c_str());
    }
    for(int i = 0; i < N; i++) {
        cin >> s;
        name.insert(s);
    }
    cin >> Q;
    for(int i = 0; i < Q; i++) {
        cin >> s;
        bool res = false;
        trie* cur = color; // 트라이를 root 부터 child 를 따라 탐색
        for(int j = 0; j < s.size(); j++) {
            int idx = s[j] - 'a';
            if(cur->child[idx] == nullptr) {
                break;
            }
            cur = cur->child[idx];
            if(cur->finish && name.find(s.substr(j + 1)) != name.end()) {
                res = true;
                break;
            }
        }
        cout << (res ? "Yes" : "No") << '\n';
    }
    delete color;
    return 0;
}