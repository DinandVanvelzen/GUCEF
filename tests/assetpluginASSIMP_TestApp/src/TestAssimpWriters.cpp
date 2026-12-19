/*
 *  assetpluginASSIMP_TestApp: writers of the synthetic model files of the tests
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include "TestAssimpWriters.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      WRITERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
MakeStlAscii( void )
{GUCEF_TRACE;

    return CORE::CString(
    "solid tetra\n"
    "  facet normal 0 0 -1\n"
    "    outer loop\n"
    "      vertex 0 0 0\n"
    "      vertex 0 1 0\n"
    "      vertex 1 0 0\n"
    "    endloop\n"
    "  endfacet\n"
    "  facet normal 0 -1 0\n"
    "    outer loop\n"
    "      vertex 0 0 0\n"
    "      vertex 1 0 0\n"
    "      vertex 0 0 1\n"
    "    endloop\n"
    "  endfacet\n"
    "  facet normal -1 0 0\n"
    "    outer loop\n"
    "      vertex 0 0 0\n"
    "      vertex 0 0 1\n"
    "      vertex 0 1 0\n"
    "    endloop\n"
    "  endfacet\n"
    "  facet normal 0.57735027 0.57735027 0.57735027\n"
    "    outer loop\n"
    "      vertex 1 0 0\n"
    "      vertex 0 1 0\n"
    "      vertex 0 0 1\n"
    "    endloop\n"
    "  endfacet\n"
    "endsolid tetra\n" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakePlyAscii( void )
{GUCEF_TRACE;

    return CORE::CString(
    "ply\n"
    "format ascii 1.0\n"
    "comment synthetic test file\n"
    "element vertex 4\n"
    "property float x\n"
    "property float y\n"
    "property float z\n"
    "property uchar red\n"
    "property uchar green\n"
    "property uchar blue\n"
    "property uchar alpha\n"
    "element face 1\n"
    "property list uchar int vertex_indices\n"
    "end_header\n"
    "0 0 0 255 0 0 255\n"
    "1 0 0 0 255 0 255\n"
    "1 1 0 0 0 255 255\n"
    "0 1 0 255 255 255 128\n"
    "4 0 1 2 3\n" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeOffText( void )
{GUCEF_TRACE;

    return CORE::CString(
    "OFF\n"
    "5 2 0\n"
    "0 0 0\n"
    "1 0 0\n"
    "1 1 0\n"
    "0 1 0\n"
    "2 0 0\n"
    "4 0 1 2 3\n"
    "3 1 4 2\n" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeXFileText( void )
{GUCEF_TRACE;

    return CORE::CString(
    "xof 0303txt 0032\n"
    "Material Mat0 {\n"
    " 1.000000;0.500000;0.250000;1.000000;;\n"
    " 16.000000;\n"
    " 0.200000;0.200000;0.200000;;\n"
    " 0.000000;0.000000;0.000000;;\n"
    " TextureFilename { \"Tex.png\"; }\n"
    "}\n"
    "Frame Root {\n"
    " FrameTransformMatrix {\n"
    "  1.000000,0.000000,0.000000,0.000000,\n"
    "  0.000000,1.000000,0.000000,0.000000,\n"
    "  0.000000,0.000000,1.000000,0.000000,\n"
    "  0.000000,0.000000,0.000000,1.000000;;\n"
    " }\n"
    " Frame Child {\n"
    "  FrameTransformMatrix {\n"
    "   1.000000,0.000000,0.000000,0.000000,\n"
    "   0.000000,1.000000,0.000000,0.000000,\n"
    "   0.000000,0.000000,1.000000,0.000000,\n"
    "   2.000000,3.000000,4.000000,1.000000;;\n"
    "  }\n"
    "  Mesh Quad {\n"
    "   4;\n"
    "   0.000000;0.000000;0.000000;,\n"
    "   1.000000;0.000000;0.000000;,\n"
    "   1.000000;1.000000;0.000000;,\n"
    "   0.000000;1.000000;0.000000;;\n"
    "   2;\n"
    "   3;0,3,2;,\n"
    "   3;0,2,1;;\n"
    "   MeshNormals {\n"
    "    1;\n"
    "    0.000000;0.000000;-1.000000;;\n"
    "    2;\n"
    "    3;0,0,0;,\n"
    "    3;0,0,0;;\n"
    "   }\n"
    "   MeshTextureCoords {\n"
    "    4;\n"
    "    0.000000;1.000000;,\n"
    "    1.000000;1.000000;,\n"
    "    1.000000;0.000000;,\n"
    "    0.000000;0.000000;;\n"
    "   }\n"
    "   MeshMaterialList {\n"
    "    1;\n"
    "    2;\n"
    "    0,\n"
    "    0;;\n"
    "    { Mat0 }\n"
    "   }\n"
    "  }\n"
    " }\n"
    "}\n"
    "AnimTicksPerSecond {\n"
    " 30;\n"
    "}\n"
    "AnimationSet Walk {\n"
    " Animation A0 {\n"
    "  { Child }\n"
    "  AnimationKey {\n"
    "   2;\n"
    "   3;\n"
    "   0;3;2.000000,3.000000,4.000000;;,\n"
    "   30;3;4.000000,3.000000,4.000000;;,\n"
    "   60;3;2.000000,3.000000,4.000000;;;\n"
    "  }\n"
    " }\n"
    "}\n" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeColladaSkinned( const char* upAxis, Float32 unitMetres )
{GUCEF_TRACE;

    CORE::CString text(
    "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
    "<COLLADA xmlns=\"http://www.collada.org/2005/11/COLLADASchema\" version=\"1.4.1\">\n"
    "  <asset>\n"
    "    <contributor><authoring_tool>test writer</authoring_tool></contributor>\n"
    "    <unit meter=\"@UNIT@\" name=\"unit\"/>\n"
    "    <up_axis>@UP@</up_axis>\n"
    "  </asset>\n"
    "  <library_images>\n"
    "    <image id=\"tex-img\" name=\"tex-img\"><init_from>textures/Albedo.png</init_from></image>\n"
    "  </library_images>\n"
    "  <library_effects>\n"
    "    <effect id=\"skin-fx\">\n"
    "      <profile_COMMON>\n"
    "        <newparam sid=\"surf\"><surface type=\"2D\"><init_from>tex-img</init_from></surface></newparam>\n"
    "        <newparam sid=\"samp\"><sampler2D><source>surf</source></sampler2D></newparam>\n"
    "        <technique sid=\"common\">\n"
    "          <phong>\n"
    "            <emission><color sid=\"emission\">0 0 0 1</color></emission>\n"
    "            <ambient><color sid=\"ambient\">0.1 0.1 0.1 1</color></ambient>\n"
    "            <diffuse><texture texture=\"samp\" texcoord=\"UVMap\"/></diffuse>\n"
    "            <specular><color sid=\"specular\">0.5 0.5 0.5 1</color></specular>\n"
    "            <shininess><float sid=\"shininess\">30</float></shininess>\n"
    "          </phong>\n"
    "        </technique>\n"
    "      </profile_COMMON>\n"
    "    </effect>\n"
    "  </library_effects>\n"
    "  <library_materials>\n"
    "    <material id=\"skin-mat\" name=\"SkinMat\"><instance_effect url=\"#skin-fx\"/></material>\n"
    "  </library_materials>\n"
    "  <library_cameras>\n"
    "    <camera id=\"cam-cam\" name=\"Cam\">\n"
    "      <optics><technique_common><perspective>\n"
    "        <xfov sid=\"xfov\">60</xfov><aspect_ratio>1.5</aspect_ratio><znear sid=\"znear\">0.1</znear><zfar sid=\"zfar\">100</zfar>\n"
    "      </perspective></technique_common></optics>\n"
    "    </camera>\n"
    "  </library_cameras>\n"
    "  <library_lights>\n"
    "    <light id=\"lamp-light\" name=\"Lamp\">\n"
    "      <technique_common><point>\n"
    "        <color sid=\"color\">1 0.5 0.25</color>\n"
    "        <constant_attenuation>1</constant_attenuation><linear_attenuation>0</linear_attenuation><quadratic_attenuation>0.01</quadratic_attenuation>\n"
    "      </point></technique_common>\n"
    "    </light>\n"
    "  </library_lights>\n"
    "  <library_geometries>\n"
    "    <geometry id=\"quad-geom\" name=\"Quad\">\n"
    "      <mesh>\n"
    "        <source id=\"quad-pos\">\n"
    "          <float_array id=\"quad-pos-arr\" count=\"12\">0 0 0  1 0 0  1 2 0  0 2 0</float_array>\n"
    "          <technique_common><accessor source=\"#quad-pos-arr\" count=\"4\" stride=\"3\"><param name=\"X\" type=\"float\"/><param name=\"Y\" type=\"float\"/><param name=\"Z\" type=\"float\"/></accessor></technique_common>\n"
    "        </source>\n"
    "        <source id=\"quad-nrm\">\n"
    "          <float_array id=\"quad-nrm-arr\" count=\"3\">0 0 1</float_array>\n"
    "          <technique_common><accessor source=\"#quad-nrm-arr\" count=\"1\" stride=\"3\"><param name=\"X\" type=\"float\"/><param name=\"Y\" type=\"float\"/><param name=\"Z\" type=\"float\"/></accessor></technique_common>\n"
    "        </source>\n"
    "        <source id=\"quad-uv\">\n"
    "          <float_array id=\"quad-uv-arr\" count=\"8\">0 0  1 0  1 1  0 1</float_array>\n"
    "          <technique_common><accessor source=\"#quad-uv-arr\" count=\"4\" stride=\"2\"><param name=\"S\" type=\"float\"/><param name=\"T\" type=\"float\"/></accessor></technique_common>\n"
    "        </source>\n"
    "        <vertices id=\"quad-vtx\"><input semantic=\"POSITION\" source=\"#quad-pos\"/></vertices>\n"
    "        <triangles material=\"mat0\" count=\"2\">\n"
    "          <input semantic=\"VERTEX\" source=\"#quad-vtx\" offset=\"0\"/>\n"
    "          <input semantic=\"NORMAL\" source=\"#quad-nrm\" offset=\"1\"/>\n"
    "          <input semantic=\"TEXCOORD\" source=\"#quad-uv\" offset=\"2\" set=\"0\"/>\n"
    "          <p>0 0 0  1 0 1  2 0 2  0 0 0  2 0 2  3 0 3</p>\n"
    "        </triangles>\n"
    "      </mesh>\n"
    "    </geometry>\n"
    "  </library_geometries>\n"
    "  <library_controllers>\n"
    "    <controller id=\"skin-ctrl\" name=\"Skin\">\n"
    "      <skin source=\"#quad-geom\">\n"
    "        <bind_shape_matrix>1 0 0 0  0 1 0 0  0 0 1 0  0 0 0 1</bind_shape_matrix>\n"
    "        <source id=\"skin-joints\">\n"
    "          <Name_array id=\"skin-joints-arr\" count=\"2\">Bone1 Bone2</Name_array>\n"
    "          <technique_common><accessor source=\"#skin-joints-arr\" count=\"2\" stride=\"1\"><param name=\"JOINT\" type=\"name\"/></accessor></technique_common>\n"
    "        </source>\n"
    "        <source id=\"skin-bind\">\n"
    "          <float_array id=\"skin-bind-arr\" count=\"32\">1 0 0 0  0 1 0 0  0 0 1 0  0 0 0 1   1 0 0 -1  0 1 0 0  0 0 1 0  0 0 0 1</float_array>\n"
    "          <technique_common><accessor source=\"#skin-bind-arr\" count=\"2\" stride=\"16\"><param name=\"TRANSFORM\" type=\"float4x4\"/></accessor></technique_common>\n"
    "        </source>\n"
    "        <source id=\"skin-weights\">\n"
    "          <float_array id=\"skin-weights-arr\" count=\"4\">1 0.75 0.25 0.5</float_array>\n"
    "          <technique_common><accessor source=\"#skin-weights-arr\" count=\"4\" stride=\"1\"><param name=\"WEIGHT\" type=\"float\"/></accessor></technique_common>\n"
    "        </source>\n"
    "        <joints>\n"
    "          <input semantic=\"JOINT\" source=\"#skin-joints\"/>\n"
    "          <input semantic=\"INV_BIND_MATRIX\" source=\"#skin-bind\"/>\n"
    "        </joints>\n"
    "        <vertex_weights count=\"4\">\n"
    "          <input semantic=\"JOINT\" source=\"#skin-joints\" offset=\"0\"/>\n"
    "          <input semantic=\"WEIGHT\" source=\"#skin-weights\" offset=\"1\"/>\n"
    "          <vcount>1 2 1 2</vcount>\n"
    "          <v>0 0  0 1 1 2  1 0  0 3 1 3</v>\n"
    "        </vertex_weights>\n"
    "      </skin>\n"
    "    </controller>\n"
    "  </library_controllers>\n"
    "  <library_animations>\n"
    "    <animation id=\"bone2-anim\" name=\"Bone2Action\">\n"
    "      <source id=\"bone2-anim-input\">\n"
    "        <float_array id=\"bone2-anim-input-arr\" count=\"3\">0 0.5 1</float_array>\n"
    "        <technique_common><accessor source=\"#bone2-anim-input-arr\" count=\"3\"><param name=\"TIME\" type=\"float\"/></accessor></technique_common>\n"
    "      </source>\n"
    "      <source id=\"bone2-anim-output\">\n"
    "        <float_array id=\"bone2-anim-output-arr\" count=\"48\">1 0 0 1  0 1 0 0  0 0 1 0  0 0 0 1   0 -1 0 1.5  1 0 0 0  0 0 1 0  0 0 0 1   1 0 0 1  0 1 0 0  0 0 1 0  0 0 0 1</float_array>\n"
    "        <technique_common><accessor source=\"#bone2-anim-output-arr\" count=\"3\" stride=\"16\"><param name=\"TRANSFORM\" type=\"float4x4\"/></accessor></technique_common>\n"
    "      </source>\n"
    "      <source id=\"bone2-anim-interp\">\n"
    "        <Name_array id=\"bone2-anim-interp-arr\" count=\"3\">LINEAR LINEAR LINEAR</Name_array>\n"
    "        <technique_common><accessor source=\"#bone2-anim-interp-arr\" count=\"3\"><param name=\"INTERPOLATION\" type=\"name\"/></accessor></technique_common>\n"
    "      </source>\n"
    "      <sampler id=\"bone2-anim-sampler\">\n"
    "        <input semantic=\"INPUT\" source=\"#bone2-anim-input\"/>\n"
    "        <input semantic=\"OUTPUT\" source=\"#bone2-anim-output\"/>\n"
    "        <input semantic=\"INTERPOLATION\" source=\"#bone2-anim-interp\"/>\n"
    "      </sampler>\n"
    "      <channel source=\"#bone2-anim-sampler\" target=\"Bone2/transform\"/>\n"
    "    </animation>\n"
    "  </library_animations>\n"
    "  <library_visual_scenes>\n"
    "    <visual_scene id=\"scene\" name=\"Scene\">\n"
    "      <node id=\"Armature\" name=\"Armature\" type=\"NODE\">\n"
    "        <translate sid=\"location\">0 0 1</translate>\n"
    "        <node id=\"Bone1\" name=\"Bone1\" sid=\"Bone1\" type=\"JOINT\">\n"
    "          <matrix sid=\"transform\">1 0 0 0  0 1 0 0  0 0 1 0  0 0 0 1</matrix>\n"
    "          <node id=\"Bone2\" name=\"Bone2\" sid=\"Bone2\" type=\"JOINT\">\n"
    "            <matrix sid=\"transform\">1 0 0 1  0 1 0 0  0 0 1 0  0 0 0 1</matrix>\n"
    "          </node>\n"
    "        </node>\n"
    "      </node>\n"
    "      <node id=\"QuadNode\" name=\"QuadNode\" type=\"NODE\">\n"
    "        <instance_controller url=\"#skin-ctrl\">\n"
    "          <skeleton>#Bone1</skeleton>\n"
    "          <bind_material><technique_common>\n"
    "            <instance_material symbol=\"mat0\" target=\"#skin-mat\"><bind_vertex_input semantic=\"UVMap\" input_semantic=\"TEXCOORD\" input_set=\"0\"/></instance_material>\n"
    "          </technique_common></bind_material>\n"
    "        </instance_controller>\n"
    "      </node>\n"
    "      <node id=\"Cam\" name=\"Cam\" type=\"NODE\"><translate>0 -5 2</translate><instance_camera url=\"#cam-cam\"/></node>\n"
    "      <node id=\"Lamp\" name=\"Lamp\" type=\"NODE\"><translate>3 3 5</translate><instance_light url=\"#lamp-light\"/></node>\n"
    "    </visual_scene>\n"
    "  </library_visual_scenes>\n"
    "  <scene><instance_visual_scene url=\"#scene\"/></scene>\n"
    "</COLLADA>\n" );
    text = text.ReplaceSubstr( "@UP@", upAxis );
    text = text.ReplaceSubstr( "@UNIT@", CORE::ToString( unitMetres ) );
    return text;
}

/*-------------------------------------------------------------------------*/

/** A chunk of a 3DS file: the identifier, the length including this header (both little endian) and the body */
static void
AddChunk( vector< UInt8 >& out, UInt16 id, const vector< UInt8 >& body )
{
    const UInt32 length = (UInt32) body.size() + 6;
    out.push_back( (UInt8) ( id & 0xFF ) );
    out.push_back( (UInt8) ( id >> 8 ) );
    out.push_back( (UInt8) ( length & 0xFF ) );
    out.push_back( (UInt8) ( ( length >> 8 ) & 0xFF ) );
    out.push_back( (UInt8) ( ( length >> 16 ) & 0xFF ) );
    out.push_back( (UInt8) ( ( length >> 24 ) & 0xFF ) );
    out.insert( out.end(), body.begin(), body.end() );
}

static void
AddU16( vector< UInt8 >& out, UInt16 value )
{
    out.push_back( (UInt8) ( value & 0xFF ) );
    out.push_back( (UInt8) ( value >> 8 ) );
}

static void
AddU32( vector< UInt8 >& out, UInt32 value )
{
    AddU16( out, (UInt16) ( value & 0xFFFF ) );
    AddU16( out, (UInt16) ( value >> 16 ) );
}

static void
AddFloat( vector< UInt8 >& out, Float32 value )
{
    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    AddU32( out, bits );
}

static void
AddText( vector< UInt8 >& out, const char* text )
{
    const size_t length = strlen( text );
    out.insert( out.end(), text, text + length + 1 );
}

/** A colour chunk of 3 bytes (COLOR_24) inside a chunk of the given kind */
static void
AddColour( vector< UInt8 >& out, UInt16 id, UInt8 r, UInt8 g, UInt8 b )
{
    vector< UInt8 > rgb;
    rgb.push_back( r );
    rgb.push_back( g );
    rgb.push_back( b );
    vector< UInt8 > inner;
    AddChunk( inner, 0x0011, rgb );
    AddChunk( out, id, inner );
}

/** A percentage chunk (INT_PERCENTAGE) inside a chunk of the given kind */
static void
AddPercentage( vector< UInt8 >& out, UInt16 id, UInt16 percent )
{
    vector< UInt8 > value;
    AddU16( value, percent );
    vector< UInt8 > inner;
    AddChunk( inner, 0x0030, value );
    AddChunk( out, id, inner );
}

void
Make3dsFile( vector< UInt8 >& bytes )
{GUCEF_TRACE;

    // the material: ambient, diffuse, specular, shininess, transparency and a texture map
    vector< UInt8 > material;
    {
        vector< UInt8 > name;
        AddText( name, "Mat" );
        AddChunk( material, 0xA000, name );
        AddColour( material, 0xA010, 25, 25, 25 );
        AddColour( material, 0xA020, 200, 100, 50 );
        AddColour( material, 0xA030, 255, 255, 255 );
        AddPercentage( material, 0xA040, 50 );
        AddPercentage( material, 0xA041, 100 );
        AddPercentage( material, 0xA050, 25 );
        vector< UInt8 > map;
        AddPercentage( map, 0x0030, 100 );
        map.clear();
        vector< UInt8 > fileName;
        AddText( fileName, "Tex.PNG" );
        AddChunk( map, 0xA300, fileName );
        AddChunk( material, 0xA200, map );
    }

    // the mesh: four points, two faces of the material, the texture coordinates
    vector< UInt8 > triMesh;
    {
        vector< UInt8 > points;
        AddU16( points, 4 );
        const Float32 positions[ 12 ] = { 0, 0, 0,  1, 0, 0,  1, 2, 0,  0, 2, 0 };
        for ( UInt32 i=0; i<12; ++i )
            AddFloat( points, positions[ i ] );
        AddChunk( triMesh, 0x4110, points );

        vector< UInt8 > faces;
        AddU16( faces, 2 );
        const UInt16 corners[ 8 ] = { 0, 1, 2, 7,  0, 2, 3, 7 };
        for ( UInt32 i=0; i<8; ++i )
            AddU16( faces, corners[ i ] );
        vector< UInt8 > group;
        AddText( group, "Mat" );
        AddU16( group, 2 );
        AddU16( group, 0 );
        AddU16( group, 1 );
        AddChunk( faces, 0x4130, group );
        AddChunk( triMesh, 0x4120, faces );

        vector< UInt8 > uvs;
        AddU16( uvs, 4 );
        const Float32 coordinates[ 8 ] = { 0, 0,  1, 0,  1, 1,  0, 1 };
        for ( UInt32 i=0; i<8; ++i )
            AddFloat( uvs, coordinates[ i ] );
        AddChunk( triMesh, 0x4140, uvs );
    }

    vector< UInt8 > object;
    AddText( object, "Quad" );
    AddChunk( object, 0x4100, triMesh );

    vector< UInt8 > editor;
    {
        vector< UInt8 > meshVersion;
        AddU32( meshVersion, 3 );
        AddChunk( editor, 0x3D3E, meshVersion );
        AddChunk( editor, 0xAFFF, material );
        AddChunk( editor, 0x4000, object );
    }

    vector< UInt8 > main;
    {
        vector< UInt8 > version;
        AddU32( version, 3 );
        AddChunk( main, 0x0002, version );
        AddChunk( main, 0x3D3D, editor );
    }
    bytes.clear();
    AddChunk( bytes, 0x4D4D, main );
}

/*-------------------------------------------------------------------------*/
