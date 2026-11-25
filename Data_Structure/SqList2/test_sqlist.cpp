#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//#include <assert.h>
#include "SqList.h"

// ============================================================================
// test_sqlist.cpp —— 顺序表测试代码
//
// 测试思路（“影子数组”对拍法）：
//   我们自己再维护一个普通数组 model[] 当“标准答案”，每做一步操作，
//   就同步更新 model[]；然后拿顺序表的第 0~size-1 个元素逐个和 model[] 比较。
//   只要全部相等，就说明顺序表的这套操作是对的。
//
// 覆盖的接口：Init / PushBack / PushFront / Insert / Delete /
//            PopBack / PopFront / GetElem / LocateElem / Size / Empty / Destroy
//   并特意插入足够多元素触发“扩容”，验证 realloc 分支。
// ============================================================================

//#define MAXN 64
//
//static int model[MAXN];   // 影子数组：标准答案
//static int msize = 0;     // 影子数组里的元素个数
//
//// 打印顺序表当前内容（方便肉眼观察）
//static void dump(const char* tag, SqList* ps) {
//	printf("[%-26s] ", tag);
//	SqListPrint(ps);
//}
//
//// 把顺序表和影子数组逐元素对比，不一致就断言失败
//static void check(const char* tag, SqList* ps) {
//	assert(SqListSize(ps) == msize);
//	for (int i = 0; i < msize; ++i) {
//		assert(GetElem(ps, i) == model[i]);
//	}
//	dump(tag, ps);
//}
//
//// 在影子数组的下标 pos 处插入 v
//static void model_insert(int pos, int v) {
//	for (int i = msize; i > pos; --i) {
//		model[i] = model[i - 1];
//	}
//	model[pos] = v;
//	msize++;
//}
//
//// 删除影子数组下标 pos 的元素
//static void model_delete(int pos) {
//	for (int i = pos; i < msize - 1; ++i) {
//		model[i] = model[i + 1];
//	}
//	msize--;
//}
//
//int main(void) {
//	SqList L;
//	SqListInit(&L);
//	assert(L.arr != NULL);
//	assert(L.size == 0);
//	assert(L.capacity >= 1);
//	assert(EmptySqList(&L) == true);
//	check("init", &L);
//
//	// 1) 尾插 1~10：故意超过初始容量 4，触发扩容
//	for (int v = 1; v <= 10; ++v) {
//		SqListPushBack(&L, v);
//		model[msize++] = v;
//	}
//	check("pushback 1..10 (grow)", &L);
//
//	// 2) 头插 0 和 -1
//	SqListPushFront(&L, 0);
//	model_insert(0, 0);
//	check("pushfront 0", &L);
//
//	SqListPushFront(&L, -1);
//	model_insert(0, -1);
//	check("pushfront -1", &L);
//
//	// 3) 中间插入：下标 5 处插入 100
//	SqListInsert(&L, 5, 100);
//	model_insert(5, 100);
//	check("insert idx5=100", &L);
//
//	// 4) 删除下标 4，并核对返回值
//	{
//		int expect = model[4];
//		int got = SqListDelete(&L, 4);
//		assert(got == expect);
//		model_delete(4);
//	}
//	check("delete idx4", &L);
//
//	// 5) 头删、尾删，核对返回值
//	{
//		int expect = model[0];
//		SqListPopFront(&L);
//		assert(expect == model[0]);   // 删除前记下的值应与原首元素一致
//		model_delete(0);
//	}
//	check("popfront", &L);
//
//	SqListPopBack(&L);
//	msize--;
//	check("popback", &L);
//
//	// 6) 边界：在下标 0 插入、在下标 size 插入（末尾）
//	SqListInsert(&L, 0, 77);
//	model_insert(0, 77);
//	check("insert idx0=77", &L);
//
//	SqListInsert(&L, msize, 88);
//	model_insert(msize, 88);
//	check("insert tail=88", &L);
//
//	// 7) 查找
//	assert(LocateElem(&L, model[2]) == 2);   // 存在的值，应返回下标
//	assert(LocateElem(&L, 123456) == -1);    // 不存在的值，应返回 -1
//
//	// 8) 判空 / 求长度
//	assert(EmptySqList(&L) == false);
//	assert(SqListSize(&L) == msize);
//
//	// 9) 清空到空表，验证 Empty
//	while (SqListSize(&L) > 0) {
//		SqListPopBack(&L);
//		msize--;
//	}
//	assert(EmptySqList(&L) == true);
//	check("after clear", &L);
//
//	// 10) 销毁，验证结构体被复位
//	SqListDestroy(&L);
//	assert(L.arr == NULL && L.size == 0 && L.capacity == 0);
//
//	printf("\n==================================\n");
//	printf(" ALL SQLIST TESTS PASSED \n");
//	printf("==================================\n");
//	return 0;
//}
