#include "common.h"

void EnterCriticalSection(void)
{
    asm volatile("li $a0, 1\n\tsyscall");
}
