//int end;
//int tmp = a[end + 1];		//将end后的位置先行保存起来
//while (end >= 0)
//{
//	if (tmp < a[end])
//	{
//		a[end + 1] = a[end];		//比待插值来得大的均往后移动
//		end--;		//end前移
//	}
//	else
//	{
//		break;		//若是发现有相同的或者小于带插值的元素，则停下，跳出循环
//	}
//}
//a[end + 1] = tmp;		//将end + 1的位置放入保存的tmp值


#include <stdio.h>

// 直接插入排序
void InsertSort(int* a, int n) {
    // 将[1, n-1]位置的值依次插入到前面的有序区间
    for (int i = 0; i < n - 1; i++) {
        // [0, end]有序，将end+1位置的值插入[0, end]，保持有序
        int end = i;
        int tmp = a[end + 1];

        while (end >= 0) {
            if (tmp < a[end]) {
                // 依次往后挪动
                a[end + 1] = a[end];
                --end;
            }
            else {
                // 挪动结束，跳出循环
                break;
            }
        }
        a[end + 1] = tmp;
    }
}

// 打印数组
void PrintArray(int* a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

// 测试函数
void TestInsertSort() {
    int a[] = { 2, 4, 1, 7, 8, 3, 9, 2 };
    int n = sizeof(a) / sizeof(a[0]);

    InsertSort(a, n);
    PrintArray(a, n);
}

// 主函数入口
int main() {
    TestInsertSort();
    return 0;
}