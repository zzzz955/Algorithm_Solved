#include <iostream>
#include <vector>
#include <queue>
using namespace std;
using ll = long long;
using pli = pair< ll, int >;

const int N = 1e5 + 5;
int n, m, d, e;
int arr[ N ];

vector< ll > GetDist( int sn, const vector< vector< pli >>& edges )
{
	vector< ll > dist( n + 1, 2e18 );
	dist[ sn ] = 0;
	priority_queue< pli, vector< pli >, greater< pli > > pq;
	pq.push( { 0, sn } );

	while ( !pq.empty() )
	{
		auto [cd, cn] = pq.top();
		pq.pop();

		if ( dist[ cn ] < cd )
			continue;

		for ( const auto& [d, nn] : edges[ cn ] )
		{
			if ( arr[ cn ] >= arr[ nn ] )
				continue;

			ll nd = cd + d;
			if ( dist[ nn ] <= nd )
				continue;

			dist[ nn ] = nd;
			pq.push( { nd, nn } );
		}
	}

	return dist;
}

int main()
{
	ios::sync_with_stdio( 0 );
	cin.tie( 0 );

	cin >> n >> m >> d >> e;
	for ( int i = 1; i <= n; ++i )
		cin >> arr[ i ];

	vector< vector< pli > > edges( n + 1 );
	while ( m-- )
	{
		int s, t, d;
		cin >> s >> t >> d;
		edges[ s ].push_back( { d, t } );
		edges[ t ].push_back( { d, s } );
	}

	vector< ll > dist_from_house = GetDist(1, edges);
	vector< ll > dist_from_college = GetDist( n, edges );

	ll ans = -2e18;
	for ( int i = 2; i < n; ++i )
	{
		ll d_house = dist_from_house[ i ];
		ll c_house = dist_from_college[ i ];
		//cout << "node : " << i << ", " << d_house << ", " << c_house << "\n";

		if ( d_house == 2e18 || c_house == 2e18 )
			continue;

		ans = max( ans, arr[ i ] * e - ( d_house + c_house ) * d );
	}

	if ( ans == -2e18 )
		cout << "Impossible";
	else
		cout << ans;
}