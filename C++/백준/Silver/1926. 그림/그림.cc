#include <iostream>
#include <queue>
using namespace std;

const int N = 505;
int n, m;
bool arr[ N ][ N ];
bool v[ N ][ N ];
int dx[] = { 1, -1, 0, 0 };
int dy[] = { 0, 0, 1, -1 };

struct Pos
{
	int x, y;
};

int BFS( int sx, int sy )
{
	queue<Pos> poses;
	poses.push( { sx, sy } );
	int width = 1;

	while ( !poses.empty() )
	{
		const auto& [cx, cy] = poses.front();
		poses.pop();

		for ( int i = 0; i < 4; ++i )
		{
			int nx = cx + dx[ i ], ny = cy + dy[ i ];

			if ( 0 <= nx && nx < n && 0 <= ny && ny < m && arr[nx][ny] && !v[nx][ny] )
			{
				v[ nx ][ ny ] = true;
				++width;
				poses.push( { nx, ny } );
			}
		}
	}
	
	return width;
}

int main()
{
	cin >> n >> m;
	for ( int i = 0; i < n; ++i )
		for ( int j = 0; j < m; ++j )
			cin >> arr[ i ][ j ];

	int count = 0;
	int maxWidth = 0;
	for ( int i = 0; i < n; ++i )
	{
		for ( int j = 0; j < m; ++j )
		{
			if ( v[ i ][ j ] || !arr[ i ][ j ] )
				continue;

			++count;
			v[ i ][ j ] = true;
			maxWidth = max( maxWidth, BFS( i, j ) );
		}
	}

	cout << count << '\n' << maxWidth;
}