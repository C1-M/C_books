#define _CRT_SECURE_NO_WARNINGS
#include "text1.h"

// 示例：
//
// 输入： 1->2->3->4->5 和 k = 2
// 输出： 4

int kthToLast(struct ListNode* head, int k) {
	struct ListNode* t = head;
	while (k--) {
		t = t->next;
	}
	while (t) {
		t = t->next;
		head = head->next;
	}
	return head->val;

}