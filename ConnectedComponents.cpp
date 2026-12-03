#include "ConnectedComponents.h"
#include "NumberToString.h"

ConnectedComponents::ConnectedComponents()
{
	componentCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		component[i] = -1;
	}
}

// Labels every vertex with a component number (0, 1, 2, ...).
// Written for undirected graphs: a directed edge is followed only in its own direction.
void ConnectedComponents::run(const Graph& graph, AlgorithmState& state)
{
	state.reset();

	componentCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		component[i] = -1;
	}

	int stack[MAX_VERTICES];
	int top = 0;
	int vertexCount = graph.getVertexCount();

	for (int start = 0; start < vertexCount; start++)
	{
		if (component[start] != -1)
		{
			continue;
		}

		// New component: everything reachable from start gets the same number
		component[start] = componentCount;
		state.vertexStates[start] = AlgorithmState::VERTEX_FRONTIER;
		stack[top] = start;
		top++;

		while (top > 0)
		{
			top--;
			int vertex = stack[top];

			state.currentVertex = vertex;
			state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;

			const AdjNode* node = graph.getNeighbours(vertex);

			while (node != NULL)
			{
				if (component[node->vertexId] == -1)
				{
					component[node->vertexId] = componentCount;
					state.vertexStates[node->vertexId] = AlgorithmState::VERTEX_FRONTIER;
					state.edgeStates[node->edgeId] = AlgorithmState::EDGE_ACCEPTED;

					stack[top] = node->vertexId;
					top++;
				}

				node = node->next;
			}
		}

		componentCount++;
	}

	state.currentVertex = -1;
	state.completed = true;
	state.success = true;
	state.message = "Found " + intToString(componentCount) + " connected component(s)";
}

// -1 if the vertex is invalid or run has not labelled it
int ConnectedComponents::getComponent(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return component[vertex];
}

int ConnectedComponents::getComponentCount() const
{
	return componentCount;
}
