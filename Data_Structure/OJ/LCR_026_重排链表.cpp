#define _CRT_SECURE_NO_WARNINGS

void reorderList(struct ListNode* head)
{
	// 找中间结点
	struct ListNode* slow = head, * fast = head;
	while (fast && fast->next) {
		slow = slow->next;
		fast = fast->next->next;
	}

	// slow->next是后半段的头结点
	struct ListNode* cur = slow->next; slow->next = NULL;
	struct ListNode* newhead = NULL;
	while (cur)
	{
		// 保存当前结点cur的下一个结点
		struct ListNode* next = cur->next;

		// cur头插到新链表
		cur->next = newhead;

		// 更新新链表的头指针
		newhead = cur;

		// 继续取下一个结点
		cur = next;
	}

	// 把反转的后半段链表依次，插入到第一个链表中
	// cur1
	// 1->2->3 ...
	// curn
	// n->n-1->n-2...
	struct ListNode* cur1 = head;
	struct ListNode* curn = newhead;
	while (curn)
	{
		// 保存下一个
		struct ListNode* nextn = curn->next;

		// 插入
		curn->next = cur1->next;
		cur1->next = curn;

		// 迭代，分别指向各自的下一个
		cur1 = cur1->next->next;
		curn = nextn;
	}
}