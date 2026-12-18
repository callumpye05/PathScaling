#pragma once 
#include <list> 
#include <vector>
#include <utility> 


using edgeIterator = std::list<std::pair<int,int>>::iterator;
/* 
Represents an adjacency list , n is the number of vertices , adj is the array containing each list, the type of the list is 
a Pair of type (int,int)  with the frist element being the target and the second element being the weight . 
isDirected determines whether the graph is directed or not, the negativeCounte ris a means of tracking the amount of negattive weighted arcs.  
*/
class ListGraph {
private : 
    int n;
    std::vector<std::list<std::pair<int ,int>>> adj;
    bool isDirected;
    int negativeCounter; 


public : 

    ListGraph(int n , bool isDirected);
    void addEdge(int source , int target,  int weight);
    void removeEdge(int source,int target);
    void init(int source , std::vector<int> &distance);  
    edgeIterator findEdge(int source, int dest);
    void updateEdge(int source, int dest , int weight , edgeIterator arc);
    void insertEdge(int source, int target , int weight); 

    bool hasEdge(int source, int target) const;
    int getWeight(int source, int target) const;
    bool hasNegativeEdges() const;
    
    void relax(int source, int dest , std::vector<int>& distance);
    std::vector<int> dijkstra(int source); 
    

};