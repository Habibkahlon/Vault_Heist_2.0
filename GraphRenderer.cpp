#include "GraphRenderer.h"
#include <cmath>
using namespace std;

GraphRenderer::GraphRenderer()
{
	chest.setSize(110, 88);
}
void GraphRenderer::draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target)
{
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* e = graph.getEdge(i);
		const GraphVertex* a = graph.getVertex(e->from);
		const GraphVertex* b = graph.getVertex(e->to);
		float dx = b->x - a->x, dy = b->y - a->y;
		RectangleShape line({sqrt(dx * dx + dy * dy), edges[i] ? 8.f : 4.f});
		line.setOrigin({0, line.getSize().y / 2});
		line.setPosition({a->x, a->y});
		line.setRotation(radians(atan2(dy, dx)));
		line.setFillColor(edges[i] ? Color(255, 240, 120) : Color(242, 190, 85));
		line.setOutlineThickness(2);
		line.setOutlineColor(edges[i] ? Color(170, 105, 20) : Color(95, 49, 22));
		window.draw(line);
	}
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
