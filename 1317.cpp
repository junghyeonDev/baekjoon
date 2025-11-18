// https://www.acmicpc.net/problem/1317
// 그룹 단어
// 문자열, 위상 정렬, 방향 비순환 그래프
// https://solved.ac/contribute/1317

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <string>
#include <vector>
using namespace std;
int N, ch[26];
vector<string> word;

bool is_group_word(string s) {
    bool result = true;
    memset(ch, 0, sizeof(ch));
    for(int i = 0, j; i < s.size(); i = j) {
        if(ch[s[i] - 'a']) {
            result = false;
            break;
        }
        ch[s[i] - 'a'] = 1;
        j = i;
        while(j < s.size() && s[j] == s[i]) {
            j++;
        }
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N;
	for(int i = 0; i < N; i++) {
		string s;
		cin >> s;
		if(!is_group_word(s)) {
			cout << "gg";
			return 0;
		}
		word.push_back(s);
	}
	while(true) {
		bool combined = false;
        for(auto it1 = word.begin(); !combined && it1 != word.end(); it1++) {
            auto target = word.end();
            for(auto it2 = word.begin(); it2 != word.end(); it2++) {
                if(it1 == it2 || it1->back() != it2->front()) {
                    continue;
                }
                if(it2->front() == it2->back()) { // 하나의 문자만으로 이루어진 단어
                    target = it2;
                    break;
                }
                target = it2;
            }
            if(target == word.end()) {
                continue;
            }
            string s = (*it1) + (*target);
            if(!is_group_word(s)) {
                cout << "gg";
                return 0;
            }
            word.erase(max(it1, target));
            word.erase(min(it1, target));
            word.push_back(s);
            combined = true;
        }
		if(!combined) {
			break;
		}
	}
	if(word.size() == 1) {
		cout << word[0];
		return 0;
	}
	string total = "";
	for(string s : word) {
		total += s;
	}
	cout << (is_group_word(total) ? "-_-" : "gg");
	return 0;
}