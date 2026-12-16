#include <stdio.h>      /* system header: kept as is */
#include <local.h>      /* exists here: expanded */
#include "local.h"

int main(void)
{
    printf("%d\n", from_local);
    return 0;
}
