#include "ListGraph.hpp"
#include <stdexcept>

using edgeIterator = std::list<std::pair<int,int>>::iterator;

ListGraph::ListGraph(int n, bool isDirected): 
    n(n),
    adj(n),
    isDirected(isDirected),
    negativeCounter(0)
{
}

//O(E) temporal complexity 
edgeIterator ListGraph::findEdge(int source , int dest) {
    for(edgeIterator it = adj[source].begin(); it != adj[source].end(); it++) {
        if(it->first == dest) {
            return it;
        }
    }
    return adj[source].end();
}

void ListGraph::updateEdge(int source, int dest , int weight) {
    
    edgeIterator arc = findEdge(source , dest);
    if(arc == adj[source].end()) {
        throw std::invalid_argument("Arc doesn't exist");
    }
    if(!isDirected) {
        edgeIterator reverseArc = findEdge(dest,source);
        if(reverseArc == adj[dest].end()) {
                throw std::invalid_argument("reverse arc doesn't exist");
        }
        reverseArc->second = weight; 
    }
    
    if(arc->second < 0) {
        negativeCounter--;
    }
    
    if(weight < 0) {
        negativeCounter++;
    }
    arc->second = weight; 

}



void ListGraph::removeEdge(int source,  int target) {
    if (source < 0 || source >= n || target < 0 || target >= n) {
        throw std::out_of_range("Invalid vertex index");
    }

    for(edgeIterator it = adj[source].begin(); it != adj[source].end(); it++) {
        if(it->first == target) {
            if(it->second < 0) {
                negativeCounter--;
            }
            adj[source].erase(it); 
            return;        }
    }

}
