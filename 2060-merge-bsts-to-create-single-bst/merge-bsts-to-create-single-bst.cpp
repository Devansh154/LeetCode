
class Solution {
public:

    unordered_map<int, TreeNode*> mp;

    bool dfs(TreeNode* node, long long low, long long high) {

        // Base case
        if (node == nullptr) {
            return true;
        }

        // Check BST property
        if (node->val <= low || node->val >= high) {
            return false;
        }

        // Check whether current leaf matches another tree's root
        if (node->left == nullptr && node->right == nullptr &&
            mp.find(node->val) != mp.end()) {

            TreeNode* tree = mp[node->val];

            // Attach the matching tree's children
            node->left = tree->left;
            node->right = tree->right;

            // This tree has been merged
            mp.erase(node->val);
        }

        // Validate left and right subtrees
        return dfs(node->left, low, node->val) &&
               dfs(node->right, node->val, high);
    }

    TreeNode* canMerge(vector<TreeNode*>& trees) {

        // Step 1: Store all tree roots in the map
        for (auto tree : trees) {
            mp[tree->val] = tree;
        }

        // Step 2: Store all leaf values
        unordered_set<int> leaves;

        for (auto tree : trees) {

            if (tree->left) {
                leaves.insert(tree->left->val);
            }

            if (tree->right) {
                leaves.insert(tree->right->val);
            }
        }

        // Step 3: Find the final root
        TreeNode* root = nullptr;

        for (auto tree : trees) {

            if (leaves.find(tree->val) == leaves.end()) {

                if (root != nullptr) {
                    return nullptr;
                }

                root = tree;
            }
        }

        if (root == nullptr) {
            return nullptr;
        }

        // Remove the final root from the map
        mp.erase(root->val);

        // Step 4: Merge and validate
        if (!dfs(root, LLONG_MIN, LLONG_MAX)) {
            return nullptr;
        }

        // Step 5: Ensure every tree was merged
        if (!mp.empty()) {
            return nullptr;
        }

        return root;
    }
};
