import numpy as np

# Generates values from [start, stop) with fixed step 2; result is [0, 2, 4, 6, 8]
a1 = np.arange(0, 11, 2)
print(a1)

# Generates exactly 100 evenly spaced points from 0.0 to 1.0 (both endpoints included by default)
a2 = np.linspace(0, 1, 4)
print(a2)

# Special cases

# NumPy casts step=0.5 to int (step=0) before running the loop, while length is computed as ceil((5-0)/0.5)=10; yields an array of 10 zeros
x1 = np.arange(0, 5.1, 0.5)
x2 = np.arange(0, 5, 0.5, dtype=int)    # int(start+step) - int(start) = int(0.5) - int(0) = 0 - 0 = 0
x4 = np.arange(0, 5, 1)
print(x1)
print(x2)
print(x4)

# Truncates toward zero during integer casting; negative steps round toward zero (-2.5 -> -2), distorting spacing
x3 = np.arange(-3, 3, 0.5, dtype=int)   # int(start+step) - int(start) = int(-2.5) - int(-3) = -2 - (-3) = 1
x5 = np.arange(-3, 3.1, 0.5)
print(x3)
print(x5)


# signal1 = np.linspace(0, 1, 10, endpoint=False)
signal1 = np.linspace(0, 1, 10,)
signal2 = np.arange(0, 1, 0.1)

print(signal1)
print(signal2)

# np.set_printoptions(precision=1)
missing_data = np.full((4, 2), np.nan)
print(missing_data)

unvisited = np.full((4, 2), -1)
print(unvisited)
