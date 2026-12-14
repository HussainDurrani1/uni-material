import numpy as np
import pandas as pd

print("Pandas version:", pd.__version__)

g = pd.Series(
    [15, 12, 18, 10],
    index=["Ali", "Sara", "Zain", "Hina"],
    name="G3",
)

a = pd.Series({"Ali": 2, "Sara": 5, "Zain": 0})

print("\n--- Series Parts ---")
print("g.values:", g.values)
print("g.index:", g.index)
print("g.dtype:", g.dtype)

print("\n--- Series Indexing ---")
print("By label g['Zain']:", g["Zain"])
print("By labels g[['Ali', 'Hina']]:\n", g[["Ali", "Hina"]])
print("By position g.iloc[2]:", g.iloc[2])
print("By slice g.iloc[0:2]:\n", g.iloc[0:2])
print("Last element g.iloc[-1]:", g.iloc[-1])

curved = g + 2
pct = g / 20 * 100
mask = g > 12
top = g[mask]

print("\n--- Series Vectorization & Stats ---")
print("Curved (+2):\n", curved)
print("Top (> 12):\n", top)
print("Mean:", g.mean(), "| idxmax():", g.idxmax())

# Index alignment & missing values (NaN)
quiz = pd.Series({"Ali": 15, "Sara": 12, "Zain": 18})
bonus = pd.Series({"Sara": 3, "Zain": 2, "Hina": 4})

print("\n--- Index Alignment ---")
print("quiz + bonus (NaN where unmatched):\n", quiz + bonus)
print("quiz.add(bonus, fill_value=0):\n", quiz.add(bonus, fill_value=0))

data = {
    "Name": ["Ali", "Sara", "Zain", "Hina"],
    "G3": [15, 12, 18, 10],
    "Absences": [2, 5, 0, 8],
}
df_small = pd.DataFrame(data)

print("\n--- Small DataFrame ---")
print(df_small)
print("Shape:", df_small.shape)
print("Columns:", df_small.columns)
print("Index:", df_small.index)
print("Dtypes:\n", df_small.dtypes)

df_indexed = df_small.set_index("Name")
print("df_indexed.loc['Zain', 'G3']:", df_indexed.loc["Zain", "G3"])

CSV_PATH = "student-mat.csv"

try:
    df = pd.read_csv(CSV_PATH, sep=";")

    print("\n--- Dataset Overview ---")
    print("Shape:", df.shape)
    print("\nFirst 5 rows:\n", df.head())
    print("\nLast 3 rows:\n", df.tail(3))
    print("\nInfo:")
    df.info()
    print("\nDescribe numeric columns:\n", df[["age", "absences", "G3"]].describe())

    print("\nCategorical counts & unique values:")
    print(df["school"].value_counts())
    print(df["address"].value_counts())
    print("Unique addresses:", df["address"].unique())

    absences = df["absences"]          # Series
    grades = df[["G1", "G2", "G3"]]    # DataFrame
    g3_df = df[["G3"]]                 # DataFrame with single column

    print("\n--- Selection Examples ---")
    print("grades shape:", grades.shape, "| g3_df shape:", g3_df.shape)
    print("iloc[0:5, 0:3]:\n", df.iloc[0:5, 0:3])
    print("iloc[0, -1] (last col of row 0):", df.iloc[0, -1])
    print("loc[0:4, ['school', 'G3']]:\n", df.loc[0:4, ["school", "G3"]])

    high = df.loc[df["G3"] > 15, ["school", "G3"]]
    print("Students with G3 > 15 count:", len(high))

    failed = df[df["G3"] < 10]
    urban_high = df[(df["address"] == "U") & (df["absences"] > 10)]
    not_gp = df[~(df["school"] == "GP")]
    mjob_filter = df[df["Mjob"].isin(["teacher", "health"])]
    mid_g3 = df[df["G3"].between(10, 14)]
    zero_g3_count = (df["G3"] == 0).sum()

    print("\n--- Filtering Results ---")
    print("Failing (G3 < 10):", len(failed))
    print("Urban & absences > 10:", len(urban_high))
    print("Not GP school:", len(not_gp))
    print("Mjob in [teacher, health]:", len(mjob_filter))
    print("G3 between 10 and 14 (inclusive):", len(mid_g3))
    print("Count of G3 == 0:", zero_g3_count)

    df_mod = df.copy()
    df_mod["total_grade"] = df_mod["G1"] + df_mod["G2"] + df_mod["G3"]
    df_mod["G3_pct"] = df_mod["G3"] / 20 * 100
    df_mod["result"] = np.where(df_mod["G3"] >= 10, "Pass", "Fail")
    print("\nPass/Fail counts:\n", df_mod["result"].value_counts())

    # Dropping columns and rows (returns a new DataFrame unless reassigned)
    df_dropped_cols = df_mod.drop(columns=["total_grade", "G3_pct", "result"])
    df_dropped_rows = df_mod.drop(index=[0, 1, 2])
    print("After dropping 3 cols shape:", df_dropped_cols.shape)
    print("After dropping 3 rows shape:", df_dropped_rows.shape)

    # Safe modification using .loc (avoid chained assignment df[cond][col] = val)
    df_safe = df.copy()
    df_safe.loc[df_safe["G3"] > 15, "G3"] = 20

    print("\n--- In-Class Activity ---")
    # 1. Load data, print shape and dtypes of G1, G2, G3
    print("1. Shape:", df.shape)
    print(df[["G1", "G2", "G3"]].dtypes)

    # 2. How many students are from school 'MS'? Use value_counts()
    print("2. 'MS' count:", df["school"].value_counts()["MS"])

    # 3. Rows 10 to 14 and columns 'school' to 'address' using iloc and loc
    school_col = df.columns.get_loc("school")
    address_col = df.columns.get_loc("address")
    print("3a. iloc:\n", df.iloc[10:15, school_col : address_col + 1])
    print("3b. loc:\n", df.loc[10:14, "school":"address"])

    # 4. How many students have studytime >= 3 AND G3 < 10?
    q4 = df[(df["studytime"] >= 3) & (df["G3"] < 10)]
    print("4. studytime >= 3 and G3 < 10 count:", len(q4))

    # 5. Students whose mother OR father works as a 'teacher'
    q5 = df[(df["Mjob"] == "teacher") | (df["Fjob"] == "teacher")]
    print("5. Mother or father teacher count:", len(q5))

    # 6. Create avg_grade (mean of G1, G2, G3) and show top 5 highest
    df_act = df.copy()
    df_act["avg_grade"] = df_act[["G1", "G2", "G3"]].mean(axis=1)
    print("6. Top 5 avg_grade:\n", df_act.sort_values("avg_grade", ascending=False).head(5)[["G1", "G2", "G3", "avg_grade"]])

    # 7. Drop 'romantic' and check shape is (395, 33) after adding avg_grade
    # Note: original has 33 cols -> +1 avg_grade (34) -> -1 romantic (33)
    df_q7 = df.copy()
    df_q7["avg_grade"] = df_q7[["G1", "G2", "G3"]].mean(axis=1)
    df_q7 = df_q7.drop(columns=["romantic"])
    print("7. Shape after adding avg_grade and dropping romantic:", df_q7.shape)

except FileNotFoundError:
    print(f"\n[Notice] '{CSV_PATH}' not found in current directory. "
          "Place student-mat.csv alongside this script to run the dataset sections.")
