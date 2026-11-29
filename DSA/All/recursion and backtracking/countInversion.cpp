#include<iostream>
#include<vector>

using namespace std;



class Solution {
  public:
  
    int merge(vector<int> & arr,int str,int mid ,int end) {
        vector<int> temp;
        int inversionCount=0;
        int i=str;
        int j=mid+1;
        while (i<=mid  && j<=end) {
            if(arr[i]<=arr[j]) {
                temp.push_back(arr[i]);
                i++;
                
            }else {
                temp.push_back(arr[j]);
                j++;
                inversionCount+=(mid-i+1);
   
            }
        }
        
        while(i<=mid) {
            temp.push_back(arr[i]);
            i++;
        }
        
        while(j<=end) {
            temp.push_back(arr[j]);
            j++;
        }
        
        for(int k=0;k<temp.size();k++) {
            arr[str+k]=temp[k];
        }
        
        return inversionCount;
    }
  
  
    int count(vector<int> &arr,int str,int end) {
        if (str<end) {
            int mid=str+(end-str)/2;
        
            int leftCount=count(arr,str,mid);
            
            int rightCount=count(arr,mid+1,end);
            
            int Ccount=merge(arr,str,mid,end);
            
            return leftCount+rightCount+Ccount;
        
        }
        return 0;
    }
    int inversionCount(vector<int> &arr) {
        int n=arr.size();
        return count(arr,0,n-1);
        
    }
};

int main() {
    Solution s1;
    vector<int> arr={6,3,5,2,7};
    cout<<s1.inversionCount(arr);
}