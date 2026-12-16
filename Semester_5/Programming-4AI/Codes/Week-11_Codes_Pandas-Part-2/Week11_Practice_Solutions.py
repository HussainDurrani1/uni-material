# AI303 Programming for AI - Week 11: Pandas (Part 2)
# Solutions to the three in-class practice tasks.
# Keep student-mat.csv and student-por.csv in the same folder as this file.
import pandas as pd
import numpy as np

df = pd.read_csv('student-mat.csv', sep=';')

# Practice copy with gaps (same as slide 4)
messy = df.copy()
messy['G3'] = messy['G3'].replace(0, np.nan)
rows = messy.sample(frac=0.1, random_state=42).index
messy.loc[rows, 'absences'] = np.nan
rows = messy.sample(frac=0.05, random_state=1).index
messy.loc[rows, 'Mjob'] = np.nan

# ---------------- Task 1: Clean the messy data ----------------
# 1. Missing values per column, only columns with at least one
counts = messy.isna().sum()
print(counts[counts > 0])                 # Mjob 20, absences 40, G3 38

# 2. Fill Mjob with 'unknown' and absences with the median
messy['Mjob'] = messy['Mjob'].fillna('unknown')
med = messy['absences'].median()          # 4.0
messy['absences'] = messy['absences'].fillna(med)

# 3. Drop rows where G3 is missing
clean = messy.dropna(subset=['G3'])
print(clean.shape)                        # (357, 33)
print(clean.isna().sum().sum())           # 0

# ---------------- Task 2: Compare groups ----------------
# 1. Average G3 with / without internet
print(df.groupby('internet')['G3'].mean().round(2))      # no 9.41, yes 10.62

# 2. School as rows, sex as columns
print(df.groupby(['school', 'sex'])['G3'].mean().unstack().round(2))
#            F      M
# GP      9.97  11.06
# MS      9.92   9.76

# 3. Mean G3 and number of students per Mjob, highest mean first
print(df.groupby('Mjob')['G3'].agg(['mean', 'size'])
        .sort_values('mean', ascending=False).round(2))
# health 12.15 (34), teacher 11.05 (58), services 11.02 (103), other 9.82 (141), at_home 9.15 (59)

# ---------------- Task 3: Pivot and merge ----------------
# 1. Pivot table: studytime x sex, with All row/column
print(df.pivot_table(values='G3', index='studytime', columns='sex',
                     aggfunc='mean', margins=True).round(2))
# highest cell: studytime 3, M = 13.86; overall 10.42

# 2. Merge maths and Portuguese students
mat = pd.read_csv('student-mat.csv', sep=';')
por = pd.read_csv('student-por.csv', sep=';')
common = ['school', 'sex', 'age', 'address', 'famsize', 'Pstatus', 'Medu',
          'Fedu', 'Mjob', 'Fjob', 'reason', 'nursery', 'internet']
both = pd.merge(mat, por, on=common, suffixes=('_mat', '_por'))
print(len(both))                                   # 382

# 3. Higher G3 in Portuguese than in maths
print((both['G3_por'] > both['G3_mat']).sum())     # 249
