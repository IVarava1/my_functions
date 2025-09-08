#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int my_puts( const char* str );
const char* my_strchr( const char* str, int c );
int my_strlen( const char* str );
char* my_strcpy( char * dest, const char * srcptr );
char* my_strncpy( char * dest, const char * srcptr, size_t num );
char* my_strcat( char * dest, const char * src );
char* my_strncat( char * dest, const char * src, size_t n );
int my_atoi( const char * str );
char*my_fgets( char *str, int n, FILE *ptrFile );
char* my_strdup( const char *str );
int my_getdelim(char **lineptr, size_t *num, int delim, FILE* ptrFile);

int main(){
    int num = 8;

    my_puts("HELLO!");
    printf("____________________________________\n");
    printf("%d\n", my_strchr("abcde", 'a'));
    printf("%d\n", my_strchr("abcde", 'c'));
    printf("%d\n", my_strchr("abcde", 's'));
    printf("____________________________________\n");
    printf("%d\n", my_strlen("abcde"));
    printf("____________________________________\n");
    char str[100] = { 0 };
    my_strcpy(str, "ABCDEFGHIJK");
    my_puts(str);
    printf("____________________________________\n");
    char str1[100] = { 0 };
    my_strncpy(str1, "ABCDEFGHIJK", num );
    my_puts(str1);
    printf("____________________________________\n");
    char str2[100] = { 0 };
    my_strcpy( str2, "ABCDE+" );
    my_strcat( str2, "FGHIJK" );
    my_puts(str2);
    printf("____________________________________\n");
    char str3[100] = { 0 };
    my_strcpy( str3, "ABCDE+" );
    my_strncat( str3, "FGHIJK", num );
    my_puts(str3);
    free(str3);
    printf("____________________________________\n");
    printf("%d\n", atoi("2033"));
    printf("____________________________________\n");
    FILE * ptrFile = fopen("file.txt" , "r");
    char str4[100] = { 0 };
    if (ptrFile == NULL)
        printf("File opening error!");
    else
    {
     if (my_fgets(str4, 100, ptrFile) != NULL )
       my_puts(str4);
    }
    fclose (ptrFile);
    printf("____________________________________\n");
    char* dup = NULL;
    dup = my_strdup( "THIS IS COPY STR!" );
    my_puts(dup);
    printf("____________________________________\n");
    char* str5 = "";
    size_t num1 = 5;
    char** lineptr = &str5;
    int delim = '*';
    my_getdelim(lineptr, &num1, delim, stdin);
    my_puts(*lineptr);
}


int my_puts( const char* str ){

    assert(str);

    while(*str != '\0')
        putchar(*(str++));

    putchar('\n');

}

const char * my_strchr( const char* str, int c ){

    assert(str);

    while ((*str != '\0') && (*str != c))
        str++;

    if (*str == c)
        return str;

    else
        return NULL;
}

int my_strlen( const char* str ){

    assert(str);

    const char* str_begin = str;

    while (*(str++) != '\0');

    return str - str_begin - 1;
}

char * my_strcpy( char * dest, const char * srcptr ){

    assert(dest);
    assert(srcptr);

    while ((*dest++ = *srcptr++) != '\0');

    return dest;
}

char * my_strncpy( char * dest, const char * srcptr, size_t num ){

    assert(dest);
    assert(srcptr);

    int i = 0;

    while ((*dest++ = *srcptr++) != '\0' && i++ < num );

    return dest;
}

char * my_strcat( char * dest, const char * src ){

    assert(dest);
    assert(src);

    char* dest_begin = dest;

    while (*dest++ != '\0');

    dest--;

    while ((*dest ++ = *src ++) != '\0');

    return dest_begin;
}

char * my_strncat( char * dest, const char * src, size_t n ){

    assert(dest);
    assert(src);

    char* dest_begin = dest;
    const char* src_begin = src;
    int ld = my_strlen(dest);

    while (*dest++ != '\0');

    dest--;

    while (((*dest ++ = *src ++) != '\0') && (src - src_begin + ld < n));

    return dest_begin;
}

int my_atoi( const char * str ){

    assert(str);

    int sign = 1, num = 0;

    if(*str == '-' || *str == '+'){
        if (*str++ == '-')
            sign = -1;
        else
            sign = 1;
    }

    while (*str != '\0')
        num = num * 10 + *str++ - '0';

    return num * sign;
}

char * my_fgets( char *str, int n, FILE *ptrFile ){

    assert(str);
    assert(ptrFile);

    while (--n > 0 && (*str++ = getc(ptrFile)) != EOF)
        if (*str == '\n')
            break;

    if(*str == EOF)
        return NULL;

    else{
        *str = '\0';
        return str;
    }
}

char * my_strdup( const char *str ){

    assert(str);

    char *ptr = ( char* )calloc(my_strlen(str)+1, sizeof(char));

    if (ptr != NULL)
        my_strcpy(ptr, str);

    return ptr;
}

int my_getdelim(char **lineptr, size_t *num, int delim, FILE* ptrFile){

    assert(lineptr);
    assert(*lineptr);
    assert(num);
    assert(ptrFile);

    *lineptr = (char*)calloc(*num, sizeof(char));
    assert(*lineptr);

    int cnt = 0;
    char c = '%';

    while((c = getc(ptrFile)) != EOF && cnt < *num){

        if (cnt == *num - 1){
            *lineptr = (char*)realloc(*lineptr-cnt, *num + 100);

            assert(*lineptr);

            *lineptr += cnt;
            *num += 100;
        }

        *(*lineptr)++ = c;
        cnt++;

        if (c == '\n' || c == delim)
            break;
    }

    **lineptr = '\0';

    *lineptr = (char*)realloc(*lineptr-cnt, my_strlen(*lineptr-cnt) + 1);
    assert(*lineptr);

    *num = my_strlen(*lineptr) + 1;
    return *num;
}



