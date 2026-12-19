#include <algorithm>
#include <array>
#include <vector>
#include <cstdint>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        vector<uint32_t> a(nums.size()), b(nums.size());
        array<array<int, 256>, 4> counts{};
        // Count every byte in one sequential pass.
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            uint32_t key = static_cast<uint32_t>(nums[i]) ^ 0x80000000u;
            a[i] = key;
            for (unsigned p = 0; p < 4; ++p)
                ++counts[p][(key >> (8 * p)) & 255u];
        }
        for (unsigned p = 0; p < 4; ++p) {
            auto& offsets = counts[p];
            // No work is necessary if every key has this same byte.
            if (find(offsets.begin(), offsets.end(), int(nums.size())) != offsets.end())
                continue;
            int prefix = 0;
            for (auto& c : offsets) {
                int old = c;
                c = prefix;
                prefix += old;
            }
            unsigned shift = 8 * p;
            for (uint32_t e : a)
                b[offsets[(e >> shift) & 255u]++] = e;
            a.swap(b);
        }
        // Each key is shifted by 2^31, so shift the target by 2^32.
        int i=0,j=int(a.size())-1;
        long long goal=(1LL<<32)+target;
        while(i<j){
            long long sum=(long long)a[i]+a[j];
            if(sum<goal) ++i;
            else if(sum>goal) --j;
            else {
                int l=0,r=int(nums.size())-1;
                while((uint32_t(nums[l])^0x80000000u)!=a[i]) ++l;
                while((uint32_t(nums[r])^0x80000000u)!=a[j]) --r;
                return {l,r};
            }
        }
        return {};
    }
};
