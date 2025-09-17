#include <stdio.h>
#include <string.h>

char *my_strcpy(char *dest, const char *src) {
    int i = 0;

    if (!dest || !src) {
        return NULL;
    }

    while (*(src + i) != '\0') {
        *(dest + i) = *(src + i);
        i++;
    }
    *(dest + i) = '\0';  // 复制终止字符
    return dest;
}

int my_memcmp(const void *s1, const void *s2, size_t n) {
    if (n == 0 || (!s1 && !s2) ) {
        return 0;
    }

    const unsigned char *p1 = (const unsigned char*)s1;
    const unsigned char *p2 = (const unsigned char*)s2;
    while (n--) {
        if (*p1 != *p2) {
            return *p1 - *p2;
        }
        p1++;
        p2++;
    }
    return 0;
}

void *my_memmove(void *dest, const void *src, size_t n) {
    if (!dest || !src) {
        return NULL;
    }

    void *ret = dest;
    if (dest <= src || ((char*)src + n) <= (char*)dest) {
        while(n--) {
            *(char*)dest = *(char*)src;
            dest = (char*)dest + 1;
            src = (char*)src + 1;
        }
    } else {
        dest = (char *)dest + n - 1;  
        src = (char *)src + n - 1;  
        while (n--) {  
            *(char *)dest = *(char *)src;  
            dest = (char *)dest - 1;  
            src = (char *)src - 1;  
        }
    }
    return ret;
}

void *my_memcpy(void *dest, const void *src, size_t n) {
    if (!dest || !src) {
        return NULL;
    }

    void *ret = dest;
    while(n--) {
        *(char*)dest++ = *(char*)src++;
    }
    return ret;
}

// 测试辅助函数
void print_separator(const char* test_name) {
    printf("\n=== %s 测试 ===\n", test_name);
}

void test_strcpy() {
    print_separator("strcpy");
    
    char dest1[20] = {0};
    char dest2[20] = {0};
    char dest3[20] = {0};
    char dest4[5] = {0};
    
    // 测试1: 正常字符串复制
    printf("测试1 - 正常字符串复制:\n");
    printf("源字符串: \"Hello\"\n");
    printf("复制后: \"%s\"\n", my_strcpy(dest1, "Hello"));
    
    // 测试2: 空字符串复制
    printf("测试2 - 空字符串复制:\n");
    printf("源字符串: \"\"\n");
    printf("复制后: \"%s\"\n", my_strcpy(dest2, ""));
    
    // 测试3: 包含特殊字符的字符串
    printf("测试3 - 特殊字符:\n");
    printf("源字符串: \"C\\n\\t程序\"\n");
    printf("复制后: \"%s\"\n", my_strcpy(dest3, "C\\n\\t程序"));
    
    // 测试4: 短目标缓冲区（可能不安全，仅演示）
    printf("测试4 - 短字符串:\n");
    printf("源字符串: \"Hi\"\n");
    printf("复制后: \"%s\"\n", my_strcpy(dest4, "Hi"));
    
    // 测试5: NULL指针测试
    printf("测试5 - NULL指针测试:\n");
    char *result = my_strcpy(NULL, "test");
    printf("my_strcpy(NULL, \"test\"): %s\n", result == NULL ? "NULL (正确)" : "非NULL (错误)");
}

void test_memcmp() {
    print_separator("memcmp");
    
    char arr1[] = "abcdef";
    char arr2[] = "abcdef"; 
    char arr3[] = "abcdeg";
    char arr4[] = "abcde";
    int nums1[] = {1, 2, 3, 4};
    int nums2[] = {1, 2, 3, 4};
    int nums3[] = {1, 2, 3, 5};
    
    // 测试1: 相同内容比较
    printf("测试1 - 相同字符串:\n");
    printf("比较 \"%s\" 和 \"%s\" (6字节): %d\n", arr1, arr2, my_memcmp(arr1, arr2, 6));
    
    // 测试2: 不同内容比较  
    printf("测试2 - 不同字符串:\n");
    printf("比较 \"%s\" 和 \"%s\" (6字节): %d\n", arr1, arr3, my_memcmp(arr1, arr3, 6));
    
    // 测试3: 部分比较
    printf("测试3 - 部分比较:\n");
    printf("比较 \"%s\" 和 \"%s\" (5字节): %d\n", arr1, arr3, my_memcmp(arr1, arr3, 5));
    
    // 测试4: 长度为0的比较
    printf("测试4 - 长度为0:\n");
    printf("比较 \"%s\" 和 \"%s\" (0字节): %d\n", arr1, arr3, my_memcmp(arr1, arr3, 0));
    
    // 测试5: 整数数组比较
    printf("测试5 - 整数数组比较:\n");
    printf("相同数组: %d\n", my_memcmp(nums1, nums2, sizeof(nums1)));
    printf("不同数组: %d\n", my_memcmp(nums1, nums3, sizeof(nums1)));
}

void test_memcpy() {
    print_separator("memcpy");
    
    char src[] = "Hello World";
    char dest1[20] = {0};
    char dest2[20] = {0};
    int src_nums[] = {10, 20, 30, 40, 50};
    int dest_nums[5] = {0};
    
    // 测试1: 字符串复制
    printf("测试1 - 字符串复制:\n");
    printf("源: \"%s\"\n", src);
    my_memcpy(dest1, src, strlen(src) + 1);  // +1 for null terminator
    printf("目标: \"%s\"\n", dest1);
    
    // 测试2: 部分复制
    printf("测试2 - 部分复制:\n");
    my_memcpy(dest2, src, 5);
    dest2[5] = '\0';  // 手动添加终止符
    printf("复制前5个字符: \"%s\"\n", dest2);
    
    // 测试3: 整数数组复制
    printf("测试3 - 整数数组复制:\n");
    printf("源数组: ");
    for(int i = 0; i < 5; i++) printf("%d ", src_nums[i]);
    printf("\\n");
    
    my_memcpy(dest_nums, src_nums, sizeof(src_nums));
    printf("目标数组: ");
    for(int i = 0; i < 5; i++) printf("%d ", dest_nums[i]);
    printf("\\n");
    
    // 测试4: 零字节复制
    printf("测试4 - 零字节复制:\n");
    char test[] = "original";
    char *result = (char*)my_memcpy(test, "changed", 0);
    printf("复制0字节后: \"%s\" (应该不变)\\n", test);
}

void test_memmove() {
    print_separator("memmove");
    
    char str1[] = "Hello World";
    char str2[] = "abcdefghijk";
    char str3[] = "1234567890";
    char non_overlap[20] = "source string";
    
    // 测试1: 向右重叠移动
    printf("测试1 - 向右重叠移动:\n");
    printf("移动前: \"%s\"\n", str1);
    my_memmove(str1 + 2, str1, 5);  // "Hello" -> 移动到位置2
    printf("移动后: \"%s\"\n", str1);
    
    // 测试2: 向左重叠移动  
    printf("测试2 - 向左重叠移动:\n");
    printf("移动前: \"%s\"\n", str2);
    my_memmove(str2, str2 + 3, 5);  // "defgh" -> 移动到开头
    printf("移动后: \"%s\"\n", str2);
    
    // 测试3: 非重叠移动
    printf("测试3 - 非重叠移动:\n");
    char dest[20] = {0};
    printf("源: \"%s\"\n", non_overlap);
    my_memmove(dest, non_overlap, 6);
    dest[6] = '\0';
    printf("目标: \"%s\"\n", dest);
    
    // 测试4: 完全相同位置
    printf("测试4 - 相同位置移动:\n");
    printf("移动前: \"%s\"\n", str3);
    my_memmove(str3, str3, 5);  // 移动到自己
    printf("移动后: \"%s\"\n", str3);
}

int main() {
    printf("===============================\n");
    printf("      C 内存函数测试套件\n");
    printf("===============================\n");
    
    test_strcpy();
    test_memcmp(); 
    test_memcpy();
    test_memmove();
    
    printf("\\n===============================\n");
    printf("         所有测试完成\n");
    printf("===============================\n");
    
    return 0;
}

