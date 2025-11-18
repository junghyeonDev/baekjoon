# https://www.acmicpc.net/problem/1020
# 디지털 카운터
# 중복조합을 활용한 풀이
# 보통 dp 로 풀이
# dp[len][cnt] : 길이가 len 이고 선분이 cnt 인 수 중 조건에 맞는 가장 작은 수

import sys
from itertools import combinations_with_replacement as combi_rpl

digital_count = [6,2,5,5,4,5,6,3,7,5]
count_dict = {2:[1],3:[7],4:[4],5:[2,3,5,9],6:[0,6],7:[8]}
N = len(num:=input())
total = sum(digital_count[int(i)] for i in num)

for length in range(1, N + 1): # num 의 아래 length 자리에 대해 체크
    check = num[-length:]
    needed = sum(digital_count[int(i)] for i in check)
    possible = []
    for cur in combi_rpl(count_dict, length):
        if sum(cur) != needed:
            continue
        for n in range(int(check[0]) + 1, 10):
            if not digital_count[n] in cur:
                continue
            left = list(cur)
            left.remove(digital_count[n])
            possible.append(int(str(n) + ''.join(map(str,sorted(count_dict[i][0] for i in left)))))
    if len(possible) > 0:
        print(min(possible) - int(check))
        sys.exit(0)
overflow = []
for cur in combi_rpl(count_dict, N):
    if sum(cur) != total:
        continue
    overflow.append(int(''.join(map(str,sorted(count_dict[i][0] for i in cur)))))
print(min(overflow) - int(num) + 10 ** N)