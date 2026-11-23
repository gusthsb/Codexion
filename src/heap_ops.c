#include "codexion.h"

static void	swap_req(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	sift_up(t_heap *heap, int idx)
{
	t_request	*it;
	int			parent;

	it = heap->items;
	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (!req_before(it[idx], it[parent], heap->scheduler))
			break ;
		swap_req(&it[idx], &it[parent]);
		idx = parent;
	}
}

static void	sift_down(t_heap *heap, int idx)
{
	t_request	*it;
	int			left;
	int			right;
	int			best;

	it = heap->items;
	while (1)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		best = idx;
		if (left < heap->size
			&& req_before(it[left], it[best], heap->scheduler))
			best = left;
		if (right < heap->size
			&& req_before(it[right], it[best], heap->scheduler))
			best = right;
		if (best == idx)
			break ;
		swap_req(&it[idx], &it[best]);
		idx = best;
	}
}

int	heap_push(t_heap *heap, t_request req)
{
	if (heap->size >= heap->capacity)
		return (1);
	heap->items[heap->size] = req;
	sift_up(heap, heap->size);
	heap->size++;
	return (0);
}

int	heap_pop(t_heap *heap, t_request *out)
{
	if (heap->size <= 0)
		return (1);
	if (out)
		*out = heap->items[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->items[0] = heap->items[heap->size];
		sift_down(heap, 0);
	}
	return (0);
}
