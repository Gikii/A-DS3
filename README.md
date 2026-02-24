# Graph Parameters Analyzer

An algorithmic tool designed to load, process, and analyze multiple undirected graphs. This project was developed as an Algorithms and Data Structures assignment to demonstrate proficiency in graph theory, traversal algorithms, and heuristic problem-solving. 

## Technologies and Data Structures

1. **Language:** C++ (Standard for algorithmic problem solving)
2. **Representation:** Adjacency lists for efficient memory management and traversal of sparse graphs.
3. **Algorithms Used:** Breadth-First Search (BFS) / Depth-First Search (DFS) for connectivity and eccentricity, greedy algorithms for graph coloring, and combinatorial searches for specific subgraphs.

## Analyzed Graph Parameters

The application parses an input stream of graphs and computes the following structural properties:

1. **Degree Sequence:** Calculates the degree for every vertex in the graph.
2. **Connected Components:** Identifies and counts the number of distinct connected components.
3. **Bipartiteness:** Evaluates whether the graph can be colored using only two colors (checks for the absence of odd-length cycles).
4. **Vertex Eccentricity:** Computes the maximum shortest-path distance from each vertex to any other vertex within its connected component.
5. **Planarity:** Determines if the graph can be drawn on a flat plane without any edges crossing.
6. **Graph Coloring Heuristics:** Assigns colors (represented by natural numbers starting from 1) to vertices using three different approaches:
   * **Greedy Method:** Colors vertices strictly in the order of their numerical IDs.
   * **Largest First (LF) Method:** Orders vertices by their degree in descending order, resolving ties by the lowest vertex ID.
   * **SLF Method:** Advanced heuristic that resolves ties by prioritizing the highest vertex degree, falling back to the lowest numerical ID if the tie persists.
7. **C4 Subgraphs:** Calculates the exact number of distinct cycles of length 4 existing within the graph structure.
8. **Graph Complement Edges:** Computes the number of edges that would exist in the complement of the given graph.

## Input and Output Format

### Input Specification
* The first line contains an integer `k` representing the number of graphs to process.
* This is followed by `k` data sets. Each set starts with the graph order `n` (number of vertices).
* The following `n` lines represent the adjacency list for each vertex, starting with the number of neighbors `s`, followed by `s` neighbor IDs.

### Output Specification
* The program prints `k` sets of responses corresponding to the calculated parameters.
* Sequences of numbers are printed for degree sequences, eccentricities, and coloring results.
* Boolean values (`T` for True, `F` for False) are printed for bipartiteness and planarity.
* Single integers are printed for component counts, C4 subgraphs, and complement edges.
* Features that are intentionally left unimplemented will output a single `?` character to maintain the output structure.

## Setup and Compilation

To compile and run this analyzer:

1. Clone the repository to your local machine.
2. Navigate to the project directory in your terminal.
3. Compile the source code using the command:
   `g++ Graphs -o graph_analyzer -O3 -Wall`
4. Run the application and provide the input via standard input:
   `./graph_analyzer < input.txt`
