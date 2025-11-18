// https://www.acmicpc.net/problem/1918
// 후위 표기식
// 스택, 중위 표기식을 후위 표기식으로 변환
// <알고리즘>
//  1) 피연산자('A'~'Z') 바로 출력
//  2) 연산자는 자신보다 우선순위가 크거나 같은 것을 스택에서 pop, 자신을 스택에 push
//  3) '(' 는 바로 push
//  4) ')' 는 '('가 나올 때까지 pop

#include <iostream>
#include <stack>
using namespace std;
string inorder, postorder;

void transform() {
    stack<char> s;
    for(char c : inorder) {
        if('A' <= c && c <= 'Z') {
            postorder += c;
            continue;
        }
        if(c == '(') {
           s.push(c);
           continue; 
        }
        if(c == ')') {
            while(s.top() != '(') {
                postorder += s.top();
                s.pop();
            }
            s.pop();
            continue;
        }
        if(c == '+' || c == '-') {
            while(!s.empty() && (s.top() != '(' && s.top() != ')')) { // CHECK
                postorder += s.top();
                s.pop();
            }
            s.push(c);
            continue;
        }
        if(c == '*' || c == '/') {
            while(!s.empty() && (s.top() == '*' || s.top() == '/')) { // CHECK
                postorder += s.top();
                s.pop();
            }
            s.push(c);
            continue;
        }
    }
    while(!s.empty()) {
        postorder += s.top();
        s.pop();
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> inorder;
    transform();
    cout << postorder;
    return 0;
}