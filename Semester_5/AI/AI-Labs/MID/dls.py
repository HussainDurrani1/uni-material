
graph = {
    'S': ['A', 'B'],
    'A': ['C'],
    'B': ['D'],
    'C': ['G'],
    'D': [],
    'G': []
}

def dls(start, goal, limit):
    stack = [(start, 0, [start])]

    while stack:
        current, depth, path = stack.pop()

        if current == goal:
            return path

        if depth < limit:
            for n in reversed(graph.get(current, [])):
                if n not in path:
                    stack.append((n, depth + 1, path + [n]))

    return None

print(dls('S', 'G', 2))
print(dls('S', 'G', 3))