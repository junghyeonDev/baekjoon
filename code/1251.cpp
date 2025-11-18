// https://www.acmicpc.net/problem/1251
// 단어 나누기
// 문자열, 구현, 브루트포스

#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, result = "z";
    cin >> s;
    for(int i = 0; i < s.length() - 1; i++) {
        for(int j = i + 1; j < s.length() - 1; j++) {
            string temp;
            for(int k = i; k >= 0; k--) {
                temp += s[k];
            }
            for(int k = j; k > i; k--) {
                temp += s[k];
            }
            for(int k = s.length() - 1; k > j; k--) {
                temp += s[k];
            }
            if(temp < result) {
                result = temp;
            }
        }
    }
    cout << result;
    return 0;
}