#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct TreeNode* createNode(int val)
{
    struct TreeNode *node = (struct TreeNode *)malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void preorder(struct TreeNode *root)
{
    if (!root) return;
    printf("%d ", root->val);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct TreeNode *root)
{
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->val);
    inorder(root->right);
}

void postorder(struct TreeNode *root)
{
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->val);
}

// struct TreeNode *queue[1000];
// int front = 0;
// int rear = 0;
// enqueue.  queue[rear++] = node;
// dequeue.  node = queue[front++];
// empty front == rear;

void levelorder(struct TreeNode *root)
{
    struct TreeNode *queue[1000];
    int front = 0;
    int rear = 0;
    queue[rear++] = root;
    while (front != rear) {
        struct TreeNode *node = queue[front++];
        printf("%d ", node->val);
        if (node->left) {queue[rear++] = node->left;};
        if (node->right) {queue[rear++] = node->right;};
    }
}

#define MAX(a, b) ((a > b) ? (a) : (b))
int tree_height_recursive(struct TreeNode *root)
{
    if (!root) return 0;
    return MAX(tree_height_recursive(root->left), tree_height_recursive(root->right)) + 1;
}

int tree_height_iterative(struct TreeNode *root)
{
    if (!root) return 0;
    struct TreeNode *queue[1000];
    int front = 0;
    int rear = 0;
    int depth = 0;
    queue[rear++] = root;
    while (front != rear) {
        int size = rear - front;
        while (size > 0) {
            struct TreeNode *node = queue[front++];
            if (node->left) {queue[rear++] = node->left;};
            if (node->right) {queue[rear++] = node->right;};
            size--;
        }
        depth++;
    }
    return depth;
}

int is_balanced(struct TreeNode *root)
{
    if (!root) return 1;
    int l_height = tree_height_iterative(root->left);
    int r_height = tree_height_iterative(root->right);
    if ((l_height - r_height > 1) || (r_height - l_height) > 1) {
        return 0;
    }
    return is_balanced(root->left) && is_balanced(root->right);
}

int is_bst(struct TreeNode *root)
{
    static int prev = INT_MIN;
    if (!root) return 1;
    if (!is_bst(root->left)) return 0;
    if (root->val <= prev) return 0;
    prev = root->val;
    return is_bst(root->right);
}

struct TreeNode* lca(struct TreeNode *root, struct TreeNode *p, struct TreeNode *q)
{
    if (!root || root == q || root == p) {
        return root;
    }
    struct TreeNode *l_son = lca(root->left, p, q);
    struct TreeNode *r_son = lca(root->right, p, q);

    if (l_son && r_son) {
        return root;
    }

    return l_son ? l_son : r_son;
}

struct TreeNode* bst_insert(struct TreeNode *root, int val)
{
    if (!root) {
        root = (struct TreeNode *)malloc(sizeof(struct TreeNode));
        root->val = val;
        root->left = NULL;
        root->right = NULL;
        return root;
    }
    if (val > root->val) {
        root->right = bst_insert(root->right, val);
    } else {
        root->left = bst_insert(root->left, val);
    }
    return root;
}
//还需要联系
struct TreeNode* bst_delete(struct TreeNode *root, int val)
{
    if (!root) return NULL;
    if (root->val == val) {
        if (!root->right && !root->left) {
            free(root);
            return NULL;
        }
        if (root->left && root->right) {
            struct TreeNode *min = root->right;
            while (min->left) min = min->left;
            root->val = min->val;
            root->right = bst_delete(root->right, min->val);
            return root;
        }
        if (root->left) {
            struct TreeNode *tmp = root;
            root = root->left;
            free(tmp);
            return root;
        }
        if (root->right) {
            struct TreeNode *tmp = root;
            root = root->right;
            free(tmp);
            return root;
        }
    } else if (val > root->val) {
        root->right = bst_delete(root->right, val);
    } else {
        root->left = bst_delete(root->left, val);
    }
    return root;
}

void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            swap(&arr[++i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort(int arr[], int low, int high)
{
    if (low < high) {
        int pivot = partition(arr, low, high);
        quick_sort(arr, low, pivot - 1);
        quick_sort(arr, pivot + 1, high);
    }
}

void merge(int arr[], int left, int mid, int right)
{
    int l_len = mid - left + 1; // 0(left) 1 2(mid) 3 4(right)
    int r_len = right - mid;
    int *l_arr = malloc(sizeof(int) * l_len);
    int *r_arr = malloc(sizeof(int) * r_len);
    for (int i = 0; i < l_len; i++) {
        l_arr[i] = arr[left + i];
    }
    for (int j = 0; j < r_len; j++) {
        r_arr[j] = arr[mid + j + 1];
    }
    int i = 0, j = 0;
    int k = left;  // 写回arr的位置
    while (i < l_len && j < r_len) {
        if (l_arr[i] <= r_arr[j]) arr[k++] = l_arr[i++];
        else arr[k++] = r_arr[j++];
    }
    // 剩余的直接补上
    while (i < l_len) arr[k++] = l_arr[i++];
    while (j < r_len) arr[k++] = r_arr[j++];
    free(l_arr);
    free(r_arr);
}

void merge_sort(int *arr, int left, int right)
{
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int main()
{
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    // 平衡树，期望 is_balanced=1，高度=3
    struct TreeNode *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    printf("preorder:   "); preorder(root);   printf("\n");
    printf("inorder:    "); inorder(root);    printf("\n");
    printf("postorder:  "); postorder(root);  printf("\n");
    printf("levelorder: "); levelorder(root); printf("\n");
    printf("height: %d (期望 3)\n", tree_height_recursive(root));
    printf("is_balanced: %d (期望 1)\n", is_balanced(root));

    //       1
    //      /
    //     2
    //    /
    //   3
    // 不平衡树，期望 is_balanced=0，高度=3
    struct TreeNode *unbalanced = createNode(1);
    unbalanced->left = createNode(2);
    unbalanced->left->left = createNode(3);

    printf("\nheight: %d (期望 3)\n", tree_height_recursive(unbalanced));
    printf("is_balanced: %d (期望 0)\n", is_balanced(unbalanced));

    //     4
    //    / \
    //   2   6
    //  / \ / \
    // 1  3 5  7
    // 合法BST，期望 is_bst=1
    struct TreeNode *bst = createNode(4);
    bst->left = createNode(2);
    bst->right = createNode(6);
    bst->left->left = createNode(1);
    bst->left->right = createNode(3);
    bst->right->left = createNode(5);
    bst->right->right = createNode(7);
    printf("\nis_bst: %d (期望 1)\n", is_bst(bst));

    //     5
    //    / \
    //   1   7
    //      / \
    //     4   8
    // 非法BST（4在5右子树但4<5），期望 is_bst=0
    struct TreeNode *not_bst = createNode(5);
    not_bst->left = createNode(1);
    not_bst->right = createNode(7);
    not_bst->right->left = createNode(4);
    not_bst->right->right = createNode(8);
    printf("is_bst: %d (期望 0)\n", is_bst(not_bst));

    //     4
    //    / \
    //   2   6
    //  / \ / \
    // 1  3 5  7
    // 插入 0，期望中序: 0 1 2 3 4 5 6 7
    struct TreeNode *bst2 = createNode(4);
    bst2->left = createNode(2);
    bst2->right = createNode(6);
    bst2->left->left = createNode(1);
    bst2->left->right = createNode(3);
    bst2->right->left = createNode(5);
    bst2->right->right = createNode(7);
    bst2 = bst_insert(bst2, 0);
    printf("\nbst_insert(0) 中序(期望 0 1 2 3 4 5 6 7): ");
    inorder(bst2); printf("\n");

    // 删除叶子节点 3，期望中序: 0 1 2 4 5 6 7
    bst2 = bst_delete(bst2, 3);
    printf("bst_delete(3) 中序(期望 0 1 2 4 5 6 7): ");
    inorder(bst2); printf("\n");

    // 删除有两个子节点的 2，期望中序: 0 1 4 5 6 7
    bst2 = bst_delete(bst2, 2);
    printf("bst_delete(2) 中序(期望 0 1 4 5 6 7): ");
    inorder(bst2); printf("\n");

    // 删除根节点 4，期望中序: 0 1 5 6 7
    bst2 = bst_delete(bst2, 4);
    printf("bst_delete(4) 中序(期望 0 1 5 6 7): ");
    inorder(bst2); printf("\n");

    // 快排测试
    int arr[] = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    int n = sizeof(arr) / sizeof(arr[0]);
    quick_sort(arr, 0, n - 1);
    printf("\nquick_sort(期望 1 2 3 4 5 6 7 8 9): ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    // 归并排序测试
    int arr2[] = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    merge_sort(arr2, 0, n - 1);
    printf("merge_sort(期望 1 2 3 4 5 6 7 8 9): ");
    for (int i = 0; i < n; i++) printf("%d ", arr2[i]);
    printf("\n");

    return 0;
}
