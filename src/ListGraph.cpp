#include "ListGraph.hpp"
#include <stdexcept>
#include <limits>

using edgeIterator = std::list<std::pair<int,int>>::iterator;



int validateVertexCountList(int n) {
    if (n < 0){
        throw std::invalid_argument("number of vertices cannot be negative");
    }
    return n;
}


ListGraph::ListGraph(int n, bool isDirected): 
    n(validateVertexCountList(n)),
    adj(n),
    isDirected(isDirected),
    negativeCounter(0)
{
}

//O(deg+ source) temporal complexity 
edgeIterator ListGraph::findEdge(int source , int dest) {
    for(edgeIterator it = adj[source].begin(); it != adj[source].end(); it++) {
        if(it->first == dest) {
            return it;
        }
    }
    return adj[source].end();
}



void ListGraph::updateEdge(int source, int dest , int weight, edgeIterator arc) {
    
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
    auto it = findEdge(source , target);
    
    if(it == adj[source].end()) {
        throw std::invalid_argument("Arc doesn't exist, cannot be deleted");
    }
    int weight = it->second;
    if(!isDirected) {
        auto it_reverse = findEdge(target , source); 
        if(it_reverse == adj[target].end()) {
            throw std::invalid_argument("Reverse arc doesn't exist, cannot be deleted");
        }
        adj[target].erase(it_reverse);
    }
    adj[source].erase(it);
    if(weight < 0) {
        negativeCounter--;
    }
}

//considers that addEdge has already checked if the edge exists, also considers that addEdge has verified validity of the indexes. 
void ListGraph::insertEdge(int source , int target , int weight) {

    adj[source].push_back({target,weight});
    if(!isDirected) {
        
    
        try{
            adj[target].push_back({source,weight});
        }
        catch(...) {
            adj[source].pop_back();
            throw;
        }
    }
    if(weight < 0) {
        negativeCounter++;
    }
}

//main fucntion thatt calls upon helpers to tackle insertion/updating. 
//function occupies it self with necessary checks
void ListGraph::addEdge(int source, int target, int weight) {

    if (source < 0 || source >= n || target < 0 || target >= n) {
        throw std::out_of_range("Invalid vertex index");
    }
    if(source == target) {
        throw std::invalid_argument("No self loops");
    }
    
    auto it = findEdge(source , target);
    if(it == adj[source].end()) {
        insertEdge(source, target, weight);
    }
    else {
        updateEdge(source, target, weight, it);
    }

}


bool ListGraph::hasEdge(int source, int target) const {
    if (source < 0 || source >= n || target < 0 || target >= n) {
        throw std::out_of_range("Invalid vertex index");
    }
    for (const auto& edge :adj[source]) {
        if (edge.first== target) {
            return true;
        }
    }
    return false;
}

int ListGraph::getWeight(int source, int target) const {
    if (source < 0 || source >= n || target < 0 || target >= n) {
        throw std::out_of_range("Invalid vertex index");
    }
    for (const auto& edge :adj[source]) {
        if (edge.first == target) {
            return edge.second;
        }
    }
    throw std::invalid_argument("Arc doesn't exist");
}

bool ListGraph::hasNegativeEdges() const {
    return negativeCounter > 0;
}

// things to check later : potential overflow , edges not existing , but could do that in dijkstra to save time 
void ListGraph::relax(int source, int dest , std::vector<int> &d) {
    int imax = std::numeric_limits<int>::max(); 
    int weight_qr = getWeight(source , dest); 

    if(d[source] == imax ||  d[source] > imax - weight_qr) {
        return; 
    }



    if(d[source] + weight_qr < d[dest]) {
        d[dest] = d[source] + weight_qr;
    }
}


std::vector<int> ListGraph::dijkstra(int source) {
    int imax = std::numeric_limits<int>::max();
    std::vector<int> distance(n,imax); 
    std::vector<bool> visited(n , false);
    int availibleVertices = n; 

    if(source >= n || source < 0 ) {
        throw std::invalid_argument("Cannot have incorrect source");
    }
    distance[source] = 0;

    if(negativeCounter > 0) {
        throw std::invalid_argument("Graph contains negative weights");
    }

    while(availibleVertices > 0 ) {
        int minDistance = imax;
        int minVertex = -1; 
        for (int i = 0; i < n; i++) {
            if (!visited[i] && distance[i] < minDistance) {
                minDistance = distance[i];
                minVertex = i;
            }
        }
        if(minVertex == -1) {
            break;
        }
        availibleVertices--;
        visited[minVertex] = true;
        // here's where you neeed change
        for (int j = 0 ; j < n ; j++) {
            if(hasEdge(minVertex , j)) {    
                relax(minVertex , j , distance);
            }
        }
    }
    return distance;
}






