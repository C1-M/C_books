#define _CRT_SECURE_NO_WARNINGS
#include "List.h"

// 删除链表中下标为i的结点，并用x带出结点的值
LDataType ListDelete(LNode* L, int i) {
	assert(i >= 0 );

	// 找到下标为i-1的结点
	int j = -1;
	LNode* i_1Node = L;
	while (i_1Node != NULL && j < i - 1 ) {
		++j;
		i_1Node = i_1Node->next;
	}

	// 如果i_1Node或者i_1Node->next为空，说明i非法
	assert(i_1Node != NULL && i_1Node->next != NULL);

	// 3.删除第i个结点
	// 保存第i个结点的地址
	LNode* iNode = i_1Node->next;
	// 第i-1个结点的next指向第i+1个结点
	i_1Node->next = iNode->next;
	LDataType x = iNode->data;
	free(iNode);
	return x;
}
