graph = {
    'S': ['A', 'B'],
    'A': ['C', 'D'],
    'B': ['E'],
    'C': [],
    'D': ['G'],
    'E': ['G'],
    'G': []
}

def dfs(start, goal):
    path = []
    visited = set()
    stack = [start]

    while stack:
        current = stack.pop()
        if current == goal:
            path.append(current)
            return path
        if current not in visited:
            path.append(current)
            visited.add(current)
            for neighbor in reversed(sorted(graph.get(current, []))):
                stack.append(neighbor)

    return None


print(dfs("S", "G"))