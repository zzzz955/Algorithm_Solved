#include <iostream>
#include <algorithm>
using namespace std;

const int N = 1e5 + 5;
int n, m;
int arr[ N ];

int main()
{
	ios::sync_with_stdio( 0 );
	cin.tie( 0 );

	cin >> n >> m;
	int l = 0, r = 0;
	for ( int i = 0; i < n; ++i )
	{
		cin >> arr[ i ];
		l = max( l, arr[ i ] );
		r += arr[ i ];
	}

	int ans = r;
	while ( l <= r )
	{
		int mid = ( l + r + 1 ) / 2;
		int cnt = 0;
		int remain = 0;
		for ( int i = 0; i < n; ++i )
		{
			if ( remain >= arr[ i ] )
				remain -= arr[ i ];
			else
			{
				++cnt;
				remain = mid;
				remain -= arr[ i ];
			}

			if ( cnt > m )
				break;
		}

		if ( cnt > m )
			l = mid + 1;
		else
		{
			ans = mid;
			r = mid - 1;
		}
	}

	cout << ans;
}