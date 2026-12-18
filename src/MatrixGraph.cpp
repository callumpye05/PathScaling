#include "MatrixGraph.hpp"
#include <stdexcept>
#include <limits>




int validateVertexCountMatrix(int n) {
    if (n < 0){
        throw std::invalid_argument("number of vertices cannot be negative");
    }
    return n;
}


// O(V**2) in terms of memory occupied with V being the amount of vertices. 
MatrixGraph::MatrixGraph(int n, bool directed): 
    n(validateVertexCountMatrix(n)),
    adj(n,std::vector<std::optional<int>>(n)),
    isDirected(directed), 
    negativeCounter(0)
{
}





// time complexity O(1) , space memory O(1) 
void MatrixGraph::addEdge(int source, int dest, int weight) {
    if (source < 0 || source >= n || dest < 0 || dest >= n) {
        throw std::out_of_range("Invalid vertex index");
    }

    if (adj[source][dest].has_value() &&adj[source][dest].value() < 0) {
        negativeCounter--;
    }
    if (weight < 0) {
        negativeCounter++;
    }

    adj[source][dest] = weight;
    if (!isDirected) {
        adj[dest][source] = weight;
    }
}

// time complexity O(1) ,  space memory O(1) 
void MatrixGraph::removeEdge(int source , int dest) {
    if (source < 0 || source >= n || dest < 0 || dest >= n) {
        throw std::out_of_range("Invalid vertex index");
    }

    if(adj[source][dest] == std::nullopt) {
        throw std::invalid_argument("There is no edge between these vertices");
    }

    if(adj[source][dest].value() < 0 ) {
        negativeCounter--; 
    }

    adj[source][dest] = std::nullopt;
    if(!isDirected) {
        adj[dest][source] = std::nullopt;
    }
}

bool MatrixGraph::canRelax(int source, int dest, const std::vector<int>& distance) {
    const int imin = std::numeric_limits<int>::min();
    const int imax = std::numeric_limits<int>::max();

    if (!adj[source][dest].has_value()) {
        return false;
    }
    int weight = *adj[source][dest];

    //if equal to imax
    if (distance[source] ==imax) {
        return false;
    }

    //overflow check
    if (weight > 0) {
        if (distance[source] > imax - weight) {
            return false;
        }
    }

    //underflow check
    else if (weight < 0) {
        if (distance[source] < imin -weight) {
            return false;
        }
    }

    return distance[source] + weight < distance[dest];
}




void MatrixGraph::relax(int source, int dest , std::vector<int>& distance) {
    if(canRelax(source , dest , distance)) {
        if (distance[source] + *adj[source][dest] < distance[dest]) {
            distance[dest] = distance[source] + *adj[source][dest];
        }
    }  
}

std::vector<int> MatrixGraph::Dijkstra(int source) {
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
        for (int j = 0 ; j < n ; j++) {
            if(adj[minVertex][j]) {
                relax(minVertex , j , distance);
            }
        }
       
    }

    return distance;
}




std::vector<int> MatrixGraph::bellmanFord(int source) {
    int imax = std::numeric_limits<int>::max();
    std::vector<int> distance(n,imax); 
    std::vector<bool> visited(n , false);
    
    if (source < 0 || source >= n) {
        throw std::invalid_argument("Invalid source");
    }

    distance[source] = 0;
    for(int i = 1 ; i <= n-1 ; i++) {
        for(int k = 0 ; k < n ; k++) {
            for(int j = 0 ; j < n ; j++) {
                if(adj[k][j].has_value()) {
                    relax(k,j,distance);
                }
            }
        }
    }
    for(int k =0 ; k < n ; k++){
            for(int j = 0 ; j < n ; j++) {
                if(adj[k][j].has_value()) {
                    if(canRelax(k , j , distance)) {
                        throw std::invalid_argument("graph contains a negative cycle");
                    }
                }
            }
    }
    return distance;

}