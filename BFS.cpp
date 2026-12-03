#include "BFS.h"
#include "NumberToString.h"

BFS::BFS()
{
	front = 0;
	rear = 0;
	traversalCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		queue[i] = -1;
		traversalOrder[i] = -1;
		parent[i] = -1;
		parentEdge[i] = -1;
	}
}

// Visits every vertex reachable from start, layer by layer, using a queue.
// A vertex is "discovered" once its state is no longer VERTEX_UNVISITED.
void BFS::run(const Graph& graph, int start, AlgorithmState& state)
{
	state.reset();

	front = 0;
	rear = 0;
	traversalCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		queue[i] = -1;
		traversalOrder[i] = -1;
		parent[i] = -1;
		parentEdge[i] = -1;
	}

	state.completed = true;

	if (!graph.isValidVertex(start))
	{
		state.success = false;
		state.message = "BFS needs a valid start vertex";
		return;
	}

	queue[rear] = start;
	rear++;
	state.vertexStates[start] = AlgorithmState::VERTEX_FRONTIER;

	while (front < rear)
	{
		int vertex = queue[front];
		front++;

		state.currentVertex = vertex;
		state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

		traversalOrder[traversalCount] = vertex;
		traversalCount++;

		const AdjNode* node = graph.getNeighbours(vertex);

		while (node != NULL)
		{
			int next = node->vertexId;
			int edge = node->edgeId;

			if (state.vertexStates[next] == AlgorithmState::VERTEX_UNVISITED)
			{
				// First time we reach next: this edge becomes a tree edge
				state.vertexStates[next] = AlgorithmState::VERTEX_FRONTIER;
				state.edgeStates[edge] = AlgorithmState::EDGE_ACCEPTED;

				parent[next] = vertex;
				parentEdge[next] = edge;

				queue[rear] = next;
				rear++;
			}
			else if (state.edgeStates[edge] == AlgorithmState::EDGE_UNVISITED)
			{
				// next was already discovered, so this edge is not needed
				state.edgeStates[edge] = AlgorithmState::EDGE_REJECTED;
			}

			node = node->next;
		}

		state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
	}

	state.currentEdge = -1;
	state.currentVertex = -1;
	state.success = true;
	state.message = "BFS from " + graph.getVertex(start)->label + " visited " + intToString(traversalCount) + " vertices";
}

int BFS::getTraversalCount() const
{
	return traversalCount;
}

// Index 0 is the start vertex; returns -1 for an invalid index
int BFS::getTraversalVertex(int index) const
{
	if (index < 0 || index >= traversalCount)
	{
		return -1;
	}

	return traversalOrder[index];
}

// -1 means no parent (the start vertex or a vertex that was not reached)
int BFS::getParent(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parent[vertex];
}

int BFS::getParentEdge(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parentEdge[vertex];
}

// Number of vertices still waiting in the queue (0 after run finishes)
int BFS::getQueueSize() const
{
	return rear - front;
}

// index 0 is the vertex that will be processed next
int BFS::getQueueVertex(int index) const
{
	if (index < 0 || index >= rear - front)
	{
		return -1;
	}

	return queue[front + index];
}
