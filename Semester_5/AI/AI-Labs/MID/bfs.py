graph = {
    'S': ['A', 'B'],
    'A': ['C'],
    'B': ['D'],
    'C': ['G'],
    'D': ['G'],
    'G': []
}

def bfs(start, goal):
    path = []
    visited = set()
    queue = [start]

    while queue:
        current = queue.pop(0)
        if current == goal:
            path.append(current)
            return path
        if current not in visited:
            path.append(current)
            visited.add(current)
            for neighbor in sorted(graph.get(current, [])):
                queue.append(neighbor)

    return None


print(bfs("S", "G"))