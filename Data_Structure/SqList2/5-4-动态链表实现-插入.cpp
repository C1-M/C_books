#define _CRT_SECURE_NO_WARNINGS

#include "List.h"

// 在链表的第i个下标位置插入元素x
void
ListInsert(LNode* L, int i, LDataType x) {
	// 哨兵位头指针不为空
	assert(L);
	assert(i >= 0);
	// 找到下标为i-1的结点
	int j = -1;
	LNode* i_1Node = L;
	while (i_1Node != NULL && j < i - 1) {
		++j;
		i_1Node = i_1Node->next;
	}


	// 没有第i-1个结点，说明i非法
	assert(i_1Node != NULL);

	// 3. 插入新结点
	LNode* newNode = BuyListNode(x);
	// 注意这两句代码顺序不能交换，i_1Node指向第i-1结点，i_1Node->next
	// 指向第i个结点，如果先执行第二句，cur->next被修改了，就找不到第i个结点了。
	newNode->next = i_1Node->next;
	i_1Node->next = newNode;

}