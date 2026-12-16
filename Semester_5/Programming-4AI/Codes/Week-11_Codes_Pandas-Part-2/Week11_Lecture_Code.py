# AI303 Programming for AI - Week 11: Pandas (Part 2)
# All code shown on the lecture slides, in order. Run section by section.
# Keep student-mat.csv and student-por.csv in the same folder as this file.
import pandas as pd
import numpy as np

# ===================== Part 1: Missing data =====================
df = pd.read_csv('student-mat.csv', sep=';')
print(df.isna().sum().sum())                 # 0: no gaps

messy = df.copy()
messy['G3'] = messy['G3'].replace(0, np.nan)   # G3 = 0 -> missed final exam
rows = messy.sample(frac=0.1, random_state=42).index
messy.loc[rows, 'absences'] = np.nan
rows = messy.sample(frac=0.05, random_state=1).index
messy.loc[rows, 'Mjob'] = np.nan

# Detecting
print(messy.isna().sum())
print(messy.isna().sum().sum())              # 98 cells
print(messy.isna().any(axis=1).sum())        # 91 rows
print(messy[messy['G3'].isna()].head(3))

# Dropping
print(messy.dropna().shape)                  # (304, 33)
print(messy.dropna(subset=['G3']).shape)     # (357, 33)
print(messy.dropna(how='all').shape)         # (395, 33)
print(messy.dropna(axis=1).shape)            # (395, 30)

# Filling
print(messy['Mjob'].fillna('unknown').value_counts())
print(messy['absences'].mean(), messy['absences'].median())   # 5.84 4.0
print(messy.fillna({'Mjob': 'unknown', 'G3': 0}).isna().sum().sum())

# Ordered data
s = pd.Series([30, np.nan, np.nan, 28, np.nan], index=['Mon', 'Tue', 'Wed', 'Thu', 'Fri'])
print(s.ffill())
print(s.bfill())
print(s.interpolate())
print(s.ffill(limit=1))

# ===================== Part 2: GroupBy =====================
print(df.groupby('studytime')['G3'].mean())
print(df.groupby('school')['G3'].mean())
print(df.groupby('failures')['G3'].agg(['mean', 'size']))
print(df.groupby('school').agg(avg_G3=('G3', 'mean'), n_students=('G3', 'size')))

g = df.groupby(['school', 'sex'])['G3'].mean()
print(g)
print(g.unstack())
print(df.groupby(['school', 'sex']).size())

df['school_avg'] = df.groupby('school')['G3'].transform('mean')
print(df[['school', 'G3', 'school_avg']].head(3))
print((df['G3'] > df['school_avg']).sum())   # 219
df = df.drop(columns='school_avg')

# ===================== Part 3: Pivot tables =====================
print(df.pivot_table(values='absences', index='sex', columns='address',
                     aggfunc='mean', margins=True))
print(df.pivot_table(values='G3', index='Mjob', columns='school', aggfunc='count'))
print(pd.crosstab(df['school'], df['address']))
passed = df['G3'] >= 10
print(pd.crosstab(df['internet'], passed, normalize='index'))

# ===================== Part 4: Merging =====================
students = pd.DataFrame({'id': [1, 2, 3, 4], 'name': ['Ali', 'Sara', 'Zain', 'Hina']})
marks = pd.DataFrame({'id': [2, 3, 4, 5], 'G3': [12, 18, 10, 14]})
for how in ['inner', 'left', 'right', 'outer']:
    print(how)
    print(pd.merge(students, marks, on='id', how=how))

mat = pd.read_csv('student-mat.csv', sep=';')
por = pd.read_csv('student-por.csv', sep=';')
print(mat.shape, por.shape)
common = ['school', 'sex', 'age', 'address', 'famsize', 'Pstatus', 'Medu',
          'Fedu', 'Mjob', 'Fjob', 'reason', 'nursery', 'internet']
both = pd.merge(mat, por, on=common, suffixes=('_mat', '_por'))
print(both.shape)                            # (382, 53)
print(both[['G3_mat', 'G3_por']].mean())

mat['subject'] = 'math'
por['subject'] = 'por'
everyone = pd.concat([mat, por], ignore_index=True)
print(everyone.shape)                        # (1044, 34)
print(everyone.groupby('subject')['G3'].mean())
