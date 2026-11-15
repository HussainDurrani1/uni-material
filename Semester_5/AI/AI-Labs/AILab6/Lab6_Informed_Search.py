import heapq


def greedy(start, goal, skip_expanded=True, max_expansions=20):
    frontier = [(heuristic[start], start, 0, [start])]
    expanded = set()
    order = []

    while frontier:
        h, node, cost, path = heapq.heappop(frontier)
        if skip_expanded and node in expanded:
            continue

        order.append(node)
        if node == goal:
            print('Expansion order:', ' -> '.join(order))
            return path, cost

        if len(order) >= max_expansions and not skip_expanded:
            print('Expansion order (first 20):', ' -> '.join(order))
            print('Stopped after 20 expansions to avoid an infinite loop.')
            return None

        expanded.add(node)
        for neighbor, edge_cost in graph[node].items():
            if not skip_expanded or neighbor not in expanded:
                heapq.heappush(frontier, (heuristic[neighbor], neighbor,
                                           cost + edge_cost, path + [neighbor]))

    print('Expansion order:', ' -> '.join(order))
    return None


def astar(start, goal):
    frontier = [(heuristic[start], start, 0, [start])]
    best_cost = {start: 0}
    expanded = set()
    order = []

    while frontier:
        f, node, cost, path = heapq.heappop(frontier)
        if node in expanded or cost != best_cost[node]:
            continue

        order.append(node)
        if node == goal:
            print('Expansion order:', ' -> '.join(order))
            return path, cost

        expanded.add(node)
        for neighbor, edge_cost in graph[node].items():
            new_cost = cost + edge_cost
            if neighbor not in expanded and new_cost < best_cost.get(neighbor, float('inf')):
                best_cost[neighbor] = new_cost
                heapq.heappush(frontier, (new_cost + heuristic[neighbor], neighbor,
                                           new_cost, path + [neighbor]))

    print('Expansion order:', ' -> '.join(order))
    return None


def show_result(name, result):
    if result is None:
        print(name + ': No path found')
    else:
        path, cost = result
        print(name + ' path:', ' -> '.join(path))
        print(name + ' cost:', cost)


graph1 = {'S': {'A': 2, 'B': 3}, 'A': {'C': 5, 'D': 6},
          'B': {'D': 2}, 'C': {'G': 5}, 'D': {'G': 2}, 'G': {}}
heur1 = {'S': 5, 'A': 3, 'B': 4, 'C': 1, 'D': 2, 'G': 0}

graph2 = {'S': {'A': 2, 'B': 3}, 'A': {'C': 5, 'D': 4},
          'B': {'E': 2}, 'C': {'G': 3}, 'D': {'G': 6},
          'E': {'G': 3}, 'G': {}}
heur2 = {'S': 4, 'A': 2, 'B': 4, 'C': 2, 'D': 4, 'E': 2, 'G': 0}

graph3 = {'S': {'A': 1}, 'A': {'B': 1}, 'B': {'C': 1, 'D': 2},
          'C': {'A': 1}, 'D': {'G': 2}, 'G': {}}
heur3 = {'S': 2, 'A': 1, 'B': 1, 'C': 1, 'D': 2, 'G': 0}


print('\nEXERCISE 6.1: GREEDY ON GRAPH 1')
graph, heuristic = graph1, heur1
greedy1 = greedy('S', 'G')
show_result('Greedy', greedy1)

print('\nEXERCISE 6.2: A* ON GRAPH 1')
astar1 = astar('S', 'G')
show_result('A*', astar1)
print('Graph 1 comparison: Greedy cost =', greedy1[1], ', A* cost =', astar1[1])
print('Cheaper path: A*')

print('\nEXERCISE 6.3: BOTH ALGORITHMS ON GRAPH 2')
graph, heuristic = graph2, heur2
greedy2 = greedy('S', 'G')
show_result('Greedy', greedy2)
astar2 = astar('S', 'G')
show_result('A*', astar2)
print('Cheaper path: A*')
print('Fewer expansions: Greedy')

print('\nEXERCISE 6.4(a): GREEDY ON GRAPH 3 WITHOUT SKIPPING')
graph, heuristic = graph3, heur3
greedy('S', 'G', skip_expanded=False, max_expansions=20)
print('The A -> B -> C -> A cycle repeats because expanded nodes are revisited.')

print('\nEXERCISE 6.4(b): BOTH ALGORITHMS ON GRAPH 3 WITH SKIPPING')
greedy3 = greedy('S', 'G', skip_expanded=True)
show_result('Greedy', greedy3)
astar3 = astar('S', 'G')
show_result('A*', astar3)
