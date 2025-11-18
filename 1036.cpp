#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

struct base36{
	int benefit[60] = {0};
	bool operator<(const base36& b) const {
		for(int i = 59; i >= 0; i--) {
			if(benefit[i] > b.benefit[i]) {
				return true;
			}
			if(benefit[i] < b.benefit[i]) {
				return false;
			}
		}
		return false;
	}
} base[36];

int main() {
	int sum[60] = {0}; // 대략 60자리 이내
    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, K;
    cin >> N;
    for(int i = 0; i < N; i++) {
        string input;
        cin >> input;
        int length = input.length();
        for(int j = 0; j < length; j++) {
            char c = input[length - j - 1]; // 자릿수를 맞추기 위해 입력값의 뒤부터 처리
			if(c < 'A') {
				sum[j] += c - '0'; // '3' -> 3 추가
				base[c - '0'].benefit[j] += '9' - c + 26; // 입력된 '3'(c)중 36^j의 자리에 33의 이득 추가
			} else {
				sum[j] += c - 'A' + 10; // 'B' -> 11 추가
				base[c - 'A' + 10].benefit[j] += 'Z' - c; // 입력된 'B' 중 36^j 자리에 'Z' - 'B' 의 이득 추가
			}
        }
    }
    cin >> K;
	for(int i = 0; i < 59; i++) {
		sum[i + 1] += sum[i] / 36; // 입력된 수의 합 - 36^0의 자리부터 36^59자리까지 자리올림
		sum[i] %= 36;
		for(int j = 0; j < 36; j++) {
			base[j].benefit[i + 1] += base[j].benefit[i] / 36; // 각 base에 의한 이득 자리올림
			base[j].benefit[i] %= 36;
		}
	}
	sort(base, base + 36); // 이득이 많은 순서대로 정렬
	int length = 0;
	for(int i = 0; i < 59; i++) {
		for(int j = 0; j < K; j++) {
			sum[i] += base[j].benefit[i]; // 이득을 모두 더한 후
		}
		sum[i + 1] += sum[i] / 36; // 자리올림
		sum[i] %= 36;
		if(sum[i] != 0) {
			length = i;
		}
	}
	while(length >= 0) { // 출력
		printf("%c", (sum[length] > 9) ? 
				 	  sum[length] - 10 + 'A' :
				 	  sum[length] + '0');
		length--;
	}
	return 0;
}