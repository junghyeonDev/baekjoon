# https://www.acmicpc.net/problem/2915
# 로마 숫자 재배치
# 구현, 전처리

ch = ['I', 'V', 'X', 'L', 'C']
ones = ['', 'I', 'II', 'III', 'IV', 'V', 'VI', 'VII', 'VIII', 'IX'] # 1~9
tens = ['', 'X', 'XX', 'XXX', 'XL', 'L', 'LX', 'LXX', 'LXXX', 'XC'] # 10~90
nums = {}
for n in range(1, 100):
    one = n % 10
    ten = n // 10
    cnt = [ones[one].count(ch[i]) + tens[ten].count(ch[i]) for i in range(5)]
    idx = int(''.join([str(i) for i in cnt]))
    if not idx in nums:
        nums[idx] = []
    nums[idx].append(n)
s = input()
cnt = [s.count(ch[i]) for i in range(5)]
idx = int(''.join([str(i) for i in cnt]))
num = min(nums[idx])
print(tens[num // 10] + ones[num % 10])