#include <algorithm>
#include <iostream>
#include <queue>
#include <string>

using namespace std;

struct TreeNode {
  int data;
  TreeNode* left;
  TreeNode* right;

  TreeNode(int value): data(value), left(nullptr), right(nullptr) {}
};

int Height(TreeNode* root)
{
  if (!root) return 0;
  return 1 + max(Height(root->left), Height(root->right));
}

TreeNode* Insert(TreeNode* root, int val)
{
  if (!root) {
    return new TreeNode(val);
  }

  if (val < root->data) {
    root->left = Insert(root->left, val);
  } else if (val > root-> data) {
    root->right = Insert(root->right, val);
  }
  return root;
}

TreeNode* Min(TreeNode* root)
{
  while (root && root->left) {
    root = root->left;
  }

  return root;
}

TreeNode* Delete(TreeNode* root, int val)
{
  if (!root) return nullptr;
  if (val < root->data) {
    root->left = Delete(root->left, val);
  } else if (val > root->data) {
    root->right = Delete(root->right, val);
  } else {
    if (!root->left) {
      TreeNode* right = root->right;
      delete root;
      return right;
    }
    if (!root->right) {
      TreeNode* left = root->left;
      delete root;
      return left;
    }
    TreeNode* succ = Min(root->right);
    root->data = succ->data;
    root->right = Delete(root->right, succ->data);
  }
  return root;
}

void Print(TreeNode* root)
{
  int height = Height(root);
  if (!root || height <= 0) return;

  int max_depth = height - 1;
  queue<TreeNode*> q;
  q.push(root);

  for (int d = 0; d <= max_depth; d++) {
    int slots = 1 << d;
    int lead = (1 << (max_depth - d)) + 1;
    int gap = (1 << (max_depth - d + 1)) - 1;

    cout << string(max(0, lead), ' ');
    for (int i = 0; i < slots; i++) {
      TreeNode* curr = q.front();
      q.pop();

      if (curr) {
        cout << curr->data;
        q.push(curr->left);
        q.push(curr->right);
      } else {
        cout << '_';
        q.push(nullptr);
        q.push(nullptr);
      }

      if (i + 1 < slots) {
        cout << string(max(0, gap), ' ');
      }
    }
    cout << '\n';
  }
}

void Clear(TreeNode*& root)
{
  if (!root) {
    return;
  }
  Clear(root->left);
  Clear(root->right);
  delete(root);
  root = nullptr;
}

void Inorder(TreeNode* root)
{
  if (!root) {
    return;
  }
  Inorder(root->left);
  cout << root->data << ' ';
  Inorder(root->right);
}

void Preorder(TreeNode* root)
{
  if (!root) {
    return;
  }
  cout << root->data << ' ';
  Preorder(root->left);
  Preorder(root->right);
}


void Postorder(TreeNode* root)
{
  if (!root) {
    return;
  }
  Postorder(root->left);
  Postorder(root->right);
  cout << root->data << ' ';
}

int main(void)
{
  cin.tie(0)->ios::sync_with_stdio(0);


  TreeNode* root = nullptr;
  
  cout << "[Test 1] Empty tree\n";
  cout << "Height: " << Height(root) << "\n";
  cout << "Inorder: "; Inorder(root); cout << "\n";
  cout << "Preorder: "; Preorder(root); cout << "\n";
  cout << "Postorder: "; Postorder(root); cout << "\n";
  Print(root);

  cout << "\n[Test 2] Insert 5, 3, 7, 2, 4, 6, 8, 9, 1, 0\n";
  for (int x : {5, 3, 7, 2, 4, 6, 8, 9, 1, 0}) {
    root = Insert(root, x);
  }
  cout << "Height: " << Height(root) << "\n";
  cout << "Inorder: "; Inorder(root); cout << "\n";
  cout << "Preorder: "; Preorder(root); cout << "\n";
  cout << "Postorder: "; Postorder(root); cout << "\n";
  Print(root);

  cout << "\n[Test 3] Delete leaf (20)\n";
  root = Delete(root, 20);
  cout << "Inorder: "; Inorder(root); cout << "\n";
  Print(root);

  cout << "\n[Test 4] Delete 1-child node (30 -> single child 40)\n";
  root = Delete(root, 30);
  cout << "Inorder: "; Inorder(root); cout << "\n";
  Print(root);

  cout << "\n[Test 5] Delete 2-child root (50 -> inorder successor 60)\n";
  root = Delete(root, 50);
  cout << "Inorder: "; Inorder(root); cout << "\n";
  Print(root);

  cout << "\n[Test 6] Delete missing value (123)\n";
  root = Delete(root, 123);
  cout << "Inorder: "; Inorder(root); cout << "\n";
  Print(root);

  cout << "\n[Test 7] Clear tree\n";
  Clear(root);
  cout << "Is root null after Clear? " << (root == nullptr ? "yes" : "no") << "\n";
  cout << "Height after Clear: " << Height(root) << "\n";
  return 0;
}