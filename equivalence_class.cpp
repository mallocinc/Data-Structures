#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

constexpr int MAXN = 12;

struct Node {
  int data;
  Node* link;
  
  Node(int value): data(value), link(nullptr) {}
};

void Push_Front(Node* head[], int from, int to)
{
  Node* p = new Node(to);
  p->link = head[from];
  head[from] = p;
}

void Add_Pair(Node* head[], int a, int b)
{
  if (a < 0 || a >= MAXN || b < 0 || b >= MAXN) {
    return;
  }
  Push_Front(head, a, b);
  if (a != b) {
    Push_Front(head, b, a);
  }
}

void Show_List(Node* const head[], int n)
{
  for (int i = 0; i < n; i++) {
    cout << "seq[" << i << "]";
    for (Node* curr = head[i]; curr; curr = curr->link) {
      cout << "->" << curr->data;
    }
    cout << "->NULL\n";
  }
}

void DFS(int u, Node* const head[], vector<bool>& vis, vector<int>& comp)
{
  vis[u] = true;
  comp.push_back(u);
  for (Node* curr = head[u]; curr; curr = curr->link) {
    if (!vis[curr->data]) {
      DFS(curr->data, head, vis, comp);
    }
  }
}

void Show_Class(Node* const head[], int n) {
  vector<bool> vis(n, false);
  vector<vector<int>> Class;

  for (int i = 0; i < n; i++) {
    if (head[i] != nullptr && !vis[i]) {
      vector<int> comp;
      DFS(i, head, vis, comp);
      sort(comp.begin(), comp.end());
      Class.push_back(move(comp));
    }
  }

  for (const auto& c: Class) {
    cout << "<";
    for (size_t i = 0; i < c.size(); i++) {
      if (i > 0) {
        cout << ",";
      }
      cout << c[i];
    }
    cout << ">\n";
  }
}

int main(void)
{
  cin.tie(0)->ios::sync_with_stdio(0);
  
  Node *head[MAXN] = {nullptr};

  int pairs[][2] = {
    {0, 4}, 
    {3, 1}, 
    {6, 10}, 
    {8, 9}, 
    {7, 4},
    {6, 8}, 
    {3, 5}, 
    {2, 11}, 
    {11, 0}
  };

  for (const auto& p : pairs) {
    Add_Pair(head, p[0], p[1]);
  }

  Show_List(head, MAXN);
  cout << "---\n";
  Show_Class(head, MAXN);

  for (int i = 0; i < MAXN; i++) {
    Node* cur = head[i];
    while (cur) {
      Node* nxt = cur->link;
      delete cur;
      cur = nxt;
    }
  }
  return 0;
}