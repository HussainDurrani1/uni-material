
import numpy as np

# Feature Centering (Broadcasting) ---
def center_features(X):
    # X is (Samples, Features). Subtract mean of each column.
    return X - X.mean(axis=0)   # Mean of same Features for all Samples

X_train = np.random.rand(5, 5) # 100 patients, 5 features
print(f"X_train: {X_train}")
# print(f"Mean of X_train (should be ~0): {X_train.mean(axis=0)}")

centered_X = center_features(X_train)
print(f"Centered data (should be ~0): {centered_X}")
# print(f"Mean of centered data (should be ~0): {centered_X.mean(axis=0)}")
