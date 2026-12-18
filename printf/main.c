#include <stdio.h>
#include "ft_printf.h"

int main()
{
    ft_printf("%c\n", 'o');
    printf("%c\n", 'o');
    ft_printf("%s\n", "hello world");
    printf("%s\n", "hello world");
    ft_printf("%i\n", 7);
    printf("%i\n", 7);
    ft_printf("%x\n", 168);
    printf("%x\n", 168);
    ft_printf("%X\n", 168);
    printf("%X\n", 168);
    ft_printf("%p\n", NULL);
    printf("%p\n", NULL);
    ft_printf("Hello %a world");
}