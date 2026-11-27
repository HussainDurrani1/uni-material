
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

def ucs_all(start):
    pq = [(0, start)]
    best = {start: 0}

    while pq:
        cost, current = heapq.heappop(pq)

        if cost > best[current]:
            continue

        for n, c in graph.get(current, {}).items():
            new_cost = cost + c

            if new_cost < best.get(n, float('inf')):
                best[n] = new_cost
                heapq.heappush(pq, (new_cost, n))

    return best

print(ucs_all('S'))