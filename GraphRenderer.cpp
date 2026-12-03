#include "GraphRenderer.h"
#include <cmath>
using namespace std;

GraphRenderer::GraphRenderer()
{
	chest.setSize(110, 88);
}
// Half the size of a drawn chest (see the constructor); an arrow stops at the chest border.
static const float CHEST_HALF_WIDTH = 55.f;
static const float CHEST_HALF_HEIGHT = 44.f;

// Draws every edge as a street. A directed edge also gets an arrowhead at its destination.
void GraphRenderer::drawEdges(RenderWindow& window, const Graph& graph, const bool* edges)
{
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* e = graph.getEdge(i);
		const GraphVertex* a = graph.getVertex(e->from);
		const GraphVertex* b = graph.getVertex(e->to);
		float dx = b->x - a->x, dy = b->y - a->y;
		float length = sqrt(dx * dx + dy * dy);
		RectangleShape line({length, edges[i] ? 8.f : 4.f});
		line.setOrigin({0, line.getSize().y / 2});
		line.setPosition({a->x, a->y});
		line.setRotation(radians(atan2(dy, dx)));
		line.setFillColor(edges[i] ? Color(255, 240, 120) : Color(242, 190, 85));
		line.setOutlineThickness(2);
		line.setOutlineColor(edges[i] ? Color(170, 105, 20) : Color(95, 49, 22));
		window.draw(line);

		if (e->directed && length > 0)
		{
			// ux, uy is the unit vector from the start to the destination.
			float ux = dx / length, uy = dy / length;
			// How far from the destination's centre the line leaves the chest rectangle.
			float tx = fabs(ux) > 0.0001f ? CHEST_HALF_WIDTH / fabs(ux) : 1000000.f;
			float ty = fabs(uy) > 0.0001f ? CHEST_HALF_HEIGHT / fabs(uy) : 1000000.f;
			float border = (tx < ty ? tx : ty) + 4.f;
			Vector2f tip(b->x - ux * border, b->y - uy * border);
			Vector2f base(tip.x - ux * 28.f, tip.y - uy * 28.f);
			// (-uy, ux) is perpendicular to the edge; it gives the two wings of the arrowhead.
			ConvexShape arrow(3);
			arrow.setPoint(0, tip);
			arrow.setPoint(1, Vector2f(base.x - uy * 14.f, base.y + ux * 14.f));
			arrow.setPoint(2, Vector2f(base.x + uy * 14.f, base.y - ux * 14.f));
			arrow.setFillColor(edges[i] ? Color(255, 240, 120) : Color(242, 190, 85));
			arrow.setOutlineThickness(2);
			arrow.setOutlineColor(edges[i] ? Color(170, 105, 20) : Color(95, 49, 22));
			window.draw(arrow);
		}
	}
}

// Draws the graph with one explicit chest state per vertex (0 closed, 1 open, 2 red, 3 glowing, 4 grey)
// and an optional caption under each chest, so meaning never depends on colour alone.
// edgeLabels (optional, one string per edge) puts a text tag in the middle of an edge:
// a weight, "flow/capacity", and so on. An empty string draws no tag.
// With captionsAvoidEdges, each caption goes on the side of its chest (above or below) that has
// FEWER streets attached, so captions do not sit on top of streets and their labels.
void GraphRenderer::drawStates(RenderWindow& window, const Graph& graph, const int* vertexStates, const bool* edges, Vector2f mouse, const string* captions, const string* edgeLabels, bool captionsAvoidEdges)
{
	drawEdges(window, graph, edges);
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		const GraphVertex* v = graph.getVertex(i);
		Vector2f pos(v->x, v->y);
		chest.draw(window, v->label, pos, vertexStates[i], chest.contains(pos, mouse));
	}
	if (edgeLabels != NULL)
	{
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			if (!edgeLabels[i].empty())
			{
				const Edge* e = graph.getEdge(i);
				const GraphVertex* a = graph.getVertex(e->from);
				const GraphVertex* b = graph.getVertex(e->to);
				chest.drawTagAt(window, edgeLabels[i], Vector2f((a->x + b->x) / 2.f, (a->y + b->y) / 2.f), 18);
			}
		}
	}
	if (captions != NULL)
	{
		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			if (!captions[i].empty())
			{
				const GraphVertex* v = graph.getVertex(i);
				bool above = false;
				if (captionsAvoidEdges)
				{
					int streetsAbove = 0, streetsBelow = 0;
					for (int k = 0; k < graph.getEdgeCount(); k++)
					{
						const Edge* e = graph.getEdge(k);
						int other = e->from == i ? e->to : (e->to == i ? e->from : -1);
						if (other < 0)
						{
							continue;
						}
						float dy = graph.getVertex(other)->y - v->y;
						if (dy < -20.f)
						{
							streetsAbove++;
						}
						else if (dy > 20.f)
						{
							streetsBelow++;
						}
					}
					above = streetsAbove < streetsBelow;
				}
				chest.drawCaption(window, captions[i], Vector2f(v->x, v->y), above);
			}
		}
	}
}

void GraphRenderer::draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target)
{
	drawEdges(window, graph, edges);
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		const GraphVertex* v = graph.getVertex(i);
		Vector2f pos(v->x, v->y);
		int chestState = 0;
		if (vertices[i])
		{
			if (target == -2 || (target >= 0 && graph.hasEdge(target, i)))
			{
				chestState = 1; // Open correct selected chest
			}
			else
			{
				chestState = 3; // Highlight incorrect selection
			}
		}
		chest.draw(window, v->label, pos, chestState, chest.contains(pos, mouse));
	}
}
int GraphRenderer::pickVertex(const Graph& graph, Vector2f mouse) const
{
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		const GraphVertex* v = graph.getVertex(i);
		if (chest.contains({v->x, v->y}, mouse))
		{
			return i;
		}
	}
	return -1;
}
int GraphRenderer::pickEdge(const Graph& graph, Vector2f mouse) const
{
	int best = -1;
	float bestDistance = 18 * 18;
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* e = graph.getEdge(i);
		const GraphVertex* a = graph.getVertex(e->from);
		const GraphVertex* b = graph.getVertex(e->to);
		float dx = b->x - a->x, dy = b->y - a->y;
		float length = dx * dx + dy * dy;
		if (length == 0)
		{
			continue;
		}
		float t = ((mouse.x - a->x) * dx + (mouse.y - a->y) * dy) / length;
		if (t < 0 || t > 1)
		{
			continue;
		}
		float x = mouse.x - a->x - t * dx, y = mouse.y - a->y - t * dy;
		float d = x * x + y * y;
		if (d < bestDistance)
		{
			bestDistance = d;
			best = i;
		}
	}
	return best;
}
