#include "codexion.h"

int	req_before(t_request a, t_request b, t_sched sched)
{
	if (sched == POLICY_EDF && a.deadline != b.deadline)
		return (a.deadline < b.deadline);
	return (a.seq < b.seq);
}

int	heap_init(t_heap *heap, int capacity, t_sched scheduler)
{
	heap->items = NULL;
	heap->size = 0;
	heap->capacity = 0;
	heap->scheduler = scheduler;
	if (capacity <= 0)
		return (1);
	heap->items = malloc(sizeof(t_request) * capacity);
	if (!heap->items)
		return (1);
	heap->capacity = capacity;
	return (0);
}

void	heap_destroy(t_heap *heap)
{
	free(heap->items);
	heap->items = NULL;
	heap->size = 0;
	heap->capacity = 0;
}

int	heap_peek(const t_heap *heap, t_request *out)
{
	if (heap->size <= 0)
		return (1);
	*out = heap->items[0];
	return (0);
}
