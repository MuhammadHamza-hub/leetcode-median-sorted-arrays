#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {

        // Always binary search on the SMALLER array → fewer iterations
        if (nums1.size() > nums2.size())
            return findMedianSortedArrays(nums2, nums1);

        int m = nums1.size();
        int n = nums2.size();

        int lo = 0, hi = m;           // binary search range on nums1

        while (lo <= hi) {
            int i = (lo + hi) / 2;    // partition index in nums1
            int j = (m + n + 1) / 2 - i;  // partition index in nums2 (derived)

            // Boundary values — use INT_MIN / INT_MAX for out-of-bounds
            int maxLeft1  = (i == 0) ? INT_MIN : nums1[i - 1];
            int maxLeft2  = (j == 0) ? INT_MIN : nums2[j - 1];
            int minRight1 = (i == m) ? INT_MAX : nums1[i];
            int minRight2 = (j == n) ? INT_MAX : nums2[j];

            if (maxLeft1 <= minRight2 && maxLeft2 <= minRight1) {
                // ✅ Valid partition found
                if ((m + n) % 2 == 1)
                    return max(maxLeft1, maxLeft2);          // odd total
                else
                    return (max(maxLeft1, maxLeft2) + min(minRight1, minRight2)) / 2.0;
            }
            else if (maxLeft1 > minRight2) {
                hi = i - 1;   // too far right in nums1 → move left
            }
            else {
                lo = i + 1;   // too far left in nums1 → move right
            }
        }

        return 0.0; // unreachable given valid input
    }
};