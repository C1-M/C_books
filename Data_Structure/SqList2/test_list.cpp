#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//#include <assert.h>
#include "List.h"

// ============================================================================
// test_list.cpp —— 链表测试代码（带头结点的单链表）
//
// 测试思路和顺序表一样，用“影子数组”对拍：
//   维护一个普通数组 model[] 作为标准答案，每做一步链表操作，
//   就遍历链表，把每个结点的 data 和 model[] 逐个比较。
//
// 覆盖接口：ListInit / ListEmpty / PushBack / PushFront / Insert / Delete /
//          PopFront / PopBack / GetElem / LocateElem / Size / Print / Destroy
//
// 编译/链接需要：List.h + 5-1~5-6 + List_extra.cpp + 本文件
// ============================================================================

#define MAXN 64

static int model[MAXN];
static int msize = 0;

// 遍历链表，和影子数组逐元素比对（不一致直接断言失败）
static void check(const char* tag, LNode* L) {
	assert(ListSize(L) == msize);
	LNode* cur = L->next;
	for (int i = 0; i < msize; ++i) {
		assert(cur != NULL);
		assert(cur->data == model[i]);
		cur = cur->next;
	}
	assert(cur == NULL);
	printf("[%-24s] ", tag);
	ListPrint(L);
}

static void model_insert(int pos, int v) {
	for (int i = msize; i > pos; --i) {
		model[i] = model[i - 1];
	}
	model[pos] = v;
	msize++;
}

static void model_delete(int pos) {
	for (int i = pos; i < msize - 1; ++i) {
		model[i] = model[i + 1];
	}
	msize--;
}

int main(void) {
	LNode* L = ListInit();
	assert(L != NULL);
	assert(L->next == NULL);
	assert(ListEmpty(L) == true);
	check("init", L);

	// 1) 尾插 1~10
	for (int v = 1; v <= 10; ++v) {
		ListPushBack(L, v);
		model[msize++] = v;
	}
	check("pushback 1..10", L);

	// 2) 头插 0、-1
	ListPushFront(L, 0);
	model_insert(0, 0);
	check("pushfront 0", L);

	ListPushFront(L, -1);
	model_insert(0, -1);
	check("pushfront -1", L);

	// 3) 中间插入：下标 5 处插入 100
	ListInsert(L, 5, 100);
	model_insert(5, 100);
	check("insert idx5=100", L);

	// 4) 删除下标 4，并核对返回值
	{
		int expect = model[4];
		int got = ListDelete(L, 4);
		assert(got == expect);
		model_delete(4);
	}
	check("delete idx4", L);

	// 5) 头删、尾删，核对返回值
	{
		int expect = model[0];
		int got = ListPopFront(L);
		assert(got == expect);
		model_delete(0);
	}
	check("popfront", L);

	{
		int expect = model[msize - 1];
		int got = ListPopBack(L);
		assert(got == expect);
		msize--;
	}
	check("popback", L);

	// 6) 边界：下标 0 插入、末尾插入
	ListInsert(L, 0, 77);
	model_insert(0, 77);
	check("insert idx0=77", L);

	ListInsert(L, msize, 88);
	model_insert(msize, 88);
	check("insert tail=88", L);

	// 7) 按下标查找
	{
		LNode* p = ListGetElem(L, 2);
		assert(p != NULL && p->data == model[2]);
	}
	// 越界下标应返回 NULL
	assert(ListGetElem(L, 999) == NULL);

	// 8) 按值查找
	{
		LNode* p = ListLocateElem(L, model[3]);
		assert(p != NULL && p->data == model[3]);
	}
	// 不存在的值应返回 NULL
	assert(ListLocateElem(L, 123456) == NULL);

	// 9) 判空 / 求长度
	assert(ListEmpty(L) == false);
	assert(ListSize(L) == msize);

	// 10) 清空，验证判空
	while (ListSize(L) > 0) {
		ListPopFront(L);
		msize--;
	}
	assert(ListEmpty(L) == true);
	check("after clear", L);

	// 11) 销毁（释放包括哨兵结点在内的全部结点）
	ListDestroy(L);

	printf("\n==================================\n");
	printf(" ALL LIST TESTS PASSED \n");
	printf("==================================\n");
	return 0;
}
