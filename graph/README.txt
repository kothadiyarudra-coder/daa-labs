DAA Tutorial 6 - C++17 Solutions
=================================

The supplied tutorial contains five graph-algorithm problems. It gives task descriptions
but does not include specific graph diagrams, edge lists, capacities, or weights. Therefore,
these are reusable C++17 implementations that accept the graph as input; they are not
hard-coded answers for a particular graph.

Files
-----
1. BFS_DFS_Cycle_Detection.cpp
   BFS, DFS, discovery/finishing times, DFS edge classification, cycle detection.
2. Topological_Sort_and_Strongly_Connected_Components.cpp
   Kahn's topological sort and Kosaraju's SCC algorithm.
3. Minimum_Spanning_Tree_Kruskal_Prim.cpp
   Kruskal's and Prim's MST algorithms.
4. Shortest_Paths_Dijkstra_Bellman_Ford_Floyd_Warshall.cpp
   Dijkstra, Bellman-Ford, and Floyd-Warshall.
5. Network_Flow_Max_Flow_Bipartite_Matching_Min_Cost.cpp
   Dinic maximum flow/min-cut, bipartite matching, and min-cost max-flow.

Compile any file:
    g++ -std=c++17 -O2 -Wall filename.cpp -o program

Run:
    ./program
On Windows:
    g++ -std=c++17 -O2 -Wall filename.cpp -o program.exe
    .\program.exe

Vertex numbering
---------------
All programs use vertices 0, 1, ..., n-1. If your tutorial diagram labels vertices
1, 2, ..., n, subtract 1 from every vertex label in the input.

Input formats
------------

1) BFS_DFS_Cycle_Detection.cpp
    n m
    u1 v1
    ...
    um vm
    directed start
For directed=1, edges are directed. For directed=0, edges are treated as undirected.
The graph is traversed from start; DFS timing/classification and cycle detection cover
all components.

2) Topological_Sort_and_Strongly_Connected_Components.cpp
    n m
    u1 v1
    ...
    um vm
All edges are directed u -> v.

3) Minimum_Spanning_Tree_Kruskal_Prim.cpp
    n m
    u1 v1 w1
    ...
    um vm wm
    start
All edges are undirected. The final value is the start vertex for Prim.

4) Shortest_Paths_Dijkstra_Bellman_Ford_Floyd_Warshall.cpp
    n m
    u1 v1 w1
    ...
    um vm wm
    source target
Edges are directed. Dijkstra runs only when every edge weight is non-negative.
Bellman-Ford checks for a negative cycle reachable from source. Floyd-Warshall
prints the all-pairs distance matrix and checks its diagonal for negative cycles.

5) Network_Flow_Max_Flow_Bipartite_Matching_Min_Cost.cpp
Choose a mode first.

Mode 1 - maximum flow:
    1
    n m
    u1 v1 capacity1
    ...
    um vm capacitym
    source sink

Mode 2 - bipartite maximum matching:
    2
    L R m
    left1 right1
    ...
    leftm rightm
Left vertices are 0..L-1; right vertices are 0..R-1. The program prints matched pairs.

Mode 3 - min-cost max-flow:
    3
    n m
    u1 v1 capacity1 cost1
    ...
    um vm capacitym costm
    source sink

Notes
-----
- Input formats are documented in each source file as well.
- For the undirected DFS edge classification, BACK edges are reported; FORWARD/CROSS
  classification is meaningful for directed DFS.
- The min-cost max-flow implementation uses shortest paths in the residual network and
  is intended for ordinary tutorial-sized inputs.
