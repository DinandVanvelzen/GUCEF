#include <metal_stdlib>
using namespace metal;

struct Params
{
	float4 terrain_walk;
	int2 terrain_size;
	int2 terrain_direction;
	int terrain_spacing;
};

#define GUCEF_INT2 int2
#define GUCEF_FLOAT2 float2
#define GUCEF_FLOAT3 float3
#define GUCEF_FLOAT4 float4
#define terrain_walk p.terrain_walk
#define terrain_size p.terrain_size
#define terrain_direction p.terrain_direction
#define terrain_spacing p.terrain_spacing
@property( gucef_terrain_blur )
	#define gucefRead( place ) source.read( uint2( place ), 0 )
@else
	#define gucefRead( place ) source.read( uint2( place ), 0, 0 )
@end
#define gucefWrite( place, value ) target.write( value, uint2( place ) )

kernel void main_metal
(
	texture2d<float, access::write> target [[texture(UAV_SLOT_START+0)]]
@property( gucef_terrain_blur )
	, texture2d<float> source [[texture(0)]]
@else
	, texture2d_array<float> source [[texture(0)]]
@end
	, constant Params &p [[buffer(PARAMETER_SLOT)]]
	, uint3 gucefThread [[thread_position_in_grid]]
)
{
	@insertpiece( GucefTerrainShadow_main )
}
