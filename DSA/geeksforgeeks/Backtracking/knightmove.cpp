#include<iostream>
#include<vector>


using namespace std;



    bool move(vector<vector<int>>& mat,int n,int r,int c,int Step) {
        if(r<0 ||c<0 ||r>=n||c>=n || mat[r][c]!=-1) {
            return false;
        }
        mat[r][c]=Step;
        if(Step==(n*n)-1) {
            return true;
        }
        
        
       if( move(mat,n,r+2,c+1,Step+1)) return true;
        
       if ( move(mat,n,r+2,c-1,Step+1)) return true;
        
       if ( move(mat,n,r-2,c+1,Step+1)) return true;
       
       if ( move(mat,n,r-2,c-1,Step+1)) return true;
        
       if ( move(mat,n,r+1,c+2,Step+1)) return true;
       
       if ( move(mat,n,r+1,c-2,Step+1)) return true;
        
       if ( move(mat,n,r-1,c+2,Step+1))return true;
       
       if ( move(mat,n,r-1,c-2,Step+1))return true;
        
        mat[r][c]=-1;
        return false;
        
    }

    vector<vector<int>> knightTour(int n) {
        vector<vector<int>> mat(n,vector<int> (n,-1));
        
        if(move(mat,n,0,0,0)) {
            return mat;
        }
        return vector<vector<int>>();
    }

    int main() {
        knightTour(5);
        return 0;
    }