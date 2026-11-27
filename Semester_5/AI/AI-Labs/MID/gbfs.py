
import heapq

graph = {
    'S': {'A': 2, 'B': 3},
    'A': {'C': 5, 'D': 6},
    'B': {'D': 2},
    'C': {'G': 5},
    'D': {'G': 2},
    'G': {}
}

heuristic = {
    'S': 5, 'A': 3, 'B': 4,
    'C': 1, 'D': 2, 'G': 0
}


def greedy(start, goal):
    pq = [(heuristic[start], start, 0, [start])]
    visited = set()
    order = []

    while pq:
        h, current, cost, path = heapq.heappop(pq)

        if current == goal:
            print("Expansion:", order)
            return path, cost

        if current in visited:
            continue

        visited.add(current)
        order.append(current)

        for n, c in graph.get(current, {}).items():
            heapq.heappush(
                pq,
                (heuristic[n], n, cost + c, path + [n])
            )

    return None

print(greedy('S', 'G'))