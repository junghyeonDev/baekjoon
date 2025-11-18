// https://www.acmicpc.net/problem/1342
// 행운의 문자열
// 브루트포스
// c++ algorithm header 의 next_permutation 으로 깔끔하게 해결가능
// next_permutation : container 를 operator< 에 의한 오름차순대로(사전순처럼) 다음 순열으로 재정렬
//                    다음 순열이 존재하면 true 반환 -> 정렬 후 do-while 문 사용

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int res;
string s;
vector<char> v;

int main() {
    int res = 0;
    cin >> s;
    for(char c : s) {
        v.push_back(c);
    }
    sort(v.begin(), v.end()); // 오름차순 가장 낮은 상태에서 시작
    do { // 정렬 상태에서부터
        bool lucky = true;
        for(auto iter = v.begin(); iter + 1 != v.end(); iter++) { // 문제 조건 체크
            if(*iter == *(iter + 1)) {
                lucky = false;
                break;
            }
        }
        if(lucky) {
            res++;
        }
    } while(next_permutation(v.begin(), v.end())); // 마지막까지
    cout << res;
    return 0;
}