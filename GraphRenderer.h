#pragma once
#include "Graph.h"
#include "ChestRenderer.h"

class GraphRenderer
{
private:
	ChestRenderer chest;
	float halfWidth, halfHeight;       // half the drawn size of a chest
	float arrowLength, arrowHalfWidth; // size of an arrowhead
	unsigned int labelSize;            // text size of the labels on streets
	void drawArrowhead(RenderWindow& window, const Graph& graph, int edge, bool highlighted);
	void drawEdges(RenderWindow& window, const Graph& graph, const bool* edges, bool arrowheads = true);
public:
	GraphRenderer();
	void setCompact(bool compact);   // smaller chests, arrowheads and labels (used by level 5.2)
	void drawStates(RenderWindow& window, const Graph& graph, const int* vertexStates, const bool* edges, Vector2f mouse, const string* captions, const string* edgeLabels = NULL, bool captionsAvoidEdges = false);
	void draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target = -1);
	int pickVertex(const Graph& graph, Vector2f mouse) const;
	int pickEdge(const Graph& graph, Vector2f mouse) const;
};
