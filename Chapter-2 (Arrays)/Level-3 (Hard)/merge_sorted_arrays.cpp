#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach:
void merge1(vector<int> &nums1, vector<int> &nums2) {
    vector<int> res;
    int i = 0, j = 0, n = nums1.size(), m = nums2.size();
    while(i < n && j < m) {
        if(nums1[i] <= nums2[j]) res.push_back(nums1[i++]);
        else res.push_back(nums2[j++]);
    }
    while(i < n) res.push_back(nums1[i++]);
    while(j < m) res.push_back(nums2[j++]);
    for(int k = 0; k < n + m; k++) (k < n) ? nums1[k] = res[k] : nums2[k - n] = res[k];
}
// TC: O(n + m), SC: O(n + m)

// Better Solution:
void merge2(vector<int> &nums1, vector<int> &nums2) {
    vector<int> res;
    int n = nums1.size(), m = nums2.size(), i = n - 1, j = 0;
    while(i >= 0 && j < m) {
        if(nums1[i] > nums2[j]) swap(nums1[i--], nums2[j++]);
        else break;
    }
    sort(nums1.begin(), nums1.end());
    sort(nums2.begin(), nums2.end());
}
// TC: O(nlogn + mlogm), SC: O(logn + logm)

// Optimal Solution:
void merge3(vector<int> &nums1, vector<int> &nums2) {
    vector<int> res;
    int n = nums1.size(), m = nums2.size(), len = n + m, gap = (len / 2) + (len % 2);
    while(gap > 0) {
        int i = 0, j = i + gap;
        while(j < len) {
            if(i < n && j >= n) if(nums1[i] > nums2[j - n]) swap(nums1[i], nums2[j - n]);
            else if(i >= n) if(nums1[i - n] > nums2[j - n]) swap(nums1[i - n], nums2[j - n]);
            else if(nums1[i] > nums2[j]) swap(nums1[i], nums2[j]);
            i++, j++;
        }
        if(gap == 1) break;
        gap = (gap / 2) + (gap % 2);
    }
}
// TC: O((n + m)log(n + m)), SC: O(1)

int main() {
    vector<int> v1 = {1, 3, 7, 8}, v2 = {2, 4, 5, 6, 9};
    merge1(v1, v2);
    for(int it : v1) cout << it << " ";
    for(int it : v2) cout << it << " ";

    cout << endl;

    vector<int> v3 = {1, 3, 7, 8}, v4 = {2, 4, 5, 6, 9};
    merge2(v3, v4);
    for(int it : v3) cout << it << " ";
    for(int it : v4) cout << it << " ";

    cout << endl;

    vector<int> v5 = {1, 3, 7, 8}, v6 = {2, 4, 5, 6, 9};
    merge3(v5, v6);
    for(int it : v5) cout << it << " ";
    for(int it : v6) cout << it << " ";
    
    return 0;
}