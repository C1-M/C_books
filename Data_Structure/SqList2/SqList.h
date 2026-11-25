#define _CRT_SECURE_NO_WARNINGS
#pragma once

// ============================================================================
// SqList.h —— 动态顺序表的接口声明（可直接编译使用版）
// 说明：内容和 4-1 的接口保持一致，只是换了一个简洁的文件名，方便 #include。
//       为了让 C 和 C++ 混编时不报“找不到符号”，外面包了一层 extern "C"。
// ============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>


// typedef 是为了方便替换元素类型：以后想存 char，只改这一行即可
typedef int SqDataType;

// 动态顺序表的结构体
typedef struct {
	SqDataType* arr;   // 指向堆上那块“连续柜子”的首地址
	int size;          // 当前已经放了多少个元素（有效元素个数）
	int capacity;      // 这块空间一共能放多少个元素（总容量）
} SqList;

void SqListInit(SqList* ps);                        // 初始化
void SqListDestroy(SqList* ps);                     // 销毁
SqDataType GetElem(SqList* ps, int i);              // 取下标 i 的元素
int LocateElem(SqList* ps, SqDataType x);           // 按值查找，返回下标或 -1
void SqListInsert(SqList* ps, int i, SqDataType x); // 在下标 i 处插入
SqDataType SqListDelete(SqList* ps, int i);         // 删除下标 i 的元素并返回
void SqListPrint(SqList* ps);                       // 打印
bool EmptySqList(SqList* ps);                       // 判空
int SqListSize(SqList* ps);                         // 有效元素个数

// 头插 / 尾插 / 头删 / 尾删（内部复用 Insert 和 Delete）
void SqListPushBack(SqList* ps, SqDataType x);
void SqListPushFront(SqList* ps, SqDataType x);
void SqListPopBack(SqList* ps);
void SqListPopFront(SqList* ps);


