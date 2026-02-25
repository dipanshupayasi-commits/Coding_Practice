#include <stdio.h> 
#include <string.h> 

int main()
{
#if 0
    char str[] = "name number";
    static int i = 0;
    // Returns first token  
    char *token = strtok(str, " ");

    // Keep printing tokens while one of the 
    // delimiters present in str[]. 
    while (token != NULL)
    {
        printf("%d. %s\n", i++, token);
        token = strtok(NULL, "-");
        printf("%d %s\n",i++,  token);
    }
#endif

    printf("hello world\n");

    return 0;
}