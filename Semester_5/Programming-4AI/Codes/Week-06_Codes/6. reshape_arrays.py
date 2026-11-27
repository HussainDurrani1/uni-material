
import numpy as np

# Create a 1D array of 12 elements
raw_data = np.arange(12) # [0, 1, 2... 11]
print(raw_data)
print(raw_data.shape)

# Reshape to 3 rows, 4 columns
grid = raw_data.reshape(3, 4)
print(grid)

# Reshape to 3D (2 layers, 3 rows, 2 columns)
cube = raw_data.reshape(2, 3, 2)
print(cube)

# The "-1" Trick: "Hey NumPy, you figure out this dimension for me"
# If I want 2 rows, NumPy calculates 6 columns automatically
auto_grid1 = raw_data.reshape(-1, 2) 
auto_grid2 = raw_data.reshape(2, -1) 
print(auto_grid1)
print(auto_grid2)

# Flatten: Back to 1D
flat = grid.ravel()
print(flat)