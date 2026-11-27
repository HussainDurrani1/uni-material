
import heapq

graph = {
    'S': {'A': 2, 'B': 3},
    'A': {'D': 4},
    'B': {'C': 1, 'D': 2},
    'C': {'E': 5},
    'D': {'E': 2, 'G': 6},
    'E': {'G': 1},
    'G': {}
}

def ucs(start, goal):
    pq = [(0, start, [start])]
    best = {start: 0}
    visited = set()
    order = []

    while pq:
        cost, current, path = heapq.heappop(pq)

        if current in visited:
            continue

        if current == goal:
            print("Explored:", order)
            return cost, path

        visited.add(current)
        order.append(current)

        for n, c in graph.get(current, {}).items():
            new_cost = cost + c

            if new_cost < best.get(n, float('inf')):
                best[n] = new_cost
                heapq.heappush(
                    pq, (new_cost, n, path + [n])
                )

    print("Explored:", order)
    return float('inf'), None

print(ucs('S', 'G'))