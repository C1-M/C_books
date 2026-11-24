#define _CRT_SECURE_NO_WARNINGS
#include "List.h"

void ListDestroy(LNode* L) {
	LNode* cur = L->next;
	while (cur) {
		LNode* next = cur->next;
		free(cur);
		cur = next;
	}
	free(L);
}