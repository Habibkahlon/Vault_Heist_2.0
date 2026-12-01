#pragma once
#include <string>
using namespace std;

struct AlgorithmState
{
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;

	// Vertex visualization states
	static const int VERTEX_UNVISITED = 0;
	static const int VERTEX_FRONTIER = 1;
	static const int VERTEX_CURRENT = 2;
	static const int VERTEX_VISITED = 3;
	static const int VERTEX_ACCEPTED = 4;
	static const int VERTEX_REJECTED = 5;

	// Edge visualization states
	static const int EDGE_UNVISITED = 0;
	static const int EDGE_CURRENT = 1;
	static const int EDGE_ACCEPTED = 2;
	static const int EDGE_REJECTED = 3;

	// Visualization state of each vertex and edge
	int vertexStates[MAX_VERTICES];
	int edgeStates[MAX_EDGES];

	// Currently processed vertex and edge
	int currentVertex;
	int currentEdge;

	// Algorithm execution status
	bool completed;
	bool success;

	// Description of the current step
	string message;

	// Restore initial state
	void reset();
};