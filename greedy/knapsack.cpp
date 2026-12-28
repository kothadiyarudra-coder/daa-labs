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
	int n,W;
	cout<<"Enter the number of items: ";
	cin>>n;
	cout<<"Enter the capacity: ";
	cin>>W;
	vector<pair<int,int>> array(n);
	cout<<"Enter the values and weights: ";
	for (int i=0;i<n;i++)
	{
		cin>>array[i].first;
		cin>>array[i].second;
	}
	sort(array.begin(),array.end(),choose);
	float profit=0.0f;
	for (int i=0;i<n;i++)
	{
		if (array[i].second<W)
		{
			profit+=array[i].first;
			W-=array[i].second;
		}
		else
		{
			profit+=(float)array[i].first/array[i].second*W;
			break;
		}
	}
	cout<<"Max profit: "<<profit<<endl;
}
