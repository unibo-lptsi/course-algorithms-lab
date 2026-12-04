import matplotlib.pyplot as plt
import networkx as nx
from collections import deque

# Node attributes (annotations)
L_STATUS = 'status'     # BFV/DFV: status of the node during the visit (see the V_STATUS_* values)
L_VISITED = 'visited'   # Dijkstra: whether the node has been visited yet
L_PARENT = 'parent'     # parent in the visit tree (BFV/DFV); predecessor along the minimum-cost path (Dijkstra: prev in the slides)
L_DIST = 'distance'     # distance from the root (BFV); depth in the visit tree (DFV); cost of the minimum-cost path (Dijkstra: dist in the slides)
L_LABEL = 'label'       # text drawn next to the node by plot_basic_graph
L_COLOR = 'color'       # color of the node in plot_basic_graph

# Values of L_STATUS
V_STATUS_UNSEEN = 'unseen'
V_STATUS_DISCOVERED = 'discovered'
V_STATUS_VISITED = 'visited'    # BFV: all the neighbors of the node have been discovered
V_STATUS_FINISHED = 'finished'  # DFV: the visits from all the neighbors of the node have been completed

def char_range(start='a', end='z'):
    return map(chr,list(range(ord(start),ord(end)+1)))

def plot_basic_graph(G, pos = None, layout = nx.random_layout, seed = None):
    # Define positions for nodes
    if pos is None:
        pos = layout(G, seed = seed)
    # Create matplotlib figure
    fig, ax = plt.subplots(1, 1, figsize=(8,5))
    # Draw nodes and edges
    node_colors = [node[1][L_COLOR] for node in G.nodes(data=True)]
    nx.draw(G, pos, ax = ax, with_labels=True, node_color=node_colors, edgecolors='#000',
            linewidths=1, font_size=16, font_weight='bold', node_size=600)
    # Draw labels nearby nodes
    for n in G.nodes:
        x, y = pos[n]
        ax.text(x-0.2, y-0.1, f"{G.nodes[n][L_LABEL]}",ha='right', va='bottom', color='#00f', fontsize=14)
    # Draw edge labels
    edge_labels = nx.get_edge_attributes(G, 'weight')
    nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels)
    # Show figure
    fig.set_facecolor("#ededed")
    plt.show()

def initialize_visit(g):
    '''
    Initialization for the visits (BFV and DFV): no node has been reached yet.
    '''
    for n in g.nodes:
        g.nodes[n][L_STATUS] = V_STATUS_UNSEEN  # status of n during the visit
        g.nodes[n][L_PARENT] = None             # parent of n in the visit tree
        g.nodes[n][L_DIST] = float("inf")       # distance from the root (BFV); depth in the visit tree (DFV)

def bfv(g, root, onDiscovery = lambda n: None, onVisit = lambda n: None):
    '''
    Breadth-First Visit (BFV) of graph g from node root.

    onDiscovery: function called on each node when it is discovered (i.e., first seen, before being enqueued);
                 if it returns a true value, the visit stops and that node is returned (Breadth-First Search, BFS)
    onVisit: function called on each node when it is visited (after discovering its neighbors)

    Returns the node for which onDiscovery returned a true value, or None if there is no such node.

    Annotations. Each node n in g should be annotated with:
    - g.nodes[n][L_STATUS]: status of n (V_STATUS_UNSEEN, V_STATUS_DISCOVERED, V_STATUS_VISITED)
    - g.nodes[n][L_PARENT]: parent of n in the BFV tree (None for root and for the nodes not reached)
    - g.nodes[n][L_DIST]: distance (number of edges) from root to n (inf for the nodes not reached)
    '''
    initialize_visit(g)
    queue = deque()
    g.nodes[root][L_STATUS] = V_STATUS_DISCOVERED
    g.nodes[root][L_DIST] = 0
    if onDiscovery(root):
        return root
    queue.append(root)
    # Main loop: dequeue the node at the head of the queue, discover and enqueue its unseen neighbors, then visit it
    while len(queue) > 0:
        current = queue.popleft()
        for neighbor in g.neighbors(current):
            if g.nodes[neighbor][L_STATUS] == V_STATUS_UNSEEN:
                g.nodes[neighbor][L_STATUS] = V_STATUS_DISCOVERED
                g.nodes[neighbor][L_PARENT] = current
                g.nodes[neighbor][L_DIST] = g.nodes[current][L_DIST] + 1
                if onDiscovery(neighbor):
                    return neighbor
                queue.append(neighbor)
        g.nodes[current][L_STATUS] = V_STATUS_VISITED
        onVisit(current)
    return None

def dfv(g, root, onDiscovery = lambda n: None, onFinish = lambda n: None):
    '''
    Depth-First Visit (DFV) of graph g from node root: initializes the nodes, then calls dfv_rec.

    onDiscovery: function called on each node when it is discovered (i.e., first seen);
                 if it returns a true value, the visit stops and that node is returned (Depth-First Search, DFS)
    onFinish: function called on each node when it is finished (after the visits from all its neighbors)

    Returns the node for which onDiscovery returned a true value, or None if there is no such node.

    Annotations. Each node n in g should be annotated with:
    - g.nodes[n][L_STATUS]: status of n (V_STATUS_UNSEEN, V_STATUS_DISCOVERED, V_STATUS_FINISHED)
    - g.nodes[n][L_PARENT]: parent of n in the DFV tree (None for root and for the nodes not reached)
    - g.nodes[n][L_DIST]: depth of n in the DFV tree, NOT the shortest distance from root (inf for the nodes not reached)
    '''
    initialize_visit(g)  # precondition of dfv_rec
    return dfv_rec(g, root, onDiscovery, onFinish)

def dfv_rec(g, root, onDiscovery, onFinish):
    '''
    Recursive DFV from node root (function DFV in the slides): parameters, result and annotations as in dfv.

    Requires the nodes to be initialized by initialize_visit, and g.nodes[root][L_PARENT] to be set by the caller
    (None for the root of the whole visit).
    '''
    g.nodes[root][L_STATUS] = V_STATUS_DISCOVERED
    parent = g.nodes[root][L_PARENT]
    g.nodes[root][L_DIST] = 0 if parent is None else g.nodes[parent][L_DIST] + 1
    if onDiscovery(root):
        return root
    for neighbor in g.neighbors(root):
        if g.nodes[neighbor][L_STATUS] == V_STATUS_UNSEEN:
            g.nodes[neighbor][L_PARENT] = root
            r = dfv_rec(g, neighbor, onDiscovery, onFinish)  # recursive visit from neighbor
            if r is not None:
                return r
    g.nodes[root][L_STATUS] = V_STATUS_FINISHED
    onFinish(root)
    return None

def initialize_single_source(g, src):
    '''
    Initialization for the single-source minimum-cost path algorithms (Initialize-Single-Source in the slides).
    '''
    for n in g.nodes:
        g.nodes[n][L_VISITED] = False      # whether n has been visited yet
        g.nodes[n][L_PARENT] = None        # predecessor of n along the minimum-cost path (prev in the slides)
        g.nodes[n][L_DIST] = float("inf")  # cost of the minimum-cost path (dist in the slides)
    g.nodes[src][L_DIST] = 0

def dijkstra(g, src):
    '''
    Dijkstra's algorithm: computes the minimum-cost paths from node src to all the nodes of g.
    Requires non-negative edge weights (edge attribute 'weight').

    Annotations. Each node n in g should be annotated with:
    - g.nodes[n][L_VISITED]: whether n has been visited (at the end, True for all the nodes)
    - g.nodes[n][L_DIST]: cost of the minimum-cost path from src to n (inf if n is not reachable from src)
    - g.nodes[n][L_PARENT]: predecessor of n along the minimum-cost path (None for src and for the nodes not reachable)
    '''
    initialize_single_source(g, src)
    unvisited = list(g.nodes)  # in insertion order, so that ties are broken as in the slides
    while unvisited:
        # select the unvisited node at minimum distance (linear search: O(V), so O(V^2) in total)
        current = min(unvisited, key=lambda node: g.nodes[node][L_DIST])
        unvisited.remove(current)
        g.nodes[current][L_VISITED] = True
        # relax the edges from current
        for neighbor in g.neighbors(current):
            d = g.nodes[current][L_DIST] + g.edges[current, neighbor]['weight']
            if d < g.nodes[neighbor][L_DIST]:  # update only if the new parent decreases the path cost
                g.nodes[neighbor][L_DIST] = d
                g.nodes[neighbor][L_PARENT] = current

def shortest_path(g, src, dest):
    '''
    Minimum-cost path from node src to node dest in graph g, already annotated by dijkstra(g, src).

    Returns the list of the nodes of the path, from src to dest (both included), obtained by following
    the parents (L_PARENT) back from dest to src; returns an empty list if dest is not reachable from src.
    '''
    if g.nodes[dest][L_DIST] == float("inf"):
        return []  # dest not reachable from src
    path = [dest]
    current = dest
    while current != src:
        current = g.nodes[current][L_PARENT]
        path.append(current)
    path.reverse()
    return path

if __name__ == "__main__":
    # The weighted graph of the examples on minimum-cost paths in the slides
    g = nx.Graph()
    default_node_attributes = {L_LABEL: '', L_COLOR: '#ededed'}
    g.add_nodes_from(char_range('A','F'), **default_node_attributes)
    g.add_weighted_edges_from([('A','B',1), ('A','F',3), ('B','C',3), ('B','E',5), ('B','F',1),
                            ('C','D',2), ('D','E',1), ('D','F',6), ('E','F',2)], )
    pos = { 'A': (0,0.5), 'B': (1,1), 'C': (2,1), 'D':(3,0.5), 'E':(2,0), 'F':(1,0) }

    print("*** BFV")
    bfv(g, 'A', onVisit=print) # expected print order: ABFCED
    print("\n*** BFS: first node discovered at distance 2 from A")
    print(bfv(g, 'A', onDiscovery=lambda n: g.nodes[n][L_DIST] == 2)) # expected: C
    print("\n*** DFV")
    dfv(g, 'A', onDiscovery=print) # expected print order: ABCDEF
    print("\n*** DFS: first node discovered at depth 3 in the DFV tree from A")
    print(dfv(g, 'A', onDiscovery=lambda n: g.nodes[n][L_DIST] == 3)) # expected: D (at distance 2 from A: see the BFV)
    print("\n*** Dijkstra")
    dijkstra(g, 'A') # should annotate the nodes in the graph
    print(f"Distance from A to D: {g.nodes['D'][L_DIST]}") # expected: 5
    print(f"Shortest path from A to D: {shortest_path(g, 'A', 'D')}") # expected: ['A', 'B', 'F', 'E', 'D']

    plot_basic_graph(g, pos)
