/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:27 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:28 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap_requests(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	sift_up(t_heap *heap, int idx)
{
	t_request	*items;
	int			parent;

	items = heap->items;
	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (!has_higher_priority(items[idx], items[parent], heap->scheduler))
			break ;
		swap_requests(&items[idx], &items[parent]);
		idx = parent;
	}
}

static void	sift_down(t_heap *heap, int idx)
{
	t_request	*items;
	int			left;
	int			right;
	int			best;

	items = heap->items;
	while (1)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		best = idx;
		if (left < heap->size && has_higher_priority(items[left],
				items[best], heap->scheduler))
			best = left;
		if (right < heap->size && has_higher_priority(items[right],
				items[best], heap->scheduler))
			best = right;
		if (best == idx)
			break ;
		swap_requests(&items[idx], &items[best]);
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
