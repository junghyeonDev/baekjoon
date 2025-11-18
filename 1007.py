# https://www.acmicpc.net/problem/1007
# 벡터 매칭
# 수학, 브루트포스

import sys
import math
import itertools
for _ in range(int(sys.stdin.readline())):
    N = int(sys.stdin.readline())
    point = []
    sum_x = 0
    sum_y = 0
    res = math.inf
    for _ in range(N):
        x, y = map(int, sys.stdin.readline().split())
        sum_x += x
        sum_y += y
        point.append([x, y])
    combi = list(map(list, itertools.combinations(point, N // 2))) # N 은 짝수
    for case in combi[:(len(combi) // 2)]:
        sum_x_cur = sum([row[0] for row in case])
        sum_y_cur = sum([row[1] for row in case])
        res = min(res, math.sqrt((2 * sum_x_cur - sum_x) ** 2 + (2 * sum_y_cur - sum_y) ** 2))
        # 2 * sum_x_cur - sum_x = sum(x1 - x2), vec(x2->x1), 순서무관
    print(res)