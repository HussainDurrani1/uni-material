
graph = {
    'S': {'A': 2, 'B': 3},
    'A': {'G': 6},
    'B': {'G': 2},
    'G': {}
}

heuristic = {
    'S': 4, 'A': 4, 'B': 2, 'G': 0
}

def ida_star(start, goal):
    threshold = heuristic[start]

    def search(node, cost, path, threshold):
        f = cost + heuristic[node]

        if f > threshold:
            return f, None

        if node == goal:
            return cost, path

        minimum = float('inf')

        for n, c in graph.get(node, {}).items():
            if n not in path:
                result, found = search(
                    n, cost + c,
                    path + [n], threshold
                )

                if found is not None:
                    return result, found

                minimum = min(minimum, result)

        return minimum, None

    while True:
        result, path = search(
            start, 0, [start], threshold
        )

        if path is not None:
            return path, result

        if result == float('inf'):
            return None

        threshold = result

print(ida_star('S', 'G'))