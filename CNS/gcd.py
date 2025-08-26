import random
import matplotlib.pyplot as plt

def gcd(a, b):
    count = 0
    while b != 0:
        a, b = b, a % b
        count += 1
    return a, count
a, b = 30, 18
print("GCD({}, {}) = {}".format(a, b, gcd(a, b)[0]))
print("GCD({}, {}) = {}".format(b, a, gcd(b, a)[0]))

def rand_ndigit(n):
    return random.randint(10**(n-1), 10**n - 1)

x, y = [], []
for n in range(1, 7):  
    total = 0
    for _ in range(100):
        a = rand_ndigit(n)
        b = rand_ndigit(n)
        _, cnt = gcd(a, b)
        total += cnt
    x.append(n)
    y.append(total/100)

plt.plot(x, y, marker='o')
plt.title("Avg Iterations vs Digits (n,n)")
plt.xlabel("Number of digits")
plt.ylabel("Average Iterations")
plt.grid(True)
plt.show()

# Case (b): First number fixed digits, second varies
x2, y2 = [], []
fixed_digits = 3
for m in range(3, 8):   # second number digits 3 to 7
    total = 0
    for _ in range(100):
        a = rand_ndigit(fixed_digits)
        b = rand_ndigit(m)
        _, cnt = gcd(a, b)
        total += cnt
    x2.append(m)
    y2.append(total/100)

plt.plot(x2, y2, marker='o')
plt.title("Avg Iterations (first fixed at 3 digits)")
plt.xlabel("Digits of second number")
plt.ylabel("Average Iterations")
plt.grid(True)
plt.show()



#decimal number cha mod is 10 decimal mod x 