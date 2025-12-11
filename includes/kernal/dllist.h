#ifndef __DLLIST_H__
#define __DLLIST_H__

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#include <stdio.h>
#include <stdint.h>

struct DLList
{
    struct DLList *pre;
    struct DLList *next;
};
typedef struct DLList DLList;

static inline void DLListInit(DLList *l)
{
    l->pre = l;
    l->next = l;
}

static inline void DLListRemove(DLList *n)
{
    n->next->pre = n->pre;
    n->pre->next = n->next;
    n->next = NULL;
    n->pre = NULL;
}

static inline void DLListHeadAdd(DLList *l, DLList *n)
{
    n->next = l->next;
    n->pre = l;
    l->next->pre = n;
    l->next = n;
}

static inline void DLListTailAdd(DLList *l, DLList *n)
{
    DLListHeadAdd(l->pre, n);
}

static inline void DLListHeadAddList(DLList *old_list, DLList *new_list)
{
    DLList *old_head = old_list->next;
    DLList *old_tail = old_list;
    DLList *new_head = new_list;
    DLList *new_tail = new_list->pre;

    old_tail->next = new_head;
    new_head->pre = old_tail;
    old_head->pre = new_tail;
    new_tail->next = old_head;
}

static inline void DLListTailAddList(DLList *old_list, DLList *new_list)
{
    DLListHeadAddList(old_list->pre, new_list);
}

static inline DLList *DLListTakeFirst(DLList *l)
{
    DLList *n = l->next;
    DLListRemove(n);
    return n;
}

static inline uint32_t DLListSize(DLList *l)
{
    uint32_t count = 0;

    DLList *n;
    for (n = l->next; n != l; n = n->next)
    {
        count++;
    }
    
    return count;
}

#define DL_LIST_IN(l) ((l)->next != nullptr && (l)->pre != nullptr)

#define DL_LIST_EMPTY(l) ((l)->next == (l))

#define DL_LIST_FIRST(l) (l)->next

#define DL_LIST_LAST(l) (l)->pre

#define DL_LIST_FOREACH(l, n, next) for ((n) = (l)->next, (next) = (l)->next->next; (n) != (l); (n) = (next), (next) = (next)->next)

#define DL_LIST_MOVE(src, dst)         \
    do                                 \
    {                                  \
        if (DL_LIST_EMPTY(src))        \
        {                              \
            DLListInit(dst);           \
        }                              \
        else                           \
        {                              \
            (dst)->next = (src)->next; \
            (dst)->pre = (src)->pre;   \
            (dst)->next->pre = (dst);  \
            (dst)->pre->next = (dst);  \
            DLListInit(src);           \
        }                              \
    } while (0)

#define OFFSET_OF_FIELD(type, field) ((uintptr_t) & ((type *)0)->field)

#define OFFSET_OF_MEMBER(type, member) ((uintptr_t) & ((type *)0)->member)

#define FIELD_TO_TYPE(item, type, field) \
    ((type *)(void *)((char *)(item)-OFFSET_OF_FIELD(type, field)))

#define MEMBER_TO_TYPE(item, type, member) \
    ((type *)(void *)((char *)(item)-OFFSET_OF_MEMBER(type, member)))

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // __DLLIST_H__
