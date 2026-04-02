#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 912. sort an array
// 函数签名:
// void sortArray(int* nums, int numsSize);
//
// 示例:
// 输入: [5,2,3,1]
// 输出: [1,2,3,5]

// TODO: 在这里实现

void swap(int *a, int *b);

void bubble_sort(int nums[], int numsSize)
{
    for (int i = 0; i < numsSize - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < numsSize - i - 1; j++) {
            if (nums[j] > nums[j + 1]) {
                swap(&nums[j], &nums[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    } 
}

void merge(int nums[], int left, int mid, int right)
{
    int l_len = mid - left + 1;
    int r_len = right - mid;

    int *l_arr = malloc(sizeof(int) * l_len);
    int *r_arr = malloc(sizeof(int) * r_len);

    for (int i = 0; i < l_len; i++) {
        l_arr[i] = nums[left + i];
    }
    for (int i = 0; i < r_len; i++) {
        r_arr[i] = nums[mid + i + 1];
    }

    int i = 0, j = 0, k = left; // 错误 k != 0
    while (i < l_len && j < r_len) {
        if (l_arr[i] < r_arr[j]) {
            nums[k++] = l_arr[i++];
        } else {
            nums[k++] = r_arr[j++];
        }
    }

    while (i < l_len) {
        nums[k++] = l_arr[i++];
    }
    while (j < r_len) {
        nums[k++] = r_arr[j++];
    }
}


void merge_sort(int nums[], int left, int right)
{
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(nums, left, mid); // error mid - 1 -> mid
        merge_sort(nums, mid + 1, right);
        merge(nums, left, mid, right);
    }
}


void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int partition(int nums[], int low, int high)
{
    int pivot = nums[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (nums[j] < pivot) {
            swap(&nums[++i], &nums[j]);
        }
    }
    swap(&nums[i + 1], &nums[high]);
    return i + 1;
}

void quick_sort(int nums[], int low, int high)
{
    if (low < high) {
        int pivot = partition(nums, low, high);
        quick_sort(nums, low, pivot - 1);
        quick_sort(nums, pivot + 1, high);
    }
}

void sortArray(int *nums, int numsSize)
{
    quick_sort(nums, 0, numsSize - 1);
}

void print(int *a, int n) { for(int i=0;i<n;i++) printf("%d ",a[i]); printf("\n"); }

int main() {
    printf("=== quick_sort ===\n");
    int a[] = {5,2,3,1};
    sortArray(a, 4); printf("期望 1 2 3 5: "); print(a, 4);

    int b[] = {5,1,1,2,0,0};
    sortArray(b, 6); printf("期望 0 0 1 1 2 5: "); print(b, 6);

    int c[] = {-4,-1,0,3,10};
    sortArray(c, 5); printf("期望 -4 -1 0 3 10: "); print(c, 5);

    int d[] = {1};
    sortArray(d, 1); printf("期望 1: "); print(d, 1);

    printf("=== merge_sort ===\n");
    int e[] = {5,2,3,1};
    merge_sort(e, 0, 3); printf("期望 1 2 3 5: "); print(e, 4);

    int f[] = {5,1,1,2,0,0};
    merge_sort(f, 0, 5); printf("期望 0 0 1 1 2 5: "); print(f, 6);

    int g[] = {-4,-1,0,3,10};
    merge_sort(g, 0, 4); printf("期望 -4 -1 0 3 10: "); print(g, 5);

    int h[] = {1};
    merge_sort(h, 0, 0); printf("期望 1: "); print(h, 1);

    printf("=== bubble_sort ===\n");
    int i[] = {5,2,3,1};
    bubble_sort(i, 4); printf("期望 1 2 3 5: "); print(i, 4);

    int k[] = {5,1,1,2,0,0};
    bubble_sort(k, 6); printf("期望 0 0 1 1 2 5: "); print(k, 6);

    int l[] = {1};
    bubble_sort(l, 1); printf("期望 1: "); print(l, 1);
    return 0;
}
