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

def astar(start, goal):
    pq = [(heuristic[start], start, 0, [start])]
    best = {start: 0}
    order = []

    while pq:
        f, current, cost, path = heapq.heappop(pq)

        if cost > best[current]:
            continue

        if current == goal:
            print("Expansion:", order)
            return path, cost

        order.append(current)

        for n, c in graph.get(current, {}).items():
            new_cost = cost + c

            if new_cost < best.get(n, float('inf')):
                best[n] = new_cost
                new_f = new_cost + heuristic[n]

                heapq.heappush(
                    pq, (new_f, n, new_cost, path + [n])
                )

    return None

print(astar('S', 'G'))