#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>

// 给你单链表的头结点 head ，请你找出并返回链表的中间结点。
// 示例1：
// 输入：head = [1,2,3,4,5]
// 输出：[3, 4, 5]
// 解释：链表只有一个中间结点，值为 3
// 
// 示例2：
// 输入：head = [1,2,3,4,5,6]
// 输出：[4, 5, 6]
// 解释：该链表有两个中间结点，值分别为 3 和 4 ，返回第二个结点。
// 

struct ListNode* middleNode(struct ListNode* head) {
    // 使用一个快指针 fast，一个慢指针 slow，均指向第一个有效结点，slow 一次走一步，fast 一次走两步
    // 当 fast 走到尾时，slow 就走到中间结点了
    struct ListNode* slow = head, * fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}