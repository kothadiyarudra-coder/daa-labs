#include <iostream>
#include<vector>
#include<algorithm>

using namespace std;

bool choose(pair<int,int> a,pair<int,int> b)
{
	float r1=(float)a.first/a.second;
	float r2=(float)b.first/b.second;
	return r1>r2;
}
int main()
{
	int n;
	cout<<"Enter the number of jobs: ";
	cin>>n;
	vector<pair<int,int>> array(n);
	cout<<"Enter the deadlines and profits: ";
	for (int i=0;i<n;i++)
	{
		cin >>array[i].first >>array[i].second;
	}
	sort(array.begin(),array.end(),choose);
	int big=0;
    for (int i=0;i<n;i++)
    {
        if (array[i].first>big)
        {
            big=array[i].first;
        }
    }
    vector<int> slot(big+1,-1);
    int profit=0;
    for (int i=0;i<n;i++)
    {
        for (int j=array[i].first;j>0;j--)
        {
            if (slot[j]==-1)
            {
                slot[j]=i;
                profit+=array[i].second;
                break;
            }
        }
    }
	cout<<"Max profit: "<<profit<<endl;
}
