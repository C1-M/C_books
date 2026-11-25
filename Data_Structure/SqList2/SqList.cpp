#define _CRT_SECURE_NO_WARNINGS
#include "SqList.h"

// ============================================================================
// SqList.cpp —— 动态顺序表的完整实现（修正了 4-4 插入函数的越界问题）
// 约定：本文件里所有“下标 i”都是 0 基（从 0 开始），合法的插入位置是 0 ~ size。
// ============================================================================

// 初始化顺序表
void SqListInit(SqList* ps) {
	assert(ps);

	// 先把三个字段都归零，保证“即使申请失败，结构体也是干净可用的状态”
	ps->arr = NULL;
	ps->size = 0;
	ps->capacity = 0;

	// 向堆区申请 4 个元素的空间（先给个小容量，后面满了再扩容）
	SqDataType* tmp = (SqDataType*)malloc(sizeof(SqDataType) * 4);
	if (tmp == NULL) {
		// 申请失败：打印提示并返回，此时 size==0、capacity==0，后续插入会尝试重新扩容
		printf("SqListInit: 内存申请空间失败!!!\n");
		return;
	}
	ps->arr = tmp;
	ps->capacity = 4;
	// 用一句话概括：在堆上租了 4 个连续的“柜子”，把地址存进 arr，容量记 4、已用记 0。
}

// 销毁顺序表
void SqListDestroy(SqList* ps) {
	assert(ps);
	if (ps->arr) {
		free(ps->arr);   // 把当初 malloc/realloc 出来的那块内存还给系统
	}
	ps->arr = NULL;
	ps->size = 0;
	ps->capacity = 0;
	// 用一句话概括：释放堆内存并把结构体恢复成“空表”状态，防止悬空指针。
}

// 取下标 i 的元素
SqDataType GetElem(SqList* ps, int i) {
	assert(ps);
	assert(i >= 0 && i < ps->size);   // 下标必须落在 [0, size-1]
	return ps->arr[i];
}

// 按值查找：返回第一个等于 x 的下标，找不到返回 -1
int LocateElem(SqList* ps, SqDataType x) {
	assert(ps);
	for (int i = 0; i < ps->size; ++i) {
		if (ps->arr[i] == x) {
			return i;
		}
	}
	return -1;
}

// 在下标 i 处插入元素 x（i 合法范围 0 ~ size）
void SqListInsert(SqList* ps, int i, SqDataType x) {
	assert(ps);
	assert(i >= 0 && i <= ps->size);   // 注意可以等于 size，表示“插到末尾”

	// 1) 空间不够就扩容
	if (ps->size == ps->capacity) {
		int newCap = (ps->capacity == 0) ? 4 : ps->capacity * 2;
		// realloc 会在原内存后面尝试扩容；不行就搬到新地址，并把旧内容拷过去
		SqDataType* tmp = (SqDataType*)realloc(ps->arr, sizeof(SqDataType) * newCap);
		if (tmp == NULL) {
			printf("SqListInsert: 内存申请空间失败!!!\n");
			return;   // 扩容失败就放弃这次插入，保持原数据不变
		}
		ps->arr = tmp;
		ps->capacity = newCap;
	}

	// 2) 从后往前把 [i, size-1] 的元素整体后移一格，给 x 腾位置
	//    这里 j >= i（不是 4-4 里写的 j >= i-1），否则 i==0 时会读到 arr[-1] 越界
	for (int j = ps->size - 1; j >= i; --j) {
		ps->arr[j + 1] = ps->arr[j];
	}

	// 3) 把 x 放进腾出来的位置，元素总数加一
	ps->arr[i] = x;
	ps->size++;
	// 用一句话概括：先确保有位置，再把 i 及其后面的元素整体右移一格，最后把 x 填进 i。
}

// 删除下标 i 的元素并返回它的值
SqDataType SqListDelete(SqList* ps, int i) {
	assert(ps);
	assert(i >= 0 && i < ps->size);

	SqDataType x = ps->arr[i];   // 先记住被删的值，后面要返回
	// 把 i 后面的元素整体左移一格，覆盖掉被删的位置
	for (int j = i + 1; j < ps->size; ++j) {
		ps->arr[j - 1] = ps->arr[j];
	}
	ps->size--;
	return x;
}

// 打印
void SqListPrint(SqList* ps) {
	assert(ps);
	printf("size=%d capacity=%d : ", ps->size, ps->capacity);
	for (int i = 0; i < ps->size; ++i) {
		printf("%d ", ps->arr[i]);
	}
	printf("\n");
}

// 判空
bool EmptySqList(SqList* ps) {
	assert(ps);
	return ps->size == 0;
}

// 有效元素个数
int SqListSize(SqList* ps) {
	assert(ps);
	return ps->size;
}

// 尾插：等价于“在下标 size 处插入”
void SqListPushBack(SqList* ps, SqDataType x) {
	assert(ps);
	SqListInsert(ps, ps->size, x);
}

// 头插：等价于“在下标 0 处插入”
void SqListPushFront(SqList* ps, SqDataType x) {
	assert(ps);
	SqListInsert(ps, 0, x);
}

// 尾删：删掉最后一个元素（空表则什么都不做）
void SqListPopBack(SqList* ps) {
	assert(ps);
	if (ps->size > 0) {
		SqListDelete(ps, ps->size - 1);
	}
}

// 头删：删掉第一个元素（空表则什么都不做）
void SqListPopFront(SqList* ps) {
	assert(ps);
	if (ps->size > 0) {
		SqListDelete(ps, 0);
	}
}
