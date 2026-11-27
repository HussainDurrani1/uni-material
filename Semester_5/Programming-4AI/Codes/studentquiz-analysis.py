"""
Week 6 In-Class Demo: Student Exam Performance Analysis
Covers: Array creation, multi-axis statistics, broadcasting adjustments,
        horizontal stacking, and boolean filtering.
"""

import numpy as np

# ==============================================================================
# 1. Dataset Setup (2D Matrix)
# ==============================================================================
# Rows = 4 Students (Ali, Sara, Bilal, Zainab)
# Columns = 3 Quizzes (Quiz 1, Quiz 2, Quiz 3) out of 100 marks
grades = np.array([
    [75, 82, 90],   # Student 0
    [60, 58, 65],   # Student 1
    [92, 95, 88],   # Student 2
    [45, 50, 55]    # Student 3
], dtype=np.float64)

print("Grades Matrix Shape (Students, Quizzes):", grades.shape) # (4, 3)


# ==============================================================================
# 2. Multi-Axis Reductions: axis=0 vs axis=1
# ==============================================================================
# axis=0: Collapses rows (iterates vertically down) -> Quiz-wise averages
quiz_averages = np.mean(grades, axis=0)
print("\nAverage score per Quiz (Q1, Q2, Q3):", quiz_averages.round(2))

# axis=1: Collapses columns (iterates horizontally across) -> Student-wise total marks
student_totals = np.sum(grades, axis=1)
print("Total marks per student (out of 300):", student_totals)


# ==============================================================================
# 3. Broadcasting & Scalar Math (Grace Marks Adjustment)
# ==============================================================================
# Quiz 2 had an ambiguous question; grant 5 bonus marks across all scores
curved_grades = grades + 5

# np.clip (new gentle function): ensures no mark exceeds the maximum 100 limit
curved_grades = np.clip(curved_grades, a_min=0, a_max=100)

print("\nOriginal Student 0:", grades[0])
print("Curved Student 0:  ", curved_grades[0])


# ==============================================================================
# 4. Combining Data: Horizontal Stacking (np.concatenate / np.column_stack)
# ==============================================================================
# Calculate each student's final average percentage
student_percentages = np.mean(curved_grades, axis=1).reshape(4, 1) # Reshape to (4, 1)

# Attach the percentage column to the right of the quiz grades -> resulting shape (4, 4)
gradebook = np.concatenate((curved_grades, student_percentages), axis=1)

print("\nComplete Gradebook [Q1, Q2, Q3, Final %]:")
print(gradebook.round(1))


# ==============================================================================
# 5. Filtering & Decision Making (Boolean Masking)
# ==============================================================================
# Passing criteria: Overall percentage >= 60.0%
percentages_only = gradebook[:, 3] # Slicing: all rows, column index 3

# Comparison operator creates a boolean mask array: [True, True, True, False]
passed_mask = percentages_only >= 60.0

print("\nPassed Mask:", passed_mask)
print(f"Number of students passing: {np.sum(passed_mask)} / {len(grades)}")

# Use mask to extract only passing scores directly without writing a loop
passing_scores = percentages_only[passed_mask]
print("Passing averages:", passing_scores.round(1))