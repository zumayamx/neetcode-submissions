class Solution {
   public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // nums1 (A) is going to have the shortest vector
        // nums2 (B) is goint to have the longest vector
        if (nums1.size() > nums2.size()) {
            swap(nums1, nums2);
        }

        int totalLen = (int)nums1.size() + (int)nums2.size();
        int left = -1, right = (int)nums1.size() - 1;
        while (true) {
            // mid pointer in nums1, left partition
            // going from 0 to mid (inclusive)
            int mid = left + (right - left) / 2;

            // i pointer in nums2, left partition
            // going from 0 to i (inclusive),
            // is computed by taking the necessary
            // elements to get the half (totalLen / 2).
            int i = (totalLen / 2) - mid - 2;

            // partition definitions
            // left nums1 partition, is -INFINITY when
            // we don't take any element from nums1,
            // that means there is not left partition
            // but right partition is the first element
            // that first element is guaranteed to be greater
            // than leftN2 partition.
            int leftN1 = mid >= 0 ? nums1[mid] : INT_MIN;

            // right nums1 partition, is INFINITY when
            // we take all elements from nums1, that means
            // left partition the complete array, there is
            // not right partition, at the time of comparision
            // (leftB < rightA), is a way to say all elements from
            // leftB are less than rightA, in the other case the leftA
            // is going to less or equal than rightB guaranteed.
            int rightN1 = mid < (int)nums1.size() - 1 ? nums1[mid + 1] : INT_MAX;

            int leftN2 = i >= 0 ? nums2[i] : INT_MIN;
            int rightN2 = i < (int)nums2.size() - 1 ? nums2[i + 1] : INT_MAX;

            if (leftN1 <= rightN2 && leftN2 <= rightN1) {
                if (totalLen % 2) {
                    // the min of the rights
                    // becuase mid and i are inclusive
                    // counts elements in terms of lenght
                    // so if the total is odd, the min
                    // of both partitions is going to
                    // be the median.
                    return double(min(rightN1, rightN2));
                } else {
                    // the max of left (because you want the greater of the lefts)
                    // and the min of right (because you want the minimum of the rights)
                    return (max(leftN1, leftN2) + min(rightN1, rightN2)) / 2.0;
                }
            } else if (leftN1 > rightN2) {
                right = mid - 1;
            } else if (leftN2 > rightN1) {
                left = mid + 1;
            }
        }
    }
};
