#pragma once
#include "Graph.h"
#include "ChestRenderer.h"

class GraphRenderer
{
private:
	ChestRenderer chest;
	void drawEdges(RenderWindow& window, const Graph& graph, const bool* edges);
public:
	GraphRenderer();
	void drawStates(RenderWindow& window, const Graph& graph, const int* vertexStates, const bool* edges, Vector2f mouse, const string* captions, const string* edgeLabels = NULL, bool captionsAvoidEdges = false);
	void draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target = -1);
	int pickVertex(const Graph& graph, Vector2f mouse) const;
	int pickEdge(const Graph& graph, Vector2f mouse) const;
};
