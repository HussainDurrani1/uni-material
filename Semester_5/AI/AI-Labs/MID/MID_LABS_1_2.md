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

## 14. Lab 3: Python Applications and File Handling

Lab 3 applies the foundations to common AI-programming tasks.

### Strings and validation

- `lower()` and `upper()` change letter case.
- `split()` converts a string into a list of words.
- Slices use an exclusive stop index: `text[start:stop]`.
- A palindrome equals its reverse after applying the chosen normalization.
- Be explicit about normalization. The lab's palindrome logic lowercases text but does not remove spaces or punctuation.

For vowel counting, loop through the characters and test membership:

```python
vowels = "aeiou"
count = sum(1 for character in text.lower() if character in vowels)
```

### Files

The main modes are:

| Mode | Effect |
|---|---|
| `r` | read; file must exist |
| `w` | write; creates or overwrites |
| `a` | append; creates or adds to the end |
| `r+` | read and write; does not automatically erase existing content |

Use a context manager so the file is closed automatically:

```python
with open("names.txt", "w") as file:
    file.write("Ali\n")
```

Important exam traps: `w` overwrites the file, `a` preserves old content, and relative paths depend on the current working directory. Re-running a notebook cell that opens `names.txt` in write mode can erase earlier data.

### Dictionaries and contact data

Use a dictionary when a key maps to a value:

```python
contacts[name] = phone_number
```

Adding the same name again replaces its old phone number. A dictionary cannot preserve two different values for one key unless the value itself is a list.

### Core formulas and loops

Temperature conversion:

$$F = \frac{9}{5}C + 32, \qquad C = \frac{5}{9}(F - 32)$$

Factorial:

$$n! = \prod_{k=1}^{n} k, \qquad 0! = 1$$

For primality, reject values below 2. A positive integer `n` is prime if no integer from 2 through $\lfloor\sqrt{n}\rfloor$ divides it. Checking beyond the square root is unnecessary because factors come in pairs.

### Password checks and guessing games

When validating a password, track each requirement separately: length, uppercase, lowercase, digit, and special character. For a guessing game, identify the loop's initialization, condition, update, and termination condition; then count attempts including or excluding the successful guess according to the code.

## 15. Lab 4: Uninformed Search

Search problems use a graph, a start node, a goal node, and a frontier of discovered but unexpanded nodes.

### Breadth-First Search (BFS)

BFS uses a FIFO queue. The earliest discovered node is expanded first.

```python
queue = [start]
visited = {start}
while queue:
    node = queue.pop(0)
    for neighbor in graph[node]:
        if neighbor not in visited:
            visited.add(neighbor)
            queue.append(neighbor)
```

With equal edge costs, BFS finds a path with the fewest edges. Its usual complexity is $O(V + E)$ with an efficient queue; using `pop(0)` on a Python list adds shifting overhead.

### Depth-First Search (DFS)

DFS uses a LIFO stack. The most recently pushed node is expanded first.

```python
stack = [start]
visited = {start}
while stack:
    node = stack.pop()
    for neighbor in graph[node]:
        if neighbor not in visited:
            visited.add(neighbor)
            stack.append(neighbor)
```

DFS can reach a deep path before a shorter path. It does not guarantee a shortest path in an unweighted graph. Its usual graph complexity is $O(V + E)$.

### Neighbor order matters

If neighbors are sorted before insertion, the exact visitation order becomes predictable. For a stack, pushing neighbors in reverse sorted order makes the smallest neighbor pop first. Always trace the frontier after each expansion rather than guessing from the graph drawing.

### Visitation order is not automatically a path

The list of expanded nodes may contain branches and is not necessarily a connected route from start to goal. To reconstruct a real path, store a parent when discovering a node:

```python
parent = {start: None}
parent[child] = current
```

Starting at the goal, follow parents back to `None`, then reverse the collected list.

### Cycles

Without a visited set, a cycle such as `A -> B -> C -> A` can cause repeated expansion or nontermination. Mark a node when it is discovered, not only when it is removed from the frontier, to prevent duplicate frontier entries in the standard implementation.

## 16. Lab 5: Uniform-Cost Search (UCS)

UCS is the weighted-search extension of BFS. It always expands the frontier entry with the smallest accumulated cost $g(n)$.

$$g(n) = \sum \text{edge costs from start to } n$$

Typical implementation:

```python
heap = [(0, start, [start])]
visited = set()
while heap:
    cost, node, path = heapq.heappop(heap)
    if node in visited:
        continue
    visited.add(node)
    if node == goal:
        return path, cost
    for neighbor, edge_cost in graph[node]:
        heapq.heappush(heap, (cost + edge_cost,
                               neighbor,
                               path + [neighbor]))
```

### UCS trace method

For every frontier entry, write `(total cost, node)`. Pop the smallest total cost, expand it, and add each new cumulative cost. The first time a goal is popped, it is optimal when all edge costs are non-negative.

Do not confuse the cheapest path with the path containing the fewest edges. A three-edge route can be cheaper than a one-edge route if the edge weights differ.

### Conditions and complexity

- UCS requires non-negative edge costs for the usual optimality argument.
- A visited node is finalized when popped at its lowest cost.
- Unreachable nodes do not appear in an all-destinations result.
- With a binary heap, a common bound is $O((V + E)\log V)$, depending on the exact implementation.

## 17. Lab 6: Greedy Best-First Search and A*

An informed search uses a heuristic $h(n)$, an estimate of the remaining cost to the goal.

### Priority rules

| Algorithm | Priority | Uses cost already paid? | Guaranteed optimal? |
|---|---|---|---|
| BFS | depth | No edge weights | Only for equal edge costs |
| UCS | $g(n)$ | Yes | Yes, for non-negative costs |
| Greedy best-first | $h(n)$ | No | No |
| A* | $f(n)=g(n)+h(n)$ | Yes | Yes with suitable heuristic |

Greedy chooses the node that appears closest to the goal. It can be fast but may commit to an expensive route. A* balances the cost already traveled with the estimated remaining cost.

### A* trace method

For each candidate, calculate:

```text
g = cost from start to candidate
h = heuristic estimate from candidate to goal
f = g + h
```

Put candidates in the priority queue by `f`, then expand the smallest `f`. If two entries tie, the implementation's heap tuple ordering determines which is expanded first.

### Heuristic conditions

- Admissible: $h(n)$ never overestimates the true remaining cost.
- Consistent: $h(n) \leq cost(n, n') + h(n')$ for every edge.
- A consistent heuristic is admissible and supports the common closed-set implementation of graph-search A*.
- A heuristic of zero makes A* behave like UCS.

The example heuristic values in the lab are teaching values. Do not assume they are real distances or admissible unless the question states or demonstrates that property.

### Cycle and duplicate handling

Track expanded nodes so a cycle does not repeatedly generate the same state. A robust A* implementation also stores `best_cost[node]` and ignores a newly generated route when its `g` is not better than the recorded cost. If a heuristic is inconsistent, an implementation may need to reopen a node when a cheaper route is found.

## 18. Search Comparison Checklist

When given a graph question, answer in this order:

1. Is the graph weighted? If no, BFS/DFS may apply; if yes, consider UCS or informed search.
2. Is a heuristic provided? If yes, calculate $h$ and choose Greedy or A* according to the stated algorithm.
3. Write the frontier after each expansion.
4. Mark visited/expanded nodes exactly as the code does.
5. Stop at the algorithm's stopping rule, usually when the goal is popped.
6. Reconstruct the path from parents or the stored path list.
7. Add edge weights and report the total cost.
8. State whether optimality is guaranteed and why.

## 19. Cross-Lab Complexity Summary

| Task | Typical time | Extra space | Key condition |
|---|---:|---:|---|
| Linear search | $O(n)$ | $O(1)$ | Stops when found |
| Selection sort | $O(n^2)$ | $O(1)$ | In-place |
| Insertion sort | $O(n^2)$ | $O(1)$ | $O(n)$ best case |
| Bubble sort | $O(n^2)$ | $O(1)$ | Early exit can give $O(n)$ best case |
| Merge sort | $O(n\log n)$ | $O(n)$ | Divide, recurse, merge |
| BFS/DFS | $O(V+E)$ | $O(V)$ | Visited set prevents cycles |
| UCS | often $O((V+E)\log V)$ | $O(V)$ | Non-negative edge costs |
| A* | problem-dependent | problem-dependent | Depends on heuristic quality |

## 20. Practice: Labs 3-6

1. What is the difference between file modes `w` and `a`? Which one can erase an existing file?
2. Why is checking divisors only up to $\sqrt{n}$ enough for a primality test?
3. A graph has edges `S-A`, `S-B`, `A-G`, and `B-C-G`. Assuming neighbors are processed alphabetically, what goal path does BFS find? What might DFS find?
4. Why is a visitation list such as `[S, A, B, G]` not automatically a valid path?
5. A weighted frontier contains `(2, A)`, `(5, B)`, and `(3, C)`. Which node does UCS expand next?
6. UCS has two routes to `X`: `S-A-X` costs 9 and `S-B-C-X` costs 7. Which route is selected?
7. For a candidate with `g=6` and `h=4`, what is its A* priority? What priority would Greedy use?
8. If `h(n)=0` for every node, which uninformed algorithm does A* become equivalent to?
9. Give one reason Greedy best-first search can return a more expensive path than A*.
10. What failure can occur if BFS or DFS is run on a cyclic graph without a visited set?
11. State the condition on edge costs required by the standard UCS optimality argument.
12. State the difference between an admissible and a consistent heuristic.

### Answer key

1. `w` writes from the beginning and overwrites; `a` adds to the end. `w` can erase existing content.
2. If `n = a*b` has a factor larger than $\sqrt{n}$, the paired factor is smaller than $\sqrt{n}$, so a factor would already be found.
3. BFS finds `S-A-G` because it has two edges. DFS depends on the exact stack insertion order and may follow `S-B-C-G` first.
4. Expanded nodes can come from different branches; only parent links or consecutive graph edges prove a path.
5. `A`, because its cumulative cost 2 is smallest.
6. `S-B-C-X`, with cost 7.
7. A* uses `f=6+4=10`; Greedy uses `h=4`.
8. UCS.
9. Greedy uses only `h`, so it can prefer a seemingly close node whose remaining route has high edge costs.
10. Nodes can be revisited forever or the frontier can fill with repeated states.
11. Edge costs must be non-negative.
12. Admissible means never overestimating the true remaining cost. Consistent additionally satisfies the triangle inequality across every edge.

## 21. Final Midterm Strategy

For code questions, first identify the data structure: list, set, dictionary, queue, stack, or heap. For algorithm questions, write the invariant: sorted prefix, accumulated path cost, or frontier priority. Then trace a small example, handle the stopping condition and cycles, and state time/space complexity. This links the progression of the labs: Python mechanics in Labs 1-3, uninformed graph search in Lab 4, weighted search in Lab 5, and heuristic search in Lab 6.
