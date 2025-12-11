#ifndef __HEAP_H__
#define __HEAP_H__

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#include <stddef.h>

struct HeapNode
{
    struct HeapNode *left;
    struct HeapNode *right;
    struct HeapNode *parent;
};

struct Heap
{
    struct HeapNode *min;
    unsigned int nelts;
};

typedef bool (*HeapCompareFn)(const struct HeapNode *a, const struct HeapNode *b);

static inline void heapInit(struct Heap *heap)
{
    heap->min = NULL;
    heap->nelts = 0;
}

static inline struct HeapNode *heapMin(const struct Heap *heap)
{
    return heap->min;
}

static inline void heapNodeSwap(struct Heap *heap, struct HeapNode *parent, struct HeapNode *child)
{
    struct HeapNode *sibling;
    struct HeapNode t;

    t = *parent;
    *parent = *child;
    *child = t;

    parent->parent = child;
    if (child->left == child)
    {
        child->left = parent;
        sibling = child->right;
    }
    else
    {
        child->right = parent;
        sibling = child->left;
    }
    if (sibling != NULL)
        sibling->parent = child;

    if (parent->left != NULL)
        parent->left->parent = parent;
    if (parent->right != NULL)
        parent->right->parent = parent;

    if (child->parent == NULL)
        heap->min = child;
    else if (child->parent->left == parent)
        child->parent->left = child;
    else
        child->parent->right = child;
}

static inline void heapInsert(struct Heap *heap, struct HeapNode *newnode, HeapCompareFn less_than)
{
    struct HeapNode **child;
    unsigned int n;
    unsigned int k;

    newnode->left = NULL;
    newnode->right = NULL;
    newnode->parent = NULL;

    unsigned int path = 0;
    for (k = 0, n = 1 + heap->nelts; n >= 2; k += 1, n /= 2)
        path = (path << 1) | (n & 1);

    struct HeapNode** parent = child = &heap->min;
    while (k > 0)
    {
        parent = child;
        if (path & 1)
            child = &(*child)->right;
        else
            child = &(*child)->left;
        path >>= 1;
        k -= 1;
    }

    newnode->parent = *parent;
    *child = newnode;
    heap->nelts += 1;

    while (newnode->parent != NULL && less_than(newnode, newnode->parent))
        heapNodeSwap(heap, newnode->parent, newnode);
}

static void heapRemove(struct Heap *heap, struct HeapNode *node, HeapCompareFn less_than)
{
    unsigned int k;
    unsigned int n;

    if (heap->nelts == 0)
        return;

    unsigned int path = 0;
    for (k = 0, n = heap->nelts; n >= 2; k += 1, n /= 2)
        path = (path << 1) | (n & 1);

    struct HeapNode** max = &heap->min;
    while (k > 0)
    {
        if (path & 1)
            max = &(*max)->right;
        else
            max = &(*max)->left;
        path >>= 1;
        k -= 1;
    }

    heap->nelts -= 1;

    struct HeapNode* child = *max;
    *max = NULL;

    if (child == node)
    {
        if (child == heap->min)
        {
            heap->min = NULL;
        }
        return;
    }

    child->left = node->left;
    child->right = node->right;
    child->parent = node->parent;

    if (child->left != NULL)
    {
        child->left->parent = child;
    }

    if (child->right != NULL)
    {
        child->right->parent = child;
    }

    if (node->parent == NULL)
    {
        heap->min = child;
    }
    else if (node->parent->left == node)
    {
        node->parent->left = child;
    }
    else
    {
        node->parent->right = child;
    }

    for (;;)
    {
        struct HeapNode* smallest = child;
        if (child->left != NULL && less_than(child->left, smallest))
            smallest = child->left;
        if (child->right != NULL && less_than(child->right, smallest))
            smallest = child->right;
        if (smallest == child)
            break;

        heapNodeSwap(heap, child, smallest);
    }

    while (child->parent != NULL && less_than(child, child->parent))
        heapNodeSwap(heap, child->parent, child);
}

static inline void heapDequeue(struct Heap *heap, HeapCompareFn less_than)
{
    heapRemove(heap, heap->min, less_than);
}

static inline void heapForeach(struct HeapNode *node, void (*callback)(struct HeapNode *))
{
    if (node == nullptr)
    {
        return;
    }

    callback(node);

    heapForeach(node->left, callback);
    heapForeach(node->right, callback);
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // __HEAP_H__
