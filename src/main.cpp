#include <limits>
#include <vector>
#include "ListGraph.hpp"
#include "MatrixGraph.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <functional>

//check if the expected exception is thrown
template <typename Exception, typename Function>
void expectThrow(Function operation) {
    bool thrown = false;

    try {
        operation();
    }
    catch (const Exception&) {
        thrown = true;
    }

    assert(thrown && "Expected exception was not thrown");
}

void testConstructor() {
    ListGraph empty(0, true);
    ListGraph valid(5, false);

    expectThrow<std::invalid_argument>([] {
        ListGraph invalid(-1, false);
    });

    std::cout << "[PASS] Constructor\n";
}

void testDirectedGraph() {
    ListGraph g(5, true);

    //positive edge
    g.addEdge(0, 1, 10);

    assert(g.hasEdge(0, 1));
    assert(!g.hasEdge(1, 0));
    assert(g.getWeight(0, 1) == 10);
    assert(!g.hasNegativeEdges());

    // Updating an existing edge
    g.addEdge(0, 1, 20);

    assert(g.getWeight(0, 1) == 20);

    //negative edge
    g.addEdge(1, 2, -5);

    assert(g.hasNegativeEdges());
    assert(g.getWeight(1, 2) == -5);

    // Negative to positive
    g.addEdge(1, 2, 15);

    assert(g.getWeight(1, 2) == 15);
    assert(!g.hasNegativeEdges());

    //positive to negative
    g.addEdge(0, 1, -8);

    assert(g.hasNegativeEdges());

    // Removing a negative edge
    g.removeEdge(0, 1);
    assert(!g.hasEdge(0, 1));
    assert(!g.hasNegativeEdges());

    //remove positive edge
    g.removeEdge(1, 2);
    assert(!g.hasEdge(1, 2));

    std::cout << "[PASS] Directed graph\n";
}

void testUndirectedGraph() {
    ListGraph g(5, false);

    //undirected edge
    g.addEdge(0, 1, 10);

    assert(g.hasEdge(0, 1));
    assert(g.hasEdge(1, 0));

    assert(g.getWeight(0, 1) == 10);
    assert(g.getWeight(1, 0) ==10);

    // Update an existing edge
    g.addEdge(0, 1, 25);

    assert(g.getWeight(0, 1) == 25);
    assert(g.getWeight(1, 0) == 25);

    //negative edge
    g.addEdge(2, 3, -7);

    assert(g.hasNegativeEdges());
    assert(g.getWeight(2, 3) == -7);
    assert(g.getWeight(3, 2) == -7);

    // Negative to positive
    g.addEdge(2, 3, 12);

    assert(g.getWeight(2, 3)== 12);
    assert(g.getWeight(3, 2) == 12);
    assert(!g.hasNegativeEdges());

    //positive to negative
    g.addEdge(0, 1, -3);

    assert(g.hasNegativeEdges());
    assert(g.getWeight(1, 0) == -3);

    // Update through reverse direction
    g.addEdge(1, 0, 5);

    assert(g.getWeight(0, 1) == 5);
    assert(g.getWeight(1, 0) == 5);
    assert(!g.hasNegativeEdges());

    //remove undirected edge
    g.removeEdge(0, 1);

    assert(!g.hasEdge(0, 1));
    assert(!g.hasEdge(1, 0));

    std::cout << "[PASS] Undirected graph\n";
}

void testNegativeCounter() {
    ListGraph g(5, false);

    //multiple negative edges
    g.addEdge(0,1, -5);
    g.addEdge(1, 2, -10);
    g.addEdge(2, 3, -15);

    assert(g.hasNegativeEdges());

    // Remove one negative edge
    g.removeEdge(0,1);
    assert(g.hasNegativeEdges());

    //update negative to positive
    g.addEdge(1, 2, 10);
    assert(g.hasNegativeEdges());

    // Remove last negative edge
    g.removeEdge(2, 3);
    assert(!g.hasNegativeEdges());

    //negative to negative update
    g.addEdge(0, 4, -2);
    g.addEdge(0, 4, -8);
    assert(g.hasNegativeEdges());

    g.removeEdge(0, 4);
    assert(!g.hasNegativeEdges());

    std::cout << "[PASS] Negative counter\n";
}

void testInvalidOperations() {
    ListGraph g(4, false);

    //invalid vertex indexes
    expectThrow<std::out_of_range>([&] {
        g.addEdge(-1, 2, 10);
    });

    expectThrow<std::out_of_range>([&] {
        g.addEdge(0, 4, 10);
    });

    expectThrow<std::out_of_range>([&] {
        g.removeEdge(5, 1);
    });

    expectThrow<std::out_of_range>([&] {
        g.hasEdge(-1, 2);
    });

    expectThrow<std::out_of_range>([&] {
        g.getWeight(0, 4);
    });

    // No self loops
    expectThrow<std::invalid_argument>([&] {
        g.addEdge(2, 2, 10);
    });

    //removing an edge that doesn't exist
    expectThrow<std::invalid_argument>([&] 
        {
        g.removeEdge(0, 1);
    });

    //get weight of nonexistent edge
    expectThrow<std::invalid_argument>([&] {
        g.getWeight(0,1);
    });

    // Verify that invalid operations didn't modify the graph
    assert(!g.hasNegativeEdges());
    assert(!g.hasEdge(0,1));
    assert(!g.hasEdge(2, 2));

    std::cout << "[PASS] Invalid operations\n";
}


void testDijkstraDirected() {
    ListGraph g(6, true);

    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 1);
    g.addEdge(2, 1, 2);
    g.addEdge(1, 3, 1);
    g.addEdge(2, 3, 8);
    g.addEdge(2, 4, 5);
    g.addEdge(3, 4, 3);

    const int INF = std::numeric_limits<int>::max();

    std::vector<int> expected = {0, 3, 1, 4, 6, INF};

    assert(g.dijkstra(0) == expected);

    std::cout << "[PASS] Dijkstra directed graph\n";
}

void testDijkstraUndirected() {
    ListGraph g(4, false);

    g.addEdge(0, 1, 5);
    g.addEdge(1, 2, 2);
    g.addEdge(0, 2, 10);
    g.addEdge(2, 3, 3);

    std::vector<int> expected = {0, 5, 7, 10};
    std::vector<int> reverseExpected = {10, 5, 3, 0};

    assert(g.dijkstra(0) == expected);
    assert(g.dijkstra(3) == reverseExpected);

    std::cout << "[PASS] Dijkstra undirected graph\n";
}

void testDijkstraNegativeWeights() {
    ListGraph g(3, true);

    g.addEdge(0, 1, -5);

    expectThrow<std::invalid_argument>([&] {
        g.dijkstra(0);
    });

    std::cout << "[PASS] Dijkstra negative weights\n";
}

void testDijkstraInvalidSource() {
    ListGraph g(4, true);

    expectThrow<std::invalid_argument>([&] {
        g.dijkstra(-1);
    });

    expectThrow<std::invalid_argument>([&] {
        g.dijkstra(4);
    });

    std::cout << "[PASS] Dijkstra invalid source\n";
}

void testDijkstraZeroWeights() {
    ListGraph g(4, true);

    g.addEdge(0, 1, 0);
    g.addEdge(1, 2, 0);
    g.addEdge(2, 3, 5);
    g.addEdge(0, 3, 10);

    std::vector<int> expected = {0, 0, 0, 5};

    assert(g.dijkstra(0) == expected);

    std::cout << "[PASS] Dijkstra zero weights\n";
}

void testDijkstraOverflow() {
    ListGraph g(3, true);

    const int INF = std::numeric_limits<int>::max();

    g.addEdge(0, 1, INF - 5);
    g.addEdge(1, 2, 10);

    std::vector<int> expected = {0, INF - 5, INF};

    assert(g.dijkstra(0) == expected);

    std::cout << "[PASS] Dijkstra overflow protection\n";
}

void testDijkstraDisconnected() {
    ListGraph g(4, true);

    const int INF = std::numeric_limits<int>::max();

    std::vector<int> expected = {INF, 0, INF, INF};

    assert(g.dijkstra(1) == expected);

    std::cout << "[PASS] Dijkstra disconnected graph\n";
}

void testDijkstraSingleVertex() {
    ListGraph g(1, true);

    std::vector<int> expected = {0};

    assert(g.dijkstra(0) == expected);

    std::cout << "[PASS] Dijkstra single vertex\n";
}

void testDijkstraEmptyGraph() {
    ListGraph g(0, true);

    expectThrow<std::invalid_argument>([&] {
        g.dijkstra(0);
    });

    std::cout << "[PASS] Dijkstra empty graph\n";
}

void testBellmanFordPositiveWeights() {
    MatrixGraph g(6, true);

    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 1);
    g.addEdge(2, 1, 2);
    g.addEdge(1, 3, 1);
    g.addEdge(2, 3, 8);
    g.addEdge(2, 4, 5);
    g.addEdge(3, 4, 3);

    const int INF = std::numeric_limits<int>::max();

    std::vector<int> expected = {0, 3, 1, 4, 6, INF};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford positive weights\n";
}

void testBellmanFordNegativeWeights() {
    MatrixGraph g(4, true);

    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 2, -2);
    g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 3);

    std::vector<int> expected = {0, 4, 2, 5};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford negative weights\n";
}


void testBellmanFordNegativeCycle() {
    MatrixGraph g(4, true);

    g.addEdge(0, 1, 1);
    g.addEdge(1, 2, -2);
    g.addEdge(2, 3, -3);
    g.addEdge(3, 1, 1);

    expectThrow<std::invalid_argument>([&] {
        g.bellmanFord(0);
    });

    std::cout << "[PASS] Bellman-Ford negative cycle\n";
}


void testBellmanFordUnreachableNegativeCycle() {
    MatrixGraph g(5, true);

    g.addEdge(0, 1, 4);

    // Disconnected negative cycle
    g.addEdge(2, 3, -5);
    g.addEdge(3, 4, 1);
    g.addEdge(4, 2, 1);

    const int INF = std::numeric_limits<int>::max();

    std::vector<int> expected = {0, 4, INF, INF, INF};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford unreachable negative cycle\n";
}


void testBellmanFordMultiplePasses() {
    MatrixGraph g(5, true);

    g.addEdge(4, 3, 1);
    g.addEdge(3, 2, 1);
    g.addEdge(2, 1, 1);
    g.addEdge(1, 0, 1);

    std::vector<int> expected = {4, 3, 2, 1, 0};

    assert(g.bellmanFord(4) == expected);

    std::cout << "[PASS] Bellman-Ford multiple passes\n";
}

void testBellmanFordUndirected() {
    MatrixGraph g(4, false);

    g.addEdge(0, 1, 5);
    g.addEdge(1, 2, 2);
    g.addEdge(0, 2, 10);
    g.addEdge(2, 3, 3);

    std::vector<int> expected = {0, 5, 7, 10};
    std::vector<int> reverseExpected = {10, 5, 3, 0};

    assert(g.bellmanFord(0) == expected);
    assert(g.bellmanFord(3) == reverseExpected);

    std::cout << "[PASS] Bellman-Ford undirected graph\n";
}

void testBellmanFordUndirectedNegativeEdge() {
    MatrixGraph g(3, false);

    g.addEdge(0, 1, 5);
    g.addEdge(1, 2, -3);

    expectThrow<std::invalid_argument>([&] {
        g.bellmanFord(0);
    });

    std::cout << "[PASS] Bellman-Ford undirected negative edge\n";
}

void testBellmanFordZeroWeights() {
    MatrixGraph g(4, true);

    g.addEdge(0, 1, 0);
    g.addEdge(1, 2, 0);
    g.addEdge(2, 3, 5);
    g.addEdge(0, 3, 10);

    std::vector<int> expected = {0, 0, 0, 5};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford zero weights\n";
}


void testBellmanFordDisconnected() {
    MatrixGraph g(5, true);

    g.addEdge(0, 1, 3);
    g.addEdge(2, 3, 10);

    const int INF = std::numeric_limits<int>::max();

    std::vector<int> expected = {0, 3, INF, INF, INF};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford disconnected graph\n";
}


void testBellmanFordOverflow() {
    MatrixGraph g(3, true);

    const int INF = std::numeric_limits<int>::max();

    g.addEdge(0, 1, INF - 5);
    g.addEdge(1, 2, 10);

    std::vector<int> expected = {0, INF - 5, INF};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford overflow protection\n";
}

void testBellmanFordInvalidSource() {
    MatrixGraph g(4, true);

    expectThrow<std::invalid_argument>([&] {
        g.bellmanFord(-1);
    });

    expectThrow<std::invalid_argument>([&] {
        g.bellmanFord(4);
    });

    std::cout << "[PASS] Bellman-Ford invalid source\n";
}


void testBellmanFordSingleVertex() {
    MatrixGraph g(1, true);

    std::vector<int> expected = {0};

    assert(g.bellmanFord(0) == expected);

    std::cout << "[PASS] Bellman-Ford single vertex\n";
}

void testBellmanFordEmptyGraph() {
    MatrixGraph g(0, true);

    expectThrow<std::invalid_argument>([&] {
        g.bellmanFord(0);
    });

    std::cout << "[PASS] Bellman-Ford empty graph\n";
}

int main() {
    try {
        std::cout << "\n=== ListGraph tests ===\n";

        testConstructor();
        testDirectedGraph();
        testUndirectedGraph();
        testNegativeCounter();
        testInvalidOperations();

        std::cout << "\n=== ListGraph Dijkstra tests ===\n";

        testDijkstraDirected();
        testDijkstraUndirected();
        testDijkstraNegativeWeights();
        testDijkstraInvalidSource();
        testDijkstraZeroWeights();
        testDijkstraOverflow();
        testDijkstraDisconnected();
        testDijkstraSingleVertex();
        testDijkstraEmptyGraph();

        std::cout << "\n=== MatrixGraph Bellman-Ford tests ===\n";

        testBellmanFordPositiveWeights();
        testBellmanFordNegativeWeights();
        testBellmanFordNegativeCycle();
        testBellmanFordUnreachableNegativeCycle();
        testBellmanFordMultiplePasses();
        testBellmanFordUndirected();
        testBellmanFordUndirectedNegativeEdge();
        testBellmanFordZeroWeights();
        testBellmanFordDisconnected();
        testBellmanFordOverflow();
        testBellmanFordInvalidSource();
        testBellmanFordSingleVertex();
        testBellmanFordEmptyGraph();

        std::cout << "\nAll 27 tests passed!\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\n[FAIL] Unexpected exception: "
                  << e.what() << '\n';

        return 1;
    }

    return 0;
}
