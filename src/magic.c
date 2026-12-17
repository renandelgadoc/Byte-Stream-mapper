#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "magic.h"

// S2409280 – Renan Mendes 

typedef struct Node
{
    int start;
    int end;
    int delta;
    struct Node *previous;
    struct Node *next;
} Node;

struct magic
{
    Node *first;
    Node *last;
};

static Node *create_node(int start, int length, int signal)
{
    Node *node = malloc(sizeof(Node));
    node->start = start;
    node->end = start + length;
    node->delta = signal * length;
    node->previous = node->next = NULL;
    return node;
}

static void insert_operation(MAGIC m, int start, int length, int signal)
{
    Node *node = create_node(start, length, signal);
    node->previous = m->last;
    m->last->next = node;
    m->last = node;
}

static int map_in_out(MAGIC m, int pos)
{
    Node *node = m->first;

    while (node)
    {
        if (pos < node->start)
        {
            node = node->next;
            continue;
        }

        else if (pos < node->end && node->delta < 0)
        {
            return -1;
        }
        pos += node->delta;
        node = node->next;
    }
    return pos;
}

static int map_out_in(MAGIC m, int pos)
{
    Node *node = m->last;

    while (node)
    {
        if (pos < node->start)
        {
            node = node->previous;
            continue;
        }

        else if (pos < node->end && node->delta > 0)
        {
            return -1;
        }
        pos -= node->delta;
        node = node->previous;
    }
    return pos;
}

static void free_list(Node *node)
{
    Node *next;
    while (node)
    {
        next = node->next;
        free(node);
        node = next;
    }
}

MAGIC MAGICinit(void)
{
    MAGIC m = malloc(sizeof(struct magic));
    Node *node = create_node(0, 0, 0);
    m->first = node;
    m->last = node;
    return m;
}

void MAGICadd(MAGIC m, int pos, int length)
{
    if (m && pos >= 0 && length >= 0)
        insert_operation(m, pos, length, 1);
}

void MAGICremove(MAGIC m, int pos, int length)
{
    if (m && pos >= 0 && length >= 0)
        insert_operation(m, pos, length, -1);
}

int MAGICmap(MAGIC m, enum MAGICDirection direction, int pos)
{
    if (!m || pos < 0)
        return -1;
    if (direction == STREAM_IN_OUT)
    {
        return map_in_out(m, pos);
    }
    else
    {
        return map_out_in(m, pos);
    }
}

void MAGICdestroy(MAGIC m)
{
    if (m)
    {
        free_list(m->first);
        free(m);
    }
}
