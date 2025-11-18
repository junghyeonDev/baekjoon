// https://www.acmicpc.net/problem/23046
// 큰 수 뒤집기
// 

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
string s;
vector<string> block;
int tri[2][2] = {{0, 0}, {0, 0}};

vector<string> split(string str, char sep) {
    istringstream iss(str);
    string buffer;
    vector<string> result;
    while(getline(iss, buffer, sep)) {
        result.push_back(buffer);
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> s;
    block = split(s, '-');




    return 0;
}