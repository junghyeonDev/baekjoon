# https://www.acmicpc.net/problem/10986
# 나머지 합
# 누적 합
# 누적 합을 M 으로 나눈 나머지가 0 이거나 값이 같은 경우의 수 출력

import math
import sys
input = sys.stdin.readline

N,M = map(int,input().split())
arr = list(map(int,input().split()))
RS = [0] * N
cnt = [0] * M
RS[0] = arr[0] % M
cnt[RS[0]] += 1
for i in range(1, N):
    RS[i] = (arr[i] + RS[i - 1]) % M
    cnt[RS[i]] += 1
res = cnt[0]
for n in cnt:
    res += math.comb(n, 2)
print(res)