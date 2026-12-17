#include <iostream>
#include <cstdlib>

using namespace std;

struct listNode {
  int data;
  listNode *link;

  listNode(int data): data(data), link(nullptr) {}
};

int Length(listNode* head)
{
  if (!head) return 0;

  int len = 1;
  listNode* curr = head;
  while (curr->link) {
    curr = curr->link;
    len++;
  }

  return len;
}

listNode* Add(listNode* head, int val)
{
  listNode* new_node = new listNode(val);

  if (!head) {
    return new_node;
  }

  listNode* curr = head;
  while (curr->link) {
    curr = curr->link;
  }
  curr->link = new_node;
  return head;
}

listNode* Insert(listNode* head, int val, int pos)
{
  int len = Length(head);
  if (pos < 1 || pos > len + 1) {
    return head;
  }

  listNode dummy(0);
  dummy.link = head;
  listNode* prev = &dummy;

  for (int i = 0; i < pos - 1; i++) {
    prev = prev->link;
  }

  listNode* new_node = new listNode(val);
  new_node->link = prev->link;
  prev->link = new_node;

  return dummy.link;
}

listNode* Delete(listNode* head, int pos)
{
  int len = Length(head);
  if (!head || pos < 1 || pos > len) {
    return head;
  }
  
  listNode dummy(0);
  dummy.link = head;
  listNode* prev = &dummy;

  for (int i = 0; i < pos - 1; i++) {
    prev = prev->link;
  }
  listNode* target = prev->link;
  prev->link = target->link;
  delete target;

  return dummy.link;
}

listNode* Inverse(listNode* head)
{
  listNode* prev = nullptr;
  listNode* curr = head;

  while (curr) {
    listNode* next = curr->link;
    curr->link = prev;
    prev = curr;
    curr = next;
  }

  return prev;
}

void Edit(listNode* head, int val, int pos)
{
  if (!head || pos < 1) {
    return;
  }

  listNode* curr = head;
  int idx = 1;
  while (curr && idx < pos) {
    curr = curr->link;
    idx++;
  }

  if (curr) {
    curr->data = val;
  }
}

listNode* Concat(listNode* head1, listNode* head2)
{
  if (!head1) {
    return head2;
  }
  if (!head2) {
    return head1;
  }

  listNode* curr = head1;
  while (curr->link) {
    curr = curr->link;
  }
  curr->link = head2;
  return head1;
}

listNode* Merge(listNode* left, listNode* right)
{ 
  listNode dummy(0);
  listNode* tail = &dummy;

  while (left && right) {
    if (left->data <= right->data) {
      tail->link = left;
      left = left->link;
    } else {
      tail->link = right;
      right = right->link;
    }
    tail = tail->link;
  }

  tail->link = left ? left : right;
  return dummy.link;
}

listNode* Split(listNode* head)
{
  if (!head || !head->link) {
    return head;
  }

  int len = Length(head);

  listNode* curr = head;
  for (int i = 0; i < (len - 1) / 2; i++) {
    curr = curr->link;
  }

  listNode* right_head = curr->link;
  curr->link = nullptr;
  return right_head;
}

listNode* Sort(listNode* head)
{
  if (!head || !head->link) {
    return head;
  }
 
  listNode* right_head = Split(head);

  listNode* left = Sort(head);
  listNode* right = Sort(right_head);

  return Merge(left, right);
}

void Show(listNode* head)
{
  if (!head) {
    cout << "NULL\n";
    return;
  }

  listNode* curr = head;
  while (curr) {
    cout << curr->data << "->";
    curr = curr->link;
  }
  cout << "NULL\n";
}

int main(void)
{
  cin.tie(0)->ios::sync_with_stdio(0);
  
  listNode* head = nullptr;
  cout << "Initial empty list: ";
  Show(head);

  head = Add(head, 30);
  head = Add(head, 10);
  head = Add(head, 20);
  cout << "After Add(30, 10, 20): ";
  Show(head);

  head = Insert(head, 5, 1);
  head = Insert(head, 25, 4);
  cout << "After Insert(5, 1) and Insert(25, 4): ";
  Show(head);

  Edit(head, 15, 2);
  Edit(head, 999, 99);
  cout << "After Edit(15, 2) and out-of-range Edit(999, 99): ";
  Show(head);

  head = Delete(head, 1);
  head = Delete(head, 3);
  cout << "After Delete(1) and Delete(3): ";
  Show(head);

  head = Inverse(head);
  cout << "After Inverse: ";
  Show(head);

  listNode* second = nullptr;
  second = Add(second, 100);
  second = Add(second, 50);
  head = Concat(head, second);
  cout << "After Concat with [100 -> 50]: ";
  Show(head);

  head = Sort(head);
  cout << "After Sort: ";
  Show(head);

  cout << "Final Length: " << Length(head) << '\n';
  return 0;
}