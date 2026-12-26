@property( syntax != glslvk )
	#version 430
@else
	#version 450
@end

layout( std140 ) uniform;

layout( vulkan( ogre_u0 ) vk_comma @insertpiece( uav0_pf_type ) )
uniform restrict writeonly image2D target;

@property( gucef_terrain_blur )
	vulkan_layout( ogre_t0 ) uniform texture2D source;
@else
	vulkan_layout( ogre_t0 ) uniform texture2DArray source;
@end

layout( local_size_x = @value( threads_per_group_x ), local_size_y = @value( threads_per_group_y ), local_size_z = @value( threads_per_group_z ) ) in;

vulkan( layout( ogre_P0 ) uniform Params { )
	uniform vec4 terrain_walk;
	uniform ivec2 terrain_size;
	uniform ivec2 terrain_direction;
	uniform int terrain_spacing;
vulkan( }; )

#define GUCEF_INT2 ivec2
#define GUCEF_FLOAT2 vec2
#define GUCEF_FLOAT3 vec3
#define GUCEF_FLOAT4 vec4
#define gucefThread gl_GlobalInvocationID
@property( gucef_terrain_blur )
	#define gucefRead( place ) texelFetch( source, place, 0 )
@else
	#define gucefRead( place ) texelFetch( source, ivec3( place, 0 ), 0 )
@end
#define gucefWrite( place, value ) imageStore( target, place, value )

void main()
{
	@insertpiece( GucefTerrainShadow_main )
}
