#define _CRT_SECURE_NO_WARNINGS
#include "text.h"

void StackInit(Stack* s) {
	assert(s);

	s->arr = (STDataType*)malloc(4 * sizeof(STDataType));
	if (NULL == s->arr) {
		printf("StackInit: 申请空间失败!!!\n");
		exit(-1);
	}

	// 初始化时，top = 0，表示top指向的是栈顶元素的下一个位置
	// 初始化时，top = -1，表示top指向的是栈顶元素
	// 两种方式都可以，选择哪一种后面的逻辑都对应调整即可
	s->top = 0;
	s->capacity = 4;

}

void StackDestroy(Stack* s) {
    assert(s);

    if (s->arr) {
        free(s->arr);
        s->arr = NULL;
        s->top = 0;
        s->capacity = 0;
    }
}

// x元素入栈(进栈)
void StackPush(Stack* s, STDataType x) {
    assert(s);

    // 满了
    if (s->top == s->capacity) {
        STDataType* tmp = (STDataType*)realloc(s->arr, sizeof(STDataType) * s->capacity * 2);
        if (tmp == NULL) {
            printf("StackPush: 扩容空间失败!!!\n");
            exit(-1);
        }
        s->arr = tmp;
        s->capacity *= 2;
    }

    s->arr[s->top] = x;
    s->top++;
}

// 将栈顶元素出栈，并用返回栈顶元素
STDataType StackPop(Stack* s) {
    assert(s);
    assert(!StackEmpty(s));

    STDataType topE = s->arr[s->top - 1];
    --s->top;
    return topE;
}

// 获取栈顶元素并返回
STDataType StackTop(Stack* s) {
    assert(s);
    assert(!StackEmpty(s));

    return s->arr[s->top - 1];
}

// 获取栈中有效元素个数
int StackSize(Stack* s) {
    assert(s);

    return s->top;
}

// 检测栈是否为空，如果是空返回真，否则返回假
bool StackEmpty(Stack* s) {
    assert(s);

    return s->top == 0;
}


int main() {
    Stack s;
    StackInit(&s);

    // 入栈，检测栈顶数据元素 和 栈中有效数据元素是否正确
    StackPush(&s, 1);
    StackPush(&s, 2);
    StackPush(&s, 3);
    StackPush(&s, 4);
    StackPush(&s, 5);
    //printf("栈中元素总数为：%d\n", StackSize(&s));
    printf("栈顶元素为：%d\n", StackTop(&s));

    // 出栈
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));

    // 断言报错
    //printf("出栈：栈顶元素为：%d\n", StackPop(&s));
    //printf("栈顶元素为：%d\n", StackTop(&s));

    StackPush(&s, 6);
    StackPush(&s, 7);

    // 出栈
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));
    printf("出栈：栈顶元素为：%d\n", StackPop(&s));

    StackDestroy(&s);

    return 0;
}
