#include "head.h"
/* 852. 山脉数组的峰顶索引
给定一个长度为 n 的整数 山脉 数组 arr ，其中的值递增到一个 峰值元素 然后递减。
返回峰值元素的下标。
你必须设计并实现时间复杂度为 O(log(n)) 的解决方案。
示例 1：
  输入：arr = [0,1,0]
  输出：1
示例 2：
  输入：arr = [0,2,1,0]
  输出：1
示例 3：
  输入：arr = [0,10,5,2]
  输出：1
提示：
  3 <= arr.length <= 105
  0 <= arr[i] <= 106
  题目数据 保证 arr 是一个山脉数组 */

int peakIndexInMountainArray(vector<int>& arr) {
  int l = 1, r = arr.size() - 2;
  while (l <= r) {
    int m = l + ((r - l) >> 1);
    if (arr[m - 1] < arr[m] && arr[m] > arr[m + 1])
      return m;
    else if (arr[m - 1] < arr[m] && arr[m] < arr[m + 1])
      l = m + 1;
    else
      r = m - 1;
  }
  return 0;
}

// 二分查找峰值。比较中点 arr[m] 与 arr[m+1]：
// 若 arr[m] > arr[m+1]，说明中点位于下降段，峰值在左侧（包括中点），令 right=m-1；
// 若 arr[m] < arr[m+1]，说明中点位于上升段，峰值在右侧（不包括中点），令 left=m+1。
// 循环结束时，left 标记第一次进入下降段的位置，即第一次满足 arr[m]>arr[m+1] 的位置。
// 因此 left 即为山峰峰顶的下标。
int peakIndexInMountainArray1(vector<int>& arr) {
  int left = 0, right = arr.size() - 2;
  while (left <= right) {
    int m = left + ((right - left) >> 1);
    if (arr[m] > arr[m + 1]) {
      right = m - 1;
    } else {
      left = m + 1;
    }
  }
  return left;
}

// 也可以比较中点 arr[m] 与前一个元素 arr[m-1]：
// 若 arr[m-1] < arr[m]，说明中点仍在上升段，峰值在右侧，令 left=m+1；
// 若 arr[m-1] > arr[m]，说明中点已进入下降段，峰值在左侧（包括前一个位置），令 right=m-1。
// 此时 left 是第一个不满足 arr[m-1]<arr[m] 的位置，即上升序列结束的位置。
// 循环退出时必为 left>right，右边界 right 是最后一个满足 arr[m-1]<arr[m] 的位置。
// 对山脉数组而言，right 即为峰顶下标。
int peakIndexInMountainArray2(vector<int>& arr) {
  int left = 1, right = arr.size() - 1;
  while (left <= right) {
    int m = left + ((right - left) >> 1);
    if (arr[m] > arr[m - 1])
      left = m + 1;
    else
      right = m - 1;
  }
  return right;
}

int main() {
  vector<int> arr1({0, 1, 0}), arr2({0, 2, 1, 0}), arr3({0, 10, 5, 2}),
      arr4({3, 5, 3, 2, 0});
  cout << peakIndexInMountainArray(arr1) << " "
       << peakIndexInMountainArray(arr2) << " "
       << peakIndexInMountainArray(arr3) << " "
       << peakIndexInMountainArray(arr4) << endl;
  cout << peakIndexInMountainArray1(arr1) << " "
       << peakIndexInMountainArray1(arr2) << " "
       << peakIndexInMountainArray1(arr3) << " "
       << peakIndexInMountainArray1(arr4) << endl;
  return 0;
}