
#include "ListGraph.hpp"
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

int main() {
    try {
        testConstructor();
        testDirectedGraph();
        testUndirectedGraph();
        testNegativeCounter();
        testInvalidOperations();

        std::cout << "\nAll ListGraph tests passed!\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\n[FAIL] Unexpected exception: "
                  << e.what() << '\n';
        return 1;
    }

    return 0;
}
