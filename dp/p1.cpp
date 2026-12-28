#include <iostream>
#include<vector>
#include<algorithm>

using namespace std;

int road_cutting(vector<int>& price,int n)
{
	vector<int> dp(n+1,0);

    for(int i = 1 ; i <= n; i++){
        for(int cut = 1; cut <= i; cut++){
            dp[i] = max(dp[i],price[cut-1] + dp[i-cut]);
        }
    }
	return dp[n];
}
int main()
{
	int n;
	cout<<"Enter rod length: ";
	cin>>n;
	vector<int> price(n);
	cout<<"Enter prices for each length: ";
	for (int i=0;i<n;i++)
	{
		cin>>price[i];
	}
    int answer = road_cutting(price,n);
	cout<<"Max profit: "<<answer<<endl;
    return 0;
}
