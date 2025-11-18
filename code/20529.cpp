#include <iostream>
using namespace std;

// MBTI - [E/I][S/N][T/F][J/P] (0/1)
int toInt(char* str);
int getDistance(int n1, int n2);
int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int T;
    cin >> T;
    for(int testCase = 0; testCase < T; testCase++) {
        bool existTripleMBTI = false;
        bool existMBTI[16] = {false};
        bool duplicatedMBTI[16] = {false};
        int N, result = 12;
        cin >> N;
        for(int i = 0; i < N; i++) {
            char input[5];
            cin >> input;
            int n = toInt(input);
            if(existMBTI[n]) {
                if(duplicatedMBTI[n]) {
                    existTripleMBTI = true;
                } else {
                    duplicatedMBTI[n] = true;
                }
            } else {
                existMBTI[n] = true;
            }
        }
        if(existTripleMBTI) {
            cout << 0;
            if(testCase != T) {
                cout << '\n';
            }
            continue;
        }

        int MBTI[32];
        int numPeople = 0;
        for(int i = 0; i < 16; i++) {
            if(existMBTI[i]) {
                MBTI[numPeople++] = i;
                if(duplicatedMBTI[i]) {
                    MBTI[numPeople++] = i;
                }
            }
        }
        for(int i = 0; i < numPeople - 2; i++) {
            for(int j = i + 1; j < numPeople - 1; j++) {
                for(int k = j + 1; k < numPeople; k++) {
                    int tempResult = getDistance(MBTI[i], MBTI[j])
                                   + getDistance(MBTI[j], MBTI[k])
                                   + getDistance(MBTI[k], MBTI[i]);
                    if(tempResult < result) {
                        result = tempResult;
                    }
                }
            }
        }

        cout << result;
        if(testCase != T) {
            cout << '\n';
        }
    }

    return 0;
}

int toInt(char* str) {
    int result = 0;
    result += (str[0] == 'I') ? 8 : 0;
    result += (str[1] == 'N') ? 4 : 0;
    result += (str[2] == 'F') ? 2 : 0;
    result += (str[3] == 'P') ? 1 : 0;
    return result;
}

// 0 <= n <= 15
int getDistance(int n1, int n2) {
    if(n1 == n2) {
        return 0;
    }
    int result = 0;
    int nXOR = n1 ^ n2;
    for(int i = 0; i < 4; i++) {
        if(nXOR & 0x01 << i) {
            result++;
        }
    }
    return result;
}