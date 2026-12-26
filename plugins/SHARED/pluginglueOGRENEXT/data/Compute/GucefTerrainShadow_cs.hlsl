RWTexture2D<unorm float4> target : register( u0 );
@property( gucef_terrain_blur )
	Texture2D<float4> source : register( t0 );
@else
	Texture2DArray<float4> source : register( t0 );
@end

uniform float4 terrain_walk;
uniform int2 terrain_size;
uniform int2 terrain_direction;
uniform int terrain_spacing;

#define GUCEF_INT2 int2
#define GUCEF_FLOAT2 float2
#define GUCEF_FLOAT3 float3
#define GUCEF_FLOAT4 float4
@property( gucef_terrain_blur )
	#define gucefRead( place ) source.Load( int3( place, 0 ) )
@else
	#define gucefRead( place ) source.Load( int4( place, 0, 0 ) )
@end
#define gucefWrite( place, value ) target[ place ] = value

[numthreads( @value( threads_per_group_x ), @value( threads_per_group_y ), @value( threads_per_group_z ) )]
void main( uint3 gucefThread : SV_DispatchThreadId )
{
	@insertpiece( GucefTerrainShadow_main )
}
