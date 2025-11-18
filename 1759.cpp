// https://www.acmicpc.net/problem/1759
// 암호 만들기
// 백트래킹, dfs

#include <iostream>
#include <algorithm>
using namespace std;
int L, C, vowel = 0, conso = 0;
char ch[15], arr[15];

void dfs(int idx) {
	if(vowel + conso == L) {
		if(vowel >= 1 && conso >= 2) {
			for(int i = 0; i < L; i++)
				cout << arr[i];
			cout << '\n';
		}
		return;
	}
	if(idx == C) return;
	for(int i = idx; i < C; i++) {
		bool is_vowel = (ch[i] == 'a' || ch[i] == 'e' || ch[i] == 'i' || ch[i] == 'o' || ch[i] == 'u');
		arr[vowel + conso] = ch[i];
		(is_vowel ? vowel : conso)++;
		dfs(i + 1);
		(is_vowel ? vowel : conso)--;
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> L >> C;
	for(int i = 0; i < C; i++)
		cin >> ch[i];
	sort(ch, ch + C);
	dfs(0);
	return 0;
} 