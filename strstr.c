#include <stdio.h>

char * my_strstr(char *s1, char *s2)
{
    int i = 0, j = 0, k = 0;

    if (s1 == NULL || s2 == NULL)
    {
        return NULL;
    }

    for (i = 0; s1[i]; i++)
    {
        if (s1[i] == s2[0])
        {
            for (j = 1; s2[j]; j++)
            {
                if (s1[i+j] != s2[j])
                {
                    break;
                }
            }
            if (s2[j] == NULL)
            {
                return s1+i;
            }
        }
        
    }
    return NULL;
}


int main()
{
    char *s1 = "my name is Dipanshu", *s2 = "Dip";

    char *p = my_strstr(s1, s2);

    if (p != NULL)
        printf("%s present in %s at %s\n", s2, s1, p);
    else
        printf("String not found");

    return 1;
}
