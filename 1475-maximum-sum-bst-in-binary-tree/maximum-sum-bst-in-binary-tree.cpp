/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    class NodeData{
        public:
            int sum;
            int mini;
            int maxi;
            bool valid;
            NodeData() {}
            NodeData(int sum, int maxi, int mini, bool valid){
                this->sum = sum;
                this->maxi = maxi;
                this->mini = mini;
                this->valid = valid;
            }
    };
    //return format -> {curr_sum, min, max, validity}
    NodeData* solve(TreeNode* root, int& max_sum){
        if(root == NULL){
            return new NodeData(0, INT_MIN, INT_MAX, true);
        }

        NodeData* leftAns = solve(root->left, max_sum);
        NodeData* rightAns = solve(root->right, max_sum);

        NodeData* currNode = new NodeData();
        int curr_sum = root->val + leftAns->sum + rightAns->sum;
        currNode->sum = curr_sum;
        currNode->maxi = max(root->val, rightAns->maxi);
        currNode->mini = min(root->val, leftAns->mini);
        currNode->valid = leftAns->valid && rightAns->valid && root->val > leftAns->maxi && root->val < rightAns->mini;
        
        if(currNode->valid) max_sum = max(max_sum, curr_sum);
        return currNode;
    }
    int maxSumBST(TreeNode* root) {
        int max_sum = 0;
        solve(root, max_sum);
        return max_sum;
    }
};