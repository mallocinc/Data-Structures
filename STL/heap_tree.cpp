#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

using namespace std;

void Max_Sift_Up(vector<int>& heap, int idx)
{
  if (idx <= 0 || idx >= (int)(heap.size())) return;  
  push_heap(heap.begin(), heap.begin() + idx + 1);
}

void Max_Sift_Down(vector<int>& heap, int idx)
{
  if (idx < 0 || idx >= (int)(heap.size())) return;
  make_heap(heap.begin() + idx, heap.end());
}

void Max_Push(vector<int>& heap, int val)
{
  heap.push_back(val);
  Max_Sift_Up(heap, (int)heap.size() - 1);
}

void Max_Pop(vector<int>& heap) {
  if (heap.empty()) return;
  pop_heap(heap.begin(), heap.end());
  heap.pop_back();
}

void Min_Sift_Up(vector<int>& heap, int idx)
{
  if (idx <= 0 || idx >= (int)(heap.size())) return;  
  push_heap(heap.begin(), heap.begin() + idx + 1, greater<int>());
}

void Min_Sift_Down(vector<int>& heap, int idx)
{
  if (idx < 0 || idx >= (int)(heap.size())) return;
  make_heap(heap.begin() + idx, heap.end(), greater<int>());
}

void Min_Push(vector<int>& heap, int val)
{
  heap.push_back(val);
  Min_Sift_Up(heap, (int)heap.size() - 1);
}

void Min_Pop(vector<int>& heap) {
  if (heap.empty()) return;
  pop_heap(heap.begin(), heap.end(), greater<int>());
  heap.pop_back();
}

int main(void)
{
  cin.tie(0)->ios::sync_with_stdio(0);
  vector<int> vals = {10, 4, 15, 2, 20, 8, 25};
  vector<int> max_h, min_h;

  for (int x : vals) {
    Max_Push(max_h, x);
    Min_Push(min_h, x);
  }

  cout << "Max-heap pops in descending order: ";
  while (!max_h.empty()) {
    cout << max_h.front() << ' ';
    Max_Pop(max_h);
  }
  cout << '\n';

  cout << "Min-heap pops in ascending order: ";
  while (!min_h.empty()) {
    cout << min_h.front() << ' ';
    Min_Pop(min_h);
  }
  cout << '\n';

  Max_Pop(max_h);
  Min_Pop(min_h);
  Max_Push(max_h, 42);
  Min_Push(min_h, 42);
  cout << "Single element max/min top: " << max_h.front() << ' ' << min_h.front() << '\n';
  Max_Pop(max_h);
  Min_Pop(min_h);
  cout << "Empty after popping single element: " << max_h.empty() << ' ' << min_h.empty() << '\n';
  return 0;
}
