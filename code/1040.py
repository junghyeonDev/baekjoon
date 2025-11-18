# https://www.acmicpc.net/problem/1040
# 정수
# 그리디 or dp + bismask
# 아래 코드는 그리디 활용

def solve(N, K): # N : str, K : int
    count_kind = len(set(list(N))) # count used kind of num
    if count_kind == K:
        print(N)
        return
    for fix_index in range(len(N) - 1, -1, -1): # l - 1, l - 2, ..., 0
        for check in range(int(N[fix_index]) + 1, 10): # N[fix] ~ 9
            fixed = N[:fix_index] + chr(ord('0') + check)
            kind_left = K - len(set(list(fixed)))
            len_left = len(N) - fix_index - 1
            if kind_left < 0 or kind_left > len_left: # 현재의 fixed + @ 로 K 개의 종류를 만족할 수 없는 경우
                continue
            # 위 조건을 통과하였으므로 fixed + @ 로 조건 만족 가능
            used, unused = [], []
            for i in range(10): # cal used, unused
                c = chr(ord('0') + i)
                if c in fixed:
                    used.append(c)
                else:
                    unused.append(c)
            if kind_left == 0: # fixed 만으로 조건 만족, used 중 가장 작은 수로 나머지 채움
                print(fixed + str(used[0]) * len_left)
                return
            # fixed 와 unused 로 result 형성
            result = fixed + '0' * (len_left - kind_left) # 가장 작은 수인 '0'을 그리디하게 채우고
            for i in unused[:kind_left]: # 조건에 만족할 수 있도록 unused 중 kind_left 만큼 마지막에 추가
                result += i
            print(result)
            return
    # len(N) 자리 수로는 조건 만족이 불가능하여 더 긴 자리 수가 필요한 경우
    # 10000234... 꼴
    length = max(K, len(N) + 1)
    print('1' + '0' * (length - K + 1) + '23456789'[:K - 2])

N,K = input().split()
solve(N, int(K))