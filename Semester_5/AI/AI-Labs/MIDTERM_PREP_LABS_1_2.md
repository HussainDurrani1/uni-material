# AI Midterm Preparation: Labs 1 and 2

This guide covers the examinable ideas appearing in AILab1 and AILab2. Study it by tracing code on paper first, then running it to check your answer.

## 1. What You Must Know

### Lab 1: Python foundations

- Numeric types: `int`, `float`, scientific notation, `/`, `//`, `%`, and `**`
- Operator precedence and parentheses
- `for` and `while` loops, nested loops, `range`, `break`, and `continue`
- Functions, parameters, return values, default arguments, and validation
- Strings, `split`, `join`, `reversed`, `len`, and case-insensitive sorting
- Lists, tuples, slicing, `append`, `extend`, `sort`, `sorted`, and `reverse`
- Sets and dictionaries for membership, counting, and duplicate detection
- Two-dimensional lists and matrix addition/multiplication
- Classes, objects, instance methods, class methods, static methods, and properties
- Exceptions: `TypeError`, `ValueError`, and `ZeroDivisionError`

### Lab 2: Algorithms and data processing

- Selection sort
- Merge sort and recursion
- Bubble sort, insertion sort, and tracing passes
- Mean, median, and mode
- Duplicate detection with a set
- Nested indexing and slicing
- Nested list/dictionary construction
- Linear search and best, average, and worst-case behavior
- Basic time-complexity reasoning

## 2. Python Essentials

### Operator precedence

Evaluate multiplication-like operators before addition/subtraction. Parentheses always win. Operators at the same level generally evaluate left to right.

```python
20 + 35 * 2       # 90
(20 + 35) * 2     # 110
2 / 3 * 3         # 2.0
2 // 3 * 3        # 0
25 - 5 * 2 - 9    # 6
```

Important operators:

| Operator | Meaning | Example |
|---|---|---|
| `/` | true division | `5 / 2 == 2.5` |
| `//` | floor division | `5 // 2 == 2` |
| `%` | remainder | `5 % 2 == 1` |
| `**` | exponent | `2 ** 3 == 8` |

`//` floors, so negative values need care: `-5 // 2 == -3`.

### `range`

`range(start, stop, step)` includes `start` but excludes `stop`.

```python
list(range(1, 5))       # [1, 2, 3, 4]
list(range(5))          # [0, 1, 2, 3, 4]
list(range(5, 0, -2))   # [5, 3, 1]
```

### Functions

A function returns a value only when `return` is executed. `print` displays a value but does not return it.

```python
def cube(number):
    return number ** 3

answer = cube(3)  # 27
```

A useful validation pattern:

```python
def calculator(a, b, operation="addition"):
    if operation == "addition":
        return a + b
    if operation == "division":
        if b == 0:
            raise ZeroDivisionError("division by zero")
        return a / b
    raise ValueError("unsupported operation")
```

Remember: `round(2.6)` is `3`, while `int(2.6)` is `2` because `int` truncates toward zero.

## 3. Loops and Tracing

A nested loop runs once for every combination of outer and inner values.

```python
for flavor in flavors:
    for sauce in sauces:
        print(flavor, sauce)
```

With 4 flavors and 3 sauces, this prints $4 \times 3 = 12$ combinations.

The triangle program prints these values for `rows = 3`:

```text
1
2 3
4 5 6
```

For a `while` loop, trace all three parts: initial value, condition, and update. Missing the update can create an infinite loop.

## 4. Strings, Lists, Tuples, Sets, and Dictionaries

### Strings and lists

```python
text = "hello world"
words = text.split()              # ["hello", "world"]
result = " ".join(reversed(words)) # "world hello"
```

`sort()` changes a list and returns `None`; `sorted()` returns a new sorted list.

```python
values = [3, 1, 2]
copy = sorted(values)  # values unchanged
values.sort()          # values changed
```

`append(x)` adds one item. `extend(items)` adds each item from an iterable.

```python
items = [1, 2]
items.append([3, 4])   # [1, 2, [3, 4]]
items = [1, 2]
items.extend([3, 4])   # [1, 2, 3, 4]
```

Slicing uses `[start:stop:step]`, with an exclusive stop:

```python
b[0][-2:]  # last two items of the first row
```

### Counting and duplicates

A dictionary is suitable for frequencies:

```python
counts = {}
for item in items:
    counts[item] = counts.get(item, 0) + 1
```

A set is suitable for membership and duplicates:

```python
seen = set()
duplicates = set()
for item in items:
    if item in seen:
        duplicates.add(item)
    else:
        seen.add(item)
```

Sets do not preserve a reliable display order. Do not assume the printed order of `duplicates`.

### Nested indexing

For `a = [(10,), (20, 30), (40, 50, 60)]`, `a[1][1]` is `30`.

For a matrix, `matrix[row][column]` accesses one element. Indexing starts at zero.

## 5. Matrix Algorithms

### Matrix addition

Matrices must have the same dimensions. Add corresponding entries:

```python
result[i][j] = first[i][j] + second[i][j]
```

### Matrix multiplication

If `A` has dimensions $r_1 \times c_1$ and `B` has dimensions $r_2 \times c_2$, multiplication is possible only when $c_1 = r_2$. The result has dimensions $r_1 \times c_2$.

```python
for i in range(r1):
    for j in range(c2):
        for k in range(c1):
            result[i][j] += A[i][k] * B[k][j]
```

The formula is:

$$C_{ij} = \sum_{k=0}^{c_1-1} A_{ik}B_{kj}$$

For a $2 \times 2$ example:

```text
A = [1 2]    B = [5 6]
    [3 4]        [7 8]

C[0][0] = 1*5 + 2*7 = 19
C[0][1] = 1*6 + 2*8 = 22
C[1][0] = 3*5 + 4*7 = 43
C[1][1] = 3*6 + 4*8 = 50
```

## 6. Classes and Methods

```python
class Numbers:
    MULTIPLIER = 5

    def __init__(self, x, y):
        self._x = x
        self._y = y

    def add(self):
        return self._x + self._y

    @classmethod
    def multiply(cls, value):
        return value * cls.MULTIPLIER

    @staticmethod
    def subtract(left, right):
        return left - right
```

- An instance method receives `self` and can use object state.
- A class method receives `cls` and is called on the class or an object.
- A static method receives no automatic `self` or `cls`.
- A property lets attribute-style syntax call getter/setter/deleter methods.
- `_x` is a convention meaning internal-use attribute; it is not truly private.

## 7. Lab 1 Algorithm Patterns

### `count_pattern`

To count overlapping occurrences, examine every possible starting index. For a list of length $n$ and pattern length $m$, valid starts are `0` through `n - m`.

Example: pattern `("a", "b", "a")` in `("a", "b", "a", "b", "a")` occurs at starts 0 and 2, so the count is 2. Overlaps must not be skipped.

### Two sum

The dictionary solution stores values already seen:

```python
for index, value in enumerate(numbers):
    needed = target - value
    if needed in lookup:
        return lookup[needed], index
    lookup[value] = index
```

Expected complexity is $O(n)$ average time and $O(n)$ extra space.

### Three sum

Sort first, fix one value, then use two pointers:

- If the sum is too small, move the left pointer right.
- If the sum is too large, move the right pointer left.
- If equal to zero, record the triplet and move both pointers.
- Skip equal values to avoid duplicate triplets.

Typical complexity is $O(n^2)$ after sorting.

## 8. Sorting Algorithms

### Selection sort

For each position, find the smallest remaining element and swap it into that position.

```text
[64, 25, 12, 22]
pass 1: [12, 25, 64, 22]
pass 2: [12, 22, 64, 25]
pass 3: [12, 22, 25, 64]
```

Complexity: $O(n^2)$ time, $O(1)$ extra space. It is usually in-place and not stable.

### Bubble sort

Repeatedly compare adjacent values and swap them when out of order. After pass $i$, the largest remaining value is at the end. The Lab 2 version uses `swapped` for early exit.

Complexity: $O(n^2)$ worst case; with early exit, $O(n)$ best case on an already sorted list.

### Insertion sort

Maintain a sorted left portion. Remove the next key and shift larger values right until the key fits.

Complexity: $O(n^2)$ worst case, $O(n)$ best case when nearly/already sorted, and $O(1)$ extra space. It is stable.

### Merge sort

1. Split the list until sublists have length 0 or 1.
2. Recursively sort each half.
3. Merge two sorted halves.

Complexity: $O(n \log n)$ time and $O(n)$ extra space for the usual list implementation. The base case is essential:

```python
if len(arr) <= 1:
    return arr
```

When merging, compare the current item from each half, append the smaller one, then append leftovers.

## 9. Statistics

For values $x_1, x_2, \ldots, x_n$:

$$mean = \frac{\sum x_i}{n}$$

- Median: sort first; take the middle item for odd $n$.
- For even $n$, average the two middle items.
- Mode: value(s) with the greatest frequency.
- If every value occurs once, many course conventions report no repeating mode.
- The Lab 2 implementation can return multiple modes when tied.

## 10. Linear Search and Complexity

The Lab 2 search checks from the front until it finds the key.

- Best case: key is first, $O(1)$.
- Average case: key is around the middle, $O(n)$.
- Worst case: key is last or absent, $O(n)$.
- Extra space: $O(1)$.

The timing of one run is noisy. The algorithmic conclusion comes from the number of items inspected, not a single exact time measurement.

## 11. Common Traps in These Labs

1. `sort()` returns `None`; use it as a statement, not as `sorted_list = values.sort()`.
2. `append([a, b])` creates one nested item; `extend([a, b])` adds two items.
3. Matrix multiplication is not element-by-element multiplication.
4. A range stop value is excluded.
5. A function with `print` but no `return` produces `None` when assigned.
6. `string` is not a built-in type name. In Lab 1, `def count_characters(user_str: string)` should be `def count_characters(user_str: str)` or have no annotation.
7. `nums.sort()` in three-sum changes the caller's list because sorting is in-place.
8. The two-pointer three-sum method depends on the list being sorted.
9. Recursive merge sort needs a base case or it recurses forever.
10. A set's printed order is not a reliable order for exam answers.
11. Division by zero should be handled explicitly.
12. For a property deleter, later access fails after the underlying attributes have been deleted.

## 12. Exam Practice

Try these without running Python.

### Questions

1. What are the values and types of `2 / 3 * 3` and `2 // 3 * 3`?
2. What does `list(range(2, 10, 3))` produce?
3. What is printed?

   ```python
   values = [1, 2]
   values.append([3, 4])
   values.extend([5, 6])
   print(values)
   ```

4. What is the output of `" ".join(reversed("AI lab".split()))`?
5. Trace selection sort on `[3, 1, 2]` after each pass.
6. What is the median of `[7, 2, 9, 4]`?
7. What dimensions result from multiplying a $2 \times 3$ matrix by a $3 \times 4$ matrix? What if the second matrix is $2 \times 4$?
8. How many times does pattern `("a", "b", "a")` occur in `("a", "b", "a", "b", "a")` when overlaps count?
9. Give the best and worst-case time complexity of linear search.
10. Explain why this raises an error and correct it: `def f(x: string): return len(x)`.
11. For `Numbers(10, 20)`, what do `obj.add()`, `Numbers.multiply(4)`, and `Numbers.subtract(15, 5)` return when `MULTIPLIER = 5`?
12. What is the merge-sort base case, and why is it needed?

### Answer key

1. `2.0` (`float`) and `0` (`int`).
2. `[2, 5, 8]`.
3. `[1, 2, [3, 4], 5, 6]`.
4. `"lab AI"`.
5. `[1, 3, 2]`, then `[1, 2, 3]`, then unchanged `[1, 2, 3]` if all positions are processed.
6. Sorted list is `[2, 4, 7, 9]`; median is `5.5`.
7. The result is $2 \times 4$. The second case is invalid because the inner dimensions `3` and `2` do not match.
8. `2`.
9. Best case $O(1)$; worst case $O(n)$.
10. `string` is undefined at function definition time. Use `str`: `def f(x: str): return len(x)`.
11. `30`, `20`, and `10`.
12. `if len(arr) <= 1: return arr`; a list of length 0 or 1 is already sorted and stops recursive splitting.

## 13. A Focused Study Routine

1. Memorize the operator, indexing, slicing, and `range` rules.
2. Hand-trace one example each for nested loops, selection sort, bubble sort, insertion sort, and merge sort.
3. Write matrix multiplication from memory and check dimensions before coding.
4. Reimplement `count_pattern`, duplicate detection, two sum, and linear search without looking.
5. Explain the time and space complexity of every algorithm in Lab 2.
6. Complete the practice questions in under 20 minutes, then run code only to verify.
7. Revisit every mistake and write the rule that would have prevented it.

The strongest midterm answer is usually not just code: state the idea, show a small trace, handle edge cases, and give complexity when an algorithm is involved.
