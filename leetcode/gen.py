import os

problems = {
    "round1": {
        "linked_list": [
            ("206", "reverse_linked_list",
             "struct ListNode* reverseList(struct ListNode* head);",
             "ListNode* reverseList(ListNode* head);",
             "// 输入: 1->2->3->4->5\n// 输出: 5->4->3->2->1"),
            ("21", "merge_two_sorted_lists",
             "struct ListNode* mergeTwoLists(struct ListNode* l1, struct ListNode* l2);",
             "ListNode* mergeTwoLists(ListNode* l1, ListNode* l2);",
             "// 输入: 1->2->4, 1->3->4\n// 输出: 1->1->2->3->4->4"),
            ("141", "linked_list_cycle",
             "bool hasCycle(struct ListNode* head);",
             "bool hasCycle(ListNode* head);",
             "// 输入: 3->2->0->-4(环回到2)\n// 输出: true"),
            ("142", "linked_list_cycle_ii",
             "struct ListNode* detectCycle(struct ListNode* head);",
             "ListNode* detectCycle(ListNode* head);",
             "// 输入: 3->2->0->-4(环回到2)\n// 输出: 节点2"),
            ("25", "reverse_nodes_in_k_group",
             "struct ListNode* reverseKGroup(struct ListNode* head, int k);",
             "ListNode* reverseKGroup(ListNode* head, int k);",
             "// 输入: 1->2->3->4->5, k=2\n// 输出: 2->1->4->3->5"),
            ("876", "middle_of_linked_list",
             "struct ListNode* middleNode(struct ListNode* head);",
             "ListNode* middleNode(ListNode* head);",
             "// 输入: 1->2->3->4->5\n// 输出: 3->4->5"),
        ],
        "tree": [
            ("94", "binary_tree_inorder",
             "void inorderTraversal(struct TreeNode* root, int* result, int* size);",
             "vector<int> inorderTraversal(TreeNode* root);",
             "// 输入: [1,null,2,3]\n// 输出: [1,3,2]"),
            ("144", "binary_tree_preorder",
             "void preorderTraversal(struct TreeNode* root, int* result, int* size);",
             "vector<int> preorderTraversal(TreeNode* root);",
             "// 输入: [1,null,2,3]\n// 输出: [1,2,3]"),
            ("145", "binary_tree_postorder",
             "void postorderTraversal(struct TreeNode* root, int* result, int* size);",
             "vector<int> postorderTraversal(TreeNode* root);",
             "// 输入: [1,null,2,3]\n// 输出: [3,2,1]"),
            ("102", "binary_tree_level_order",
             "void levelOrder(struct TreeNode* root);",
             "vector<vector<int>> levelOrder(TreeNode* root);",
             "// 输入: [3,9,20,null,null,15,7]\n// 输出: [[3],[9,20],[15,7]]"),
            ("104", "maximum_depth_binary_tree",
             "int maxDepth(struct TreeNode* root);",
             "int maxDepth(TreeNode* root);",
             "// 输入: [3,9,20,null,null,15,7]\n// 输出: 3"),
            ("110", "balanced_binary_tree",
             "bool isBalanced(struct TreeNode* root);",
             "bool isBalanced(TreeNode* root);",
             "// 输入: [3,9,20,null,null,15,7]\n// 输出: true"),
            ("98", "validate_bst",
             "bool isValidBST(struct TreeNode* root);",
             "bool isValidBST(TreeNode* root);",
             "// 输入: [2,1,3]\n// 输出: true"),
            ("236", "lowest_common_ancestor",
             "struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q);",
             "TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q);",
             "// 输入: root=[3,5,1], p=5, q=1\n// 输出: 3"),
        ],
        "sort": [
            ("912", "sort_an_array",
             "void sortArray(int* nums, int numsSize);",
             "vector<int> sortArray(vector<int>& nums);",
             "// 输入: [5,2,3,1]\n// 输出: [1,2,3,5]"),
        ],
        "design": [
            ("146", "lru_cache",
             "// LRUCache* lruCacheCreate(int capacity);\n// int lruCacheGet(LRUCache* obj, int key);\n// void lruCachePut(LRUCache* obj, int key, int value);",
             "// class LRUCache {\n// public:\n//     LRUCache(int capacity);\n//     int get(int key);\n//     void put(int key, int value);\n// };",
             "// 输入: capacity=2, put(1,1), put(2,2), get(1)=1, put(3,3), get(2)=-1"),
        ],
    },
    "round2": {
        "array_hash": [
            ("1", "two_sum",
             "int* twoSum(int* nums, int numsSize, int target, int* returnSize);",
             "vector<int> twoSum(vector<int>& nums, int target);",
             "// 输入: nums=[2,7,11,15], target=9\n// 输出: [0,1]"),
            ("53", "maximum_subarray",
             "int maxSubArray(int* nums, int numsSize);",
             "int maxSubArray(vector<int>& nums);",
             "// 输入: [-2,1,-3,4,-1,2,1,-5,4]\n// 输出: 6"),
            ("56", "merge_intervals",
             "int** merge(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize, int** returnColumnSizes);",
             "vector<vector<int>> merge(vector<vector<int>>& intervals);",
             "// 输入: [[1,3],[2,6],[8,10],[15,18]]\n// 输出: [[1,6],[8,10],[15,18]]"),
            ("200", "number_of_islands",
             "int numIslands(char** grid, int gridSize, int* gridColSize);",
             "int numIslands(vector<vector<char>>& grid);",
             "// 输入: [[1,1,0],[1,1,0],[0,0,1]]\n// 输出: 2"),
        ],
        "string": [
            ("3", "longest_substring_without_repeating",
             "int lengthOfLongestSubstring(char* s);",
             "int lengthOfLongestSubstring(string s);",
             "// 输入: \"abcabcbb\"\n// 输出: 3"),
        ],
        "linked_list": [
            ("160", "intersection_linked_lists",
             "struct ListNode* getIntersectionNode(struct ListNode* headA, struct ListNode* headB);",
             "ListNode* getIntersectionNode(ListNode* headA, ListNode* headB);",
             "// 输入: A=4->1->8->4->5, B=5->6->1->8->4->5\n// 输出: 节点8"),
            ("19", "remove_nth_node_from_end",
             "struct ListNode* removeNthFromEnd(struct ListNode* head, int n);",
             "ListNode* removeNthFromEnd(ListNode* head, int n);",
             "// 输入: 1->2->3->4->5, n=2\n// 输出: 1->2->3->5"),
            ("23", "merge_k_sorted_lists",
             "struct ListNode* mergeKLists(struct ListNode** lists, int listsSize);",
             "ListNode* mergeKLists(vector<ListNode*>& lists);",
             "// 输入: [[1,4,5],[1,3,4],[2,6]]\n// 输出: 1->1->2->3->4->4->5->6"),
        ],
        "tree": [
            ("226", "invert_binary_tree",
             "struct TreeNode* invertTree(struct TreeNode* root);",
             "TreeNode* invertTree(TreeNode* root);",
             "// 输入: [4,2,7,1,3,6,9]\n// 输出: [4,7,2,9,6,3,1]"),
            ("101", "symmetric_tree",
             "bool isSymmetric(struct TreeNode* root);",
             "bool isSymmetric(TreeNode* root);",
             "// 输入: [1,2,2,3,4,4,3]\n// 输出: true"),
            ("543", "diameter_binary_tree",
             "int diameterOfBinaryTree(struct TreeNode* root);",
             "int diameterOfBinaryTree(TreeNode* root);",
             "// 输入: [1,2,3,4,5]\n// 输出: 3"),
        ],
        "stack": [
            ("20", "valid_parentheses",
             "bool isValid(char* s);",
             "bool isValid(string s);",
             "// 输入: \"()[]{}\"\n// 输出: true"),
            ("155", "min_stack",
             "// MinStack* minStackCreate();\n// void minStackPush(MinStack* obj, int val);\n// void minStackPop(MinStack* obj);\n// int minStackTop(MinStack* obj);\n// int minStackGetMin(MinStack* obj);",
             "// class MinStack {\n// public:\n//     void push(int val);\n//     void pop();\n//     int top();\n//     int getMin();\n// };",
             "// push(-2),push(0),push(-3),getMin()=-3,pop(),top()=0,getMin()=-2"),
        ],
        "two_pointers": [
            ("11", "container_with_most_water",
             "int maxArea(int* height, int heightSize);",
             "int maxArea(vector<int>& height);",
             "// 输入: [1,8,6,2,5,4,8,3,7]\n// 输出: 49"),
            ("15", "three_sum",
             "int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes);",
             "vector<vector<int>> threeSum(vector<int>& nums);",
             "// 输入: [-1,0,1,2,-1,-4]\n// 输出: [[-1,-1,2],[-1,0,1]]"),
        ],
    },
    "round3": {
        "dp": [
            ("70", "climbing_stairs",
             "int climbStairs(int n);",
             "int climbStairs(int n);",
             "// 输入: 5\n// 输出: 8"),
            ("322", "coin_change",
             "int coinChange(int* coins, int coinsSize, int amount);",
             "int coinChange(vector<int>& coins, int amount);",
             "// 输入: coins=[1,5,11], amount=11\n// 输出: 1"),
            ("300", "longest_increasing_subsequence",
             "int lengthOfLIS(int* nums, int numsSize);",
             "int lengthOfLIS(vector<int>& nums);",
             "// 输入: [10,9,2,5,3,7,101,18]\n// 输出: 4"),
            ("139", "word_break",
             "bool wordBreak(char* s, char** wordDict, int wordDictSize);",
             "bool wordBreak(string s, vector<string>& wordDict);",
             "// 输入: s=\"leetcode\", wordDict=[\"leet\",\"code\"]\n// 输出: true"),
            ("152", "maximum_product_subarray",
             "int maxProduct(int* nums, int numsSize);",
             "int maxProduct(vector<int>& nums);",
             "// 输入: [2,3,-2,4]\n// 输出: 6"),
            ("416", "partition_equal_subset_sum",
             "bool canPartition(int* nums, int numsSize);",
             "bool canPartition(vector<int>& nums);",
             "// 输入: [1,5,11,5]\n// 输出: true"),
            ("1143", "longest_common_subsequence",
             "int longestCommonSubsequence(char* text1, char* text2);",
             "int longestCommonSubsequence(string text1, string text2);",
             "// 输入: text1=\"abcde\", text2=\"ace\"\n// 输出: 3"),
            ("72", "edit_distance",
             "int minDistance(char* word1, char* word2);",
             "int minDistance(string word1, string word2);",
             "// 输入: word1=\"horse\", word2=\"ros\"\n// 输出: 3"),
            ("62", "unique_paths",
             "int uniquePaths(int m, int n);",
             "int uniquePaths(int m, int n);",
             "// 输入: m=3, n=7\n// 输出: 28"),
            ("64", "minimum_path_sum",
             "int minPathSum(int** grid, int gridSize, int* gridColSize);",
             "int minPathSum(vector<vector<int>>& grid);",
             "// 输入: [[1,3,1],[1,5,1],[4,2,1]]\n// 输出: 7"),
            ("5", "longest_palindromic_substring",
             "char* longestPalindrome(char* s);",
             "string longestPalindrome(string s);",
             "// 输入: \"babad\"\n// 输出: \"bab\""),
        ],
        "tree": [
            ("105", "construct_binary_tree",
             "struct TreeNode* buildTree(int* preorder, int preorderSize, int* inorder, int inorderSize);",
             "TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder);",
             "// 输入: preorder=[3,9,20,15,7], inorder=[9,3,15,20,7]\n// 输出: [3,9,20,null,null,15,7]"),
        ],
        "linked_list": [
            ("234", "palindrome_linked_list",
             "bool isPalindrome(struct ListNode* head);",
             "bool isPalindrome(ListNode* head);",
             "// 输入: 1->2->2->1\n// 输出: true"),
        ],
        "binary_search": [
            ("33", "search_rotated_sorted_array",
             "int search(int* nums, int numsSize, int target);",
             "int search(vector<int>& nums, int target);",
             "// 输入: nums=[4,5,6,7,0,1,2], target=0\n// 输出: 4"),
            ("153", "find_minimum_rotated_array",
             "int findMin(int* nums, int numsSize);",
             "int findMin(vector<int>& nums);",
             "// 输入: [3,4,5,1,2]\n// 输出: 1"),
        ],
        "backtracking": [
            ("46", "permutations",
             "int** permute(int* nums, int numsSize, int* returnSize, int** returnColumnSizes);",
             "vector<vector<int>> permute(vector<int>& nums);",
             "// 输入: [1,2,3]\n// 输出: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]"),
            ("78", "subsets",
             "int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes);",
             "vector<vector<int>> subsets(vector<int>& nums);",
             "// 输入: [1,2,3]\n// 输出: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]"),
        ],
        "graph": [
            ("207", "course_schedule",
             "bool canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize);",
             "bool canFinish(int numCourses, vector<vector<int>>& prerequisites);",
             "// 输入: numCourses=2, prerequisites=[[1,0]]\n// 输出: true"),
        ],
        "array": [
            ("238", "product_of_array_except_self",
             "int* productExceptSelf(int* nums, int numsSize, int* returnSize);",
             "vector<int> productExceptSelf(vector<int>& nums);",
             "// 输入: [1,2,3,4]\n// 输出: [24,12,8,6]"),
            ("118", "pascals_triangle",
             "int** generate(int numRows, int* returnSize, int** returnColumnSizes);",
             "vector<vector<int>> generate(int numRows);",
             "// 输入: 5\n// 输出: [[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]"),
        ],
    },
    "round4": {
        "array": [
            ("169", "majority_element",
             "int majorityElement(int* nums, int numsSize);",
             "int majorityElement(vector<int>& nums);",
             "// 输入: [2,2,1,1,1,2,2]\n// 输出: 2"),
            ("136", "single_number",
             "int singleNumber(int* nums, int numsSize);",
             "int singleNumber(vector<int>& nums);",
             "// 输入: [4,1,2,1,2]\n// 输出: 4"),
            ("338", "counting_bits",
             "int* countBits(int n, int* returnSize);",
             "vector<int> countBits(int n);",
             "// 输入: 5\n// 输出: [0,1,1,2,1,2]"),
            ("448", "find_disappeared_numbers",
             "int* findDisappearedNumbers(int* nums, int numsSize, int* returnSize);",
             "vector<int> findDisappearedNumbers(vector<int>& nums);",
             "// 输入: [4,3,2,7,8,2,3,1]\n// 输出: [5,6]"),
            ("283", "move_zeroes",
             "void moveZeroes(int* nums, int numsSize);",
             "void moveZeroes(vector<int>& nums);",
             "// 输入: [0,1,0,3,12]\n// 输出: [1,3,12,0,0]"),
            ("189", "rotate_array",
             "void rotate(int* nums, int numsSize, int k);",
             "void rotate(vector<int>& nums, int k);",
             "// 输入: nums=[1,2,3,4,5,6,7], k=3\n// 输出: [5,6,7,1,2,3,4]"),
            ("215", "kth_largest_element",
             "int findKthLargest(int* nums, int numsSize, int k);",
             "int findKthLargest(vector<int>& nums, int k);",
             "// 输入: [3,2,1,5,6,4], k=2\n// 输出: 5"),
            ("347", "top_k_frequent_elements",
             "int* topKFrequent(int* nums, int numsSize, int k, int* returnSize);",
             "vector<int> topKFrequent(vector<int>& nums, int k);",
             "// 输入: nums=[1,1,1,2,2,3], k=2\n// 输出: [1,2]"),
            ("560", "subarray_sum_equals_k",
             "int subarraySum(int* nums, int numsSize, int k);",
             "int subarraySum(vector<int>& nums, int k);",
             "// 输入: nums=[1,1,1], k=2\n// 输出: 2"),
        ],
        "matrix": [
            ("48", "rotate_image",
             "void rotate(int** matrix, int matrixSize, int* matrixColSize);",
             "void rotate(vector<vector<int>>& matrix);",
             "// 输入: [[1,2,3],[4,5,6],[7,8,9]]\n// 输出: [[7,4,1],[8,5,2],[9,6,3]]"),
            ("54", "spiral_matrix",
             "int* spiralOrder(int** matrix, int matrixSize, int* matrixColSize, int* returnSize);",
             "vector<int> spiralOrder(vector<vector<int>>& matrix);",
             "// 输入: [[1,2,3],[4,5,6],[7,8,9]]\n// 输出: [1,2,3,6,9,8,7,4,5]"),
            ("73", "set_matrix_zeroes",
             "void setZeroes(int** matrix, int matrixSize, int* matrixColSize);",
             "void setZeroes(vector<vector<int>>& matrix);",
             "// 输入: [[1,1,1],[1,0,1],[1,1,1]]\n// 输出: [[1,0,1],[0,0,0],[1,0,1]]"),
            ("240", "search_2d_matrix_ii",
             "bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target);",
             "bool searchMatrix(vector<vector<int>>& matrix, int target);",
             "// 输入: matrix=[[1,4,7],[2,5,8],[3,6,9]], target=5\n// 输出: true"),
        ],
        "backtracking": [
            ("17", "letter_combinations",
             "char** letterCombinations(char* digits, int* returnSize);",
             "vector<string> letterCombinations(string digits);",
             "// 输入: \"23\"\n// 输出: [\"ad\",\"ae\",\"af\",\"bd\",\"be\",\"bf\",\"cd\",\"ce\",\"cf\"]"),
            ("39", "combination_sum",
             "int** combinationSum(int* candidates, int candidatesSize, int target, int* returnSize, int** returnColumnSizes);",
             "vector<vector<int>> combinationSum(vector<int>& candidates, int target);",
             "// 输入: candidates=[2,3,6,7], target=7\n// 输出: [[2,2,3],[7]]"),
            ("22", "generate_parentheses",
             "char** generateParenthesis(int n, int* returnSize);",
             "vector<string> generateParenthesis(int n);",
             "// 输入: 3\n// 输出: [\"((()))\",\"(()())\",\"(())()\",\"()(())\",\"()()()\"]"),
            ("79", "word_search",
             "bool exist(char** board, int boardSize, int* boardColSize, char* word);",
             "bool exist(vector<vector<char>>& board, string word);",
             "// 输入: board=[[A,B,C,E],[S,F,C,S],[A,D,E,E]], word=\"ABCCED\"\n// 输出: true"),
            ("131", "palindrome_partitioning",
             "char*** partition(char* s, int* returnSize, int** returnColumnSizes);",
             "vector<vector<string>> partition(string s);",
             "// 输入: \"aab\"\n// 输出: [[\"a\",\"a\",\"b\"],[\"aa\",\"b\"]]"),
        ],
        "stack": [
            ("394", "decode_string",
             "char* decodeString(char* s);",
             "string decodeString(string s);",
             "// 输入: \"3[a]2[bc]\"\n// 输出: \"aaabcbc\""),
            ("739", "daily_temperatures",
             "int* dailyTemperatures(int* temperatures, int temperaturesSize, int* returnSize);",
             "vector<int> dailyTemperatures(vector<int>& temperatures);",
             "// 输入: [73,74,75,71,69,72,76,73]\n// 输出: [1,1,4,2,1,1,0,0]"),
        ],
    },
    "round5": {
        "stack": [
            ("42", "trapping_rain_water",
             "int trap(int* height, int heightSize);",
             "int trap(vector<int>& height);",
             "// 输入: [0,1,0,2,1,0,1,3,2,1,2,1]\n// 输出: 6"),
            ("84", "largest_rectangle_histogram",
             "int largestRectangleArea(int* heights, int heightsSize);",
             "int largestRectangleArea(vector<int>& heights);",
             "// 输入: [2,1,5,6,2,3]\n// 输出: 10"),
            ("32", "longest_valid_parentheses",
             "int longestValidParentheses(char* s);",
             "int longestValidParentheses(string s);",
             "// 输入: \")()())\"\n// 输出: 4"),
        ],
        "tree": [
            ("124", "binary_tree_max_path_sum",
             "int maxPathSum(struct TreeNode* root);",
             "int maxPathSum(TreeNode* root);",
             "// 输入: [-10,9,20,null,null,15,7]\n// 输出: 42"),
            ("297", "serialize_deserialize_binary_tree",
             "char* serialize(struct TreeNode* root);\nstruct TreeNode* deserialize(char* data);",
             "string serialize(TreeNode* root);\nTreeNode* deserialize(string data);",
             "// 输入: [1,2,3,null,null,4,5]\n// 输出: [1,2,3,null,null,4,5]"),
        ],
        "sliding_window": [
            ("76", "minimum_window_substring",
             "char* minWindow(char* s, char* t);",
             "string minWindow(string s, string t);",
             "// 输入: s=\"ADOBECODEBANC\", t=\"ABC\"\n// 输出: \"BANC\""),
            ("239", "sliding_window_maximum",
             "int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize);",
             "vector<int> maxSlidingWindow(vector<int>& nums, int k);",
             "// 输入: nums=[1,3,-1,-3,5,3,6,7], k=3\n// 输出: [3,3,5,5,6,7]"),
        ],
        "array": [
            ("41", "first_missing_positive",
             "int firstMissingPositive(int* nums, int numsSize);",
             "int firstMissingPositive(vector<int>& nums);",
             "// 输入: [3,4,-1,1]\n// 输出: 2"),
            ("4", "median_of_two_sorted_arrays",
             "double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size);",
             "double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2);",
             "// 输入: nums1=[1,3], nums2=[2]\n// 输出: 2.0"),
            ("287", "find_duplicate_number",
             "int findDuplicate(int* nums, int numsSize);",
             "int findDuplicate(vector<int>& nums);",
             "// 输入: [1,3,4,2,2]\n// 输出: 2"),
            ("581", "shortest_unsorted_subarray",
             "int findUnsortedSubarray(int* nums, int numsSize);",
             "int findUnsortedSubarray(vector<int>& nums);",
             "// 输入: [2,6,4,8,10,9,15]\n// 输出: 5"),
        ],
        "backtracking": [
            ("51", "n_queens",
             "char*** solveNQueens(int n, int* returnSize, int** returnColumnSizes);",
             "vector<vector<string>> solveNQueens(int n);",
             "// 输入: 4\n// 输出: [[\".Q..\",\"...Q\",\"Q...\",\"..Q.\"],...]"),
        ],
        "dp": [
            ("10", "regular_expression_matching",
             "bool isMatch(char* s, char* p);",
             "bool isMatch(string s, string p);",
             "// 输入: s=\"aa\", p=\"a*\"\n// 输出: true"),
            ("312", "burst_balloons",
             "int maxCoins(int* nums, int numsSize);",
             "int maxCoins(vector<int>& nums);",
             "// 输入: [3,1,5,8]\n// 输出: 167"),
        ],
        "design": [
            ("295", "find_median_from_data_stream",
             "// MedianFinder* medianFinderCreate();\n// void medianFinderAddNum(MedianFinder* obj, int num);\n// double medianFinderFindMedian(MedianFinder* obj);",
             "// class MedianFinder {\n// public:\n//     void addNum(int num);\n//     double findMedian();\n// };",
             "// addNum(1), addNum(2), findMedian()=1.5, addNum(3), findMedian()=2.0"),
            ("208", "implement_trie",
             "// Trie* trieCreate();\n// void trieInsert(Trie* obj, char* word);\n// bool trieSearch(Trie* obj, char* word);\n// bool trieStartsWith(Trie* obj, char* prefix);",
             "// class Trie {\n// public:\n//     void insert(string word);\n//     bool search(string word);\n//     bool startsWith(string prefix);\n// };",
             "// insert(\"apple\"), search(\"apple\")=true, search(\"app\")=false, startsWith(\"app\")=true"),
        ],
    },
}

c_template = '''#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: {title}
// 函数签名 (C):
// {signature}
//
// 示例:
{example}

// TODO: 在这里实现

int main() {{
    // TODO: 添加测试用例
    return 0;
}}
'''

cpp_template = '''#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
using namespace std;

// 题目: {title}
// 函数签名 (C++):
// {signature_cpp}
//
// 示例:
{example}

struct ListNode {{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {{}}
}};

struct TreeNode {{
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {{}}
}};

// TODO: 在这里实现

int main() {{
    // TODO: 添加测试用例
    return 0;
}}
'''

base = "/Users/kunhao/gits/interview_prepare/leetcode"

cpp_count = 0
for round_name, categories in problems.items():
    for category, probs in categories.items():
        dir_path = os.path.join(base, round_name, category)
        os.makedirs(dir_path, exist_ok=True)
        for num, name, sig, sig_cpp, example in probs:
            title = f"{num}. {name.replace('_', ' ')}"
            fname = f"{num}_{name}"
            # C file - 只在不存在时创建
            c_path = os.path.join(dir_path, fname + ".c")
            if not os.path.exists(c_path):
                with open(c_path, "w") as f:
                    f.write(c_template.format(title=title, signature=sig, example=example))
            # C++ file - 始终覆盖
            cpp_path = os.path.join(dir_path, fname + ".cpp")
            with open(cpp_path, "w") as f:
                f.write(cpp_template.format(title=title, signature_cpp=sig_cpp, example=example))
            cpp_count += 1

print(f"cpp files regenerated: {cpp_count}")
print(f"c files untouched (already exist)")
