#define _CRT_SECURE_NO_WARNINGS
#include "List.h"

// ============================================================================
// List_extra.c —— 补齐 List.h 里声明、但 5-1~5-6 中没有实现的函数：
//   ListEmpty / ListPopFront / ListPopBack
//   （ListPushFront / ListPushBack 由 5-7 / 5-8 实现，本文件不再重复定义）
//
// 这样 Test_list.c 只要和 5-1~5-6 以及本文件一起编译，就不会再报“找不到符号”。
// 注意：本文件依赖 5-2 的 ListSize、5-4 的 ListInsert、5-5 的 ListDelete。
// ============================================================================

// 判空：哨兵头结点的 next 为空，说明没有任何有效结点
bool ListEmpty(LNode* L) {
	assert(L);
	return L->next == NULL;
}

// 头插：在“下标 0”处插入，即插到哨兵结点后面（O(1)）
// 【已停用】void ListPushFront(LNode* L, LDataType x) { —— 5-7 / 5-8 已经实现了它，这里再写一遍会重复定义
//	assert(L);
//	ListInsert(L, 0, x);
//}

// 尾插：在“下标 size”处插入，即接到最后一个结点后面（需要先求长度，O(n)）
// 【已停用】void ListPushBack(LNode* L, LDataType x) { —— 5-7 / 5-8 已经实现了它，这里再写一遍会重复定义
//	assert(L);
//	ListInsert(L, ListSize(L), x);
//}

// 头删：删除下标 0 的结点并返回它的值
LDataType ListPopFront(LNode* L) {
	assert(L);
	assert(!ListEmpty(L));   // 空表不能删
	return ListDelete(L, 0);
}

// 尾删：删除最后一个结点并返回它的值
LDataType ListPopBack(LNode* L) {
	assert(L);
	assert(!ListEmpty(L));
	return ListDelete(L, ListSize(L) - 1);
}