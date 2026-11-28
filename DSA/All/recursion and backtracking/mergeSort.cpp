#include<iostream>
#include<vector>
using namespace std;

 

vector<int> merge(vector<int> left,vector<int> right) {
    vector<int> ans;
    int i=0,j=0;

    int n=left.size();
    int m=right.size();
    while(i<n && j<m) {
        if(left[i]<right[j]) {
            ans.push_back(left[i]);
            i++;
        }else {
            ans.push_back(right[j]);
            j++;
        }
    }

    while(i<n) {
        ans.push_back(left[i]);
        i++;
    }

    while(j<m) {
        ans.push_back(right[j]);
        j++;
    }
    return ans;
}


vector<int> mergeSort(vector<int>& arr,int str,int end) {


    if (str > end) {
        return {};
    }

    if (str == end) {
        return {arr[str]};
    }



    int mid=str+(end-str)/2;

    vector<int> left=mergeSort(arr,str,mid);
    vector<int> right=mergeSort(arr,mid+1,end);

    return merge(left,right);
}

int main() {
    vector<int> arr={7,5,9,8,2,1,3};

    int n=arr.size();

    vector<int> ans=mergeSort(arr,0,n-1);

    for(int val: ans) {
        cout<<val<<" ";
    }

    return 0;
}