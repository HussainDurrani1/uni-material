
# ATTRIBUTES OF NUMPY ARRAY

import numpy as np

# A 2D Matrix (3 rows, 2 columns)
data = np.array([[10, 20], [30, 40], [50, 60]])
print(data)

shape = list(data.shape)
print(f"Shape: {data.shape}") # (3, 2)
print(f"Rows: {shape[0]} & Columns: {shape[1]}")
print(f"Size:  {data.size}")  # 6
print(f"Dims:  {data.ndim}")  # 2
print(f"Type:  {data.dtype}") # int64 (on most systems)
print(f"DataType Size:  {data.itemsize} Bytes") # 8 Bytes


values = np.zeros((2, 3, 2))
print(values)

print(f"Shape: {values.shape}") # (2, 3, 2)
print(f"Size:  {values.size}")  # 12
print(f"Dims:  {values.ndim}")  # 3
print(f"Type:  {values.dtype}") # float64
print(f"DataType Size:  {values.itemsize} Bytes") # 8 Bytes