import unittest
import networkx as nx
import graphs
from graphs import L_STATUS, L_VISITED, L_PARENT, L_DIST, V_STATUS_VISITED, V_STATUS_FINISHED

# Final annotations of Dijkstra's algorithm from A in the example of the slides
DIJKSTRA_DIST = {'A': 0, 'B': 1, 'C': 4, 'D': 5, 'E': 4, 'F': 2}
DIJKSTRA_PARENT = {'A': None, 'B': 'A', 'C': 'B', 'D': 'E', 'E': 'F', 'F': 'B'}

class TestGraphsAlgorithms(unittest.TestCase):
    def setUp(self):
        # The weighted graph of the examples on minimum-cost paths in the slides
        self.g = nx.Graph()
        self.g.add_nodes_from(list('ABCDEF'), label='', color='#ededed')
        self.g.add_weighted_edges_from([('A','B',1), ('A','F',3), ('B','C',3), ('B','E',5), ('B','F',1),
                            ('C','D',2), ('D','E',1), ('D','F',6), ('E','F',2)], )

    def annotations(self, attribute):
        return {n: self.g.nodes[n][attribute] for n in self.g.nodes}

    def test_bfv(self):
        # exercise 1
        discovered, visited = [], []
        result = graphs.bfv(self.g, 'A', onDiscovery=lambda n: discovered.append(n), onVisit=lambda n: visited.append(n))
        self.assertIsNone(result)
        self.assertEqual(discovered, list('ABFCED'))
        self.assertEqual(visited, list('ABFCED'))
        self.assertEqual(self.annotations(L_DIST), {'A': 0, 'B': 1, 'F': 1, 'C': 2, 'E': 2, 'D': 2})
        self.assertEqual(self.annotations(L_PARENT), {'A': None, 'B': 'A', 'F': 'A', 'C': 'B', 'E': 'B', 'D': 'F'})
        self.assertEqual(set(self.annotations(L_STATUS).values()), {V_STATUS_VISITED})

    def test_bfs(self):
        # exercise 1: search (onDiscovery returns a true value)
        visited = []
        result = graphs.bfv(self.g, 'A', onDiscovery=lambda n: self.g.nodes[n][L_DIST] == 2, onVisit=lambda n: visited.append(n))
        self.assertEqual(result, 'C')
        self.assertEqual(visited, ['A'])  # the visit stops when C is discovered, while visiting B
        self.assertEqual(graphs.bfv(self.g, 'A', onDiscovery=lambda n: n == 'A'), 'A')
        self.assertIsNone(graphs.bfv(self.g, 'A', onDiscovery=lambda n: n == 'Z'))

    def test_dfv(self):
        # exercise 2
        discovered, finished = [], []
        result = graphs.dfv(self.g, 'A', onDiscovery=lambda n: discovered.append(n), onFinish=lambda n: finished.append(n))
        self.assertIsNone(result)
        self.assertEqual(discovered, list('ABCDEF'))
        self.assertEqual(finished, list('FEDCBA'))
        self.assertEqual(self.annotations(L_PARENT), {'A': None, 'B': 'A', 'C': 'B', 'D': 'C', 'E': 'D', 'F': 'E'})
        # depth in the DFV tree (e.g., D is at depth 3, but at distance 2 from A)
        self.assertEqual(self.annotations(L_DIST), {'A': 0, 'B': 1, 'C': 2, 'D': 3, 'E': 4, 'F': 5})
        self.assertEqual(set(self.annotations(L_STATUS).values()), {V_STATUS_FINISHED})

    def test_dfs(self):
        # exercise 2: search (onDiscovery returns a true value)
        finished = []
        result = graphs.dfv(self.g, 'A', onDiscovery=lambda n: self.g.nodes[n][L_DIST] == 3, onFinish=lambda n: finished.append(n))
        self.assertEqual(result, 'D')
        self.assertEqual(finished, [])  # D goes back up the recursive calls, which stop without finishing any node
        self.assertEqual(graphs.dfv(self.g, 'A', onDiscovery=lambda n: n == 'A'), 'A')
        self.assertIsNone(graphs.dfv(self.g, 'A', onDiscovery=lambda n: n == 'Z'))

    def test_dijkstra(self):
        # exercise 3
        graphs.dijkstra(self.g, 'A')
        self.assertEqual(self.annotations(L_DIST), DIJKSTRA_DIST)
        self.assertEqual(self.annotations(L_PARENT), DIJKSTRA_PARENT)
        self.assertEqual(set(self.annotations(L_VISITED).values()), {True})

    def test_shortest_path(self):
        # exercise 4: the nodes are annotated by hand as dijkstra(g, 'A') does (so that this test does not
        # depend on exercise 3), plus a node G not reachable from A
        self.g.add_node('G')
        dist = DIJKSTRA_DIST | {'G': float("inf")}
        parent = DIJKSTRA_PARENT | {'G': None}
        for n in self.g.nodes:
            self.g.nodes[n][L_VISITED] = True
            self.g.nodes[n][L_DIST] = dist[n]
            self.g.nodes[n][L_PARENT] = parent[n]
        self.assertEqual(graphs.shortest_path(self.g, 'A', 'D'), list('ABFED'))
        self.assertEqual(graphs.shortest_path(self.g, 'A', 'A'), ['A'])
        self.assertEqual(graphs.shortest_path(self.g, 'A', 'G'), [])

if __name__ == '__main__':
    unittest.main(verbosity=2)
