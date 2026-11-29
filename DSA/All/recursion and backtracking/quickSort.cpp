#include<iostream>
#include<vector>

using namespace std;

//time complexity 0(nlogn )for practical/avg time complexity 
//for the worst case is 0(n^2)  that are cases when the pivot element is repeatedly minimum or largest element which means if the array is sorted either in ascending or descending already


class Solution {
public:
    int partition(vector<int> &arr ,int str,int end) {
        int idx=str-1;
        int j=str;

        int pivot=arr[end];
        while(j<end) {
            if(pivot>=arr[j]) {
                idx++;
                swap(arr[j],arr[idx]);
            }
            j++;
        }
        idx++;
        swap(arr[end],arr[idx]);

        return idx;

    }

    void quickSort(vector<int>& arr, int str,int end) {
        if(str<end) {
            int pivotIdx=partition(arr,str,end);


            quickSort(arr,str,pivotIdx-1);

            quickSort(arr,pivotIdx+1,end);

        }

    }
};


int main() {
    vector<int> arr={5,2,6,4,1,3};
    int n=arr.size();
    for(int val: arr) {
        cout<<val<<" ";
    }
    cout<<endl;
    Solution s1;

    s1.quickSort(arr,0,n-1);

    for(int val: arr) {
        cout<<val<<" ";
    }
    cout<<endl;
    return 0;
}