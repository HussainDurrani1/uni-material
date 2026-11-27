import numpy as np

# Allocates contiguous memory for a 3x3 matrix and zeroes all bytes; defaults to float64
a1 = np.zeros((3,3))

# Allocates contiguous memory for a 2x2 matrix and initializes all elements to 1.0 (float64)
a2 = np.ones((2,2))

# Vectorized scalar multiplication: multiplies every element in the 2x2 ones array by 5 via C loops
a3 = 5 * np.ones((2,2), dtype=np.int32)

# Directly creates a 2x2 array filled with value 7 without an extra multiplication step; infers int dtype from fill value
a4 = np.full((2,2), 7)

# Allocates raw memory without initializing bytes; faster than zeros/ones but contains uninitialized garbage values from RAM
a5 = np.empty((2,2))

# Prints 3x3 matrix of 0.
print(a1)
print(a1.dtype)

# Prints 2x2 matrix of 1.
print(a2)
print(a2.dtype)

# Prints 2x2 matrix of 5.
print(a3)
print(a3.dtype)

# Prints 2x2 matrix of integer 7s
print(a4)
print(a4.dtype)

# Prints 2x2 matrix containing arbitrary residual memory data
print(a5)
print(a5.dtype)
a5[:] = 69.0 
print(a5)

c = np.array([10, 20, 30], ndmin=2, dtype=np.float64)
print(c)

blank_image = np.zeros((5, 5), dtype=np.uint8)
print(blank_image)


bias_column = np.ones((5, 2))
print(bias_column)