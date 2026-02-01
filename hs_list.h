/**
 * @file      hs_list.h
 * @brief     双向链表模块头文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-01 14:57:19
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#ifndef __HS_LIST_H
#define __HS_LIST_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define LIST_POISON1 NULL
#define LIST_POISON2 NULL

/**
 * @brief 根据成员变量 member 的地址获取 type(结构体) 的起始地址
 *
 * @note typeof 是 GNU 中的关键字，用于获取变量类型
 *
 * @param[in] ptr   : 指向成员变量 member 的指针
 * @param[in] type  : 结构体类型
 * @param[in] member: 结构体中的成员变量名
 */
#define container_of(ptr, type, member)                    \
    ({                                                     \
        const typeof(((type *)0)->member) *__mptr = (ptr); \
        (type *)((char *)__mptr - offsetof(type, member)); \
    })

// 链表结构
typedef struct hs_list_head
{
    struct hs_list_head *next;
    struct hs_list_head *prev;
} hs_list_head_t;

// 静态初始化一个链表头节点
#define HS_LIST_INIT_HEAD(name) {&(name), &(name)}

// 定义并初始化一个链表头节点变量(变量名为 name)
#define HS_LIST_HEAD(name) hs_list_head_t name = HS_LIST_INIT_HEAD(name)

/**
 * @brief 动态初始化（运行时初始化）一个链表头节点
 *
 * @param[in,out] hs_list: 链表头节点
 */
static inline void hs_list_init_head(hs_list_head_t *hs_list)
{
    hs_list->next = hs_list;
    hs_list->prev = hs_list;
}

/**
 * @brief 在两个已知的连续节点之间插入新的节点
 *
 * @note 仅限内部使用
 *
 * @param[in,out] prev_node: 已知的前一个节点
 * @param[in,out] next_node: 已知的后一个节点
 * @param[in,out] new_node : 待插入的新节点
 */
static inline void __hs_list_add(hs_list_head_t *prev_node, hs_list_head_t *next_node, hs_list_head_t *new_node)
{
    next_node->prev = new_node;
    new_node->next = next_node;
    new_node->prev = prev_node;
    prev_node->next = new_node;
}

/**
 * @brief 将新节点插入到链表的头部
 *
 * @param[in,out] head_node: 链表头节点
 * @param[in,out] new_node : 待插入的新节点
 *
 */
static inline void hs_list_add_head(hs_list_head_t *head_node, hs_list_head_t *new_node)
{
    __hs_list_add(head_node, head_node->next, new_node);
}

/**
 * @brief 将新节点插入到链表的尾部
 *
 * @param[in,out] head_node: 链表头节点
 * @param[in,out] new_node : 待插入的新节点
 *
 */
static inline void hs_list_add_tail(hs_list_head_t *head_node, hs_list_head_t *new_node)
{
    __hs_list_add(head_node->prev, head_node, new_node);
}

/**
 * @brief 删除两个已知的连续节点之间的节点
 *
 * @note 仅限内部使用
 *
 * @param[in,out] prev_node: 已知的前一个节点
 * @param[in,out] next_node: 已知的后一个节点
 */
static inline void __hs_list_delete(hs_list_head_t *prev_node, hs_list_head_t *next_node)
{
    next_node->prev = prev_node;
    prev_node->next = next_node;
}

/**
 * @brief 删除指定节点
 *
 * @param[in,out] entry_node: 待删除的节点
 */
static inline void hs_list_delete(hs_list_head_t *entry_node)
{
    __hs_list_delete(entry_node->prev, entry_node->next);
    entry_node->next = LIST_POISON1;
    entry_node->prev = LIST_POISON2;
}

/**
 * @brief 判断链表是否为空
 *
 * @param[in] head_node: 链表头节点
 *
 * @return 0: 链表非空
 * @return 1: 链表为空
 */
static inline bool hs_list_is_empty(const hs_list_head_t *head_node)
{
    return ((head_node->next == head_node) && (head_node->prev == head_node));
}

/**
 * @brief 根据成员变量 member 的地址获取 type(结构体) 的起始地址
 *
 * @param[in] ptr   : 指向成员变量 member 的指针(类型为 hs_list_head_t *)
 * @param[in] type  : 结构体类型
 * @param[in] member: 结构体中的成员变量名(hs_list_head_t 类型的变量名)
 */
#define hs_list_entry(ptr, type, member) container_of(ptr, type, member)

/**
 * @brief 从链表中获取第一个元素
 *
 * @param[in] ptr   : 指向链表头节点的指针(类型为 hs_list_head_t *)
 * @param[in] type  : 结构体类型
 * @param[in] member: 结构体中的成员变量名(hs_list_head_t 类型的变量名)
 */
#define hs_list_first_entry(ptr, type, member) hs_list_entry((ptr)->next, type, member)

/**
 * @brief 获取链表中的下一个元素
 *
 * @param[in] pos   : 当前节点
 * @param[in] member: 结构体中的成员变量名(hs_list_head_t 类型的变量名)
 */
#define hs_list_next_entry(pos, member) hs_list_entry((pos)->member.next, typeof(*(pos)), member)

/**
 * @brief 遍历链表
 *
 * @param[out] pos : 遍历得到的链表节点(类型为 hs_list_head_t *)
 * @param[in]  head: 链表头节点(类型为 hs_list_head_t *)
 */
#define hs_list_for_each(pos, head) for (pos = (head)->next; pos != (head); pos = pos->next)

/**
 * @brief 遍历给定类型的链表
 *
 * @note 调用者需要保证链表非空
 *
 * @param[out] pos   : 遍历得到的链表节点(类型是用户层定义的结构体指针)
 * @param[in]  head  : 链表头节点(类型为 hs_list_head_t *)
 * @param[in]  member: 结构体中的成员变量名(hs_list_head_t 类型的变量名)
 */
#define hs_list_for_each_entry(pos, head, member)                                       \
    for (pos = hs_list_first_entry(head, typeof(*pos), member); &pos->member != (head); \
         pos = hs_list_next_entry(pos, member))

/**
 * @brief 遍历给定类型的链表，以防删除链表项
 *
 * @note 调用者需要保证链表非空
 *
 * @param[out] pos   : 遍历得到的链表节点(类型是用户层定义的结构体指针)
 * @param[in]  tmp   : 临时变量(类型是用户层定义的结构体指针)
 * @param[in]  head  : 链表头节点(类型为 hs_list_head_t *)
 * @param[in]  member: 结构体中的成员变量名(hs_list_head_t 类型的变量名)
 */
#define hs_list_for_each_entry_safe(pos, tmp, head, member)                                            \
    for (pos = hs_list_first_entry(head, typeof(*pos), member), tmp = hs_list_next_entry(pos, member); \
         &pos->member != (head); pos = tmp, tmp = hs_list_next_entry(tmp, member))

/**
 * @brief 替换节点
 *
 * @note 未断开 old 的前驱和后继
 *
 * @param[in,out] old_node: 待替换的节点
 * @param[in,out] new_node: 待插入的节点
 */
static inline void hs_list_replace(hs_list_head_t *old_node, hs_list_head_t *new_node)
{
    new_node->next = old_node->next;
    new_node->next->prev = new_node;
    new_node->prev = old_node->prev;
    new_node->prev->next = new_node;
}

/**
 * @brief 替换节点
 *
 * @note 断开 old 的前驱和后继
 *
 * @param[in,out] old_node: 待替换的节点
 * @param[in,out] new_node: 待插入的节点
 */
static inline void hs_list_replace_init(hs_list_head_t *old_node, hs_list_head_t *new_node)
{
    hs_list_replace(old_node, new_node);
    hs_list_init_head(old_node);
}

#ifdef __cplusplus
}
#endif

#endif // __HS_LIST_H
