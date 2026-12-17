#include <iostream>
#include <vector>

using namespace std;

void Max_Sift_Up(vector<int>& heap, int idx)
{
  while (idx > 0) {
    int p = (idx - 1) / 2;
    if (heap[idx] > heap[p]) {
      swap(heap[idx], heap[p]);
      idx = p;
    } else {
      break;
    }
  }
}

void Max_Sift_Down(vector<int>& heap, int idx)
{
  int n = (int)heap.size();
  while (true) {
    int largest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    if (left < n && heap[left] > heap[largest]) largest = left;
    if (right < n && heap[right] > heap[largest]) largest = right;
    if (largest != idx) {
      swap(heap[idx], heap[largest]);
      idx = largest;
    } else {
      break;
    }
  }
}

void Max_Push(vector<int>& heap, int val)
{
  heap.push_back(val);
  Max_Sift_Up(heap, (int)heap.size() - 1);
}

void Max_Pop(vector<int>& heap) {
  if (heap.empty()) {
    return;
  }
  heap[0] = heap.back();
  heap.pop_back();
  if (!heap.empty()) Max_Sift_Down(heap, 0);
}


void Min_Sift_Up(vector<int>& heap, int idx)
{
  while (idx > 0) {
    int p = (idx - 1) / 2;
    if (heap[idx] < heap[p]) {
      swap(heap[idx], heap[p]);
      idx = p;
    } else {
      break;
    }
  }
}

void Min_Sift_Down(vector<int>& heap, int idx)
{
  int n = (int)heap.size();
  while (true) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < n && heap[left] < heap[smallest]) smallest = left;
    if (right < n && heap[right] < heap[smallest]) smallest = right;
    if (smallest != idx) {
      swap(heap[idx], heap[smallest]);
      idx = smallest;
    } else {
      break;
    }
  }
}

void Min_Push(vector<int>& heap, int val)
{
  heap.push_back(val);
  Min_Sift_Up(heap, (int)heap.size() - 1);
}

void Min_Pop(vector<int>& heap) {
  if (heap.empty()) {
    return;
  }
  heap[0] = heap.back();
  heap.pop_back();
  if (!heap.empty()) Min_Sift_Down(heap, 0);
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

  // Pop/push on empty & single-element edge cases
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
