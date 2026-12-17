#include <iostream>
#include <iterator>
#include <list>

using namespace std;

void Insert(list<int>& ll, int val, int pos)
{
  if (pos < 0 || pos > (int)ll.size()) {
    return;
  }
  auto it = ll.begin();
  advance(it, pos);
  ll.insert(it, val);
}

void Delete(list<int>& ll, int pos)
{
  if (pos < 1 || pos >= (int)ll.size()) {
    return;
  }
  auto it = ll.begin();
  advance(it, pos - 1);
  ll.erase(it);
}

int main(void)
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  list<int> ll = {1, 2, 3, 4, 5, 6};
  Insert(ll, 8, 2);
  Delete(ll, 2);
  Delete(ll, 2);
  for (auto i : ll) {
    cout << i << "->";
  }
  cout << "NULL\n";
  ll.reverse();
  for (auto i : ll) {
    cout << i << "->";
  }
  cout << "NULL\n";
  return 0;
}