#define _CRT_SECURE_NO_WARNINGS


struct ListNode *getIntersectionNode (struct ListNode* headA, struct ListNode* headB)
{
	struct ListNode *curA = headA, * curB = headB;

	// 分别找到尾结点，并且计算出链表长度
	int lenA = 1, lenB = 1;
	while(curA->next) 
	{
		curA = curA->next;
		++lenA;
	}

	while (curB->next) {
		curB = curB->next;
		++lenB;
	}

	// 尾结点不相等就是不相交
	if (curA != curB) 
	{
		return NULL;
	}

	int gap = abs(lenA - lenB);

	// 这里比较出长的链表和短的链表就不用重复逻辑了
	// A长B短和B长A短需要写两份重复逻辑处理
	struct ListNode* longList = headA, * shortList = headB;

	if (lenB > lenA) 
	{
		longList = headB;
		shortList = headA;
	}

	// 长的先走差距gap步，再同时走，第一个相等就是交点
	while (gap--) 
	{
		longList = longList->next;
	}

	while (longList != shortList) 
	{
		longList = longList->next;
		shortList = shortList->next;
	}

	return shortList;
}