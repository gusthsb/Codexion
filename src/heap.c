/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:30 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:31 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	has_higher_priority(t_request a, t_request b, t_policy policy)
{
	if (policy == POLICY_EDF)
	{
		if (a.deadline != b.deadline)
			return (a.deadline < b.deadline);
		return (a.arrival_order < b.arrival_order);
	}
	return (a.arrival_order < b.arrival_order);
}

int	heap_init(t_heap *heap, int capacity, t_policy scheduler)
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
