
import numpy as np


a = np.array([[1, 2], [3, 4]])
b = np.array([[5, 6], [7, 8]])

print(a)
print(b, end="\n\n")

# Stack vertically (Result is 4x2)
v_stack = np.concatenate((a, b), axis=0)    # Row-Major
print(v_stack)

# Stack horizontally (Result is 2x4)
h_stack = np.concatenate((a, b), axis=1)    # Column-Major
print(h_stack)

h_stack2 = np.concatenate((a, b), axis=-1)
print(h_stack2)