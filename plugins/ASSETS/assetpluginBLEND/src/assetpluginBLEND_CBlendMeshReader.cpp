/*
 *  assetpluginBLEND: Meshes of a Blender file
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_ANGLEFUNCTIONS_H
#include "gucefMATH_AngleFunctions.h"
#define GUCEF_MATH_ANGLEFUNCTIONS_H
#endif /* GUCEF_MATH_ANGLEFUNCTIONS_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#include "gucefGEOMETRY_PolygonTriangulation.h"
#define GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#endif /* GUCEF_GEOMETRY_POLYGONTRIANGULATION_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H
#include "assetpluginBLEND_CBlendCustomData.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H
#include "assetpluginBLEND_CBlendNormalCalculator.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H ? */

#include "assetpluginBLEND_CBlendMeshReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** The first version of Blender without the "auto smooth" option of meshes */
static const UInt32 VersionWithoutAutoSmooth = 401;

/** Mesh.flag: the mesh uses the sharp flags of its edges and the smoothing angle */
static const Int64 MeshAutoSmooth = 1 << 5;

/** MEdge.flag: the edge is sharp */
static const Int64 EdgeSharp = 1 << 9;

/** MPoly.flag and MFace.flag: the face is shaded smooth */
static const Int64 FaceSmooth = 1;

typedef GUCEF::vector< Float32 > TFloatVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;

/** A run of equal structs or numbers in the data of a block of the file: where it starts and how far the elements are apart */
class CArray
{
    public:

    CArray( void ) : m_file( GUCEF_NULL ), m_offset( 0 ), m_available( 0 ), m_stride( 0 ) {}

    CArray( const CBlendFile* file, UInt64 offset, UInt64 available, UInt32 stride )
        : m_file( file ), m_offset( offset ), m_available( available ), m_stride( stride ) {}

    /** Whether the array holds 'count' elements */
    bool Holds( UInt64 count ) const { return GUCEF_NULL != m_file && 0 != m_offset && m_stride > 0 && count * m_stride <= m_available; }

    UInt64 At( UInt64 index ) const { return m_offset + index * m_stride; }
    const CBlendFile& File( void ) const { return *m_file; }

    private:

    const CBlendFile* m_file;
    UInt64 m_offset;
    UInt64 m_available;
    UInt32 m_stride;
};

CArray
LayerArray( const CBlendFile& file, const CBlendCustomDataLayer* layer, UInt32 stride )
{
    return GUCEF_NULL == layer ? CArray() : CArray( &file, layer->GetDataOffset(), layer->GetAvailableBytes(), stride );
}

/** The array that a pointer field of the mesh points at */
CArray
PointerArray( const CBlendStructView& mesh, const CORE::CString& field, UInt32 stride )
{
    UInt64 offset = 0, available = 0;
    if ( stride > 0 && mesh.GetData( field, offset, available ) )
        return CArray( mesh.GetFile(), offset, available, stride );
    return CArray();
}

/** The size of a struct and the offset of one of its fields in the SDNA of the file; false when the file lacks either */
bool
FieldOf( const CBlendFile& file, const char* structName, const char* fieldName, UInt32& structSize, UInt32& offset )
{
    const Int32 s = file.GetSdna().FindStruct( structName );
    if ( s < 0 )
        return false;
    structSize = file.GetSdna().GetStructSize( (UInt32) s );
    if ( GUCEF_NULL == fieldName )
        return true;
    const CBlendField* f = file.GetSdna().FindField( (UInt32) s, fieldName );
    if ( GUCEF_NULL == f )
        return false;
    offset = f->GetOffset();
    return true;
}

Int64
FirstInt( const CBlendStructView& view, const char* a, const char* b )
{
    return view.Has( a ) ? view.GetInt( a ) : ( GUCEF_NULL != b ? view.GetInt( b ) : 0 );
}

/** The geometry of a mesh as the three generations of layout give it, in one shape */
class CMeshData
{
    public:

    CMeshData( void ) : cornerCount( 0 ) {}

    TFloatVector positions;                     // three floats per vertex
    TUInt32Vector faceOffsets;                  // the first corner of every face, and the corner count after the last
    TUInt32Vector cornerVerts;
    TUInt32Vector faceSlots;
    GUCEF::vector< UInt8 > faceIsSmooth;
    TUInt32Vector sharpEdges;                   // pairs of vertices
    GUCEF::vector< TFloatVector > uvSets;       // two floats per corner
    CORE::CString::StringVector uvNames;
    TFloatVector colours;                       // four floats per corner, empty when the mesh has none
    GUCEF::vector< Int16 > customNormals;       // two numbers per corner, empty when the mesh has none
    UInt32 cornerCount;
};

}

/*-------------------------------------------------------------------------*/

CBlendMeshReader::CBlendMeshReader( ASSETCONVERTER::CConversionReport& report )
    : m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

/** Converts byte colours (sRGB encoded) to linear floats */
void
AddByteColour( const CBlendFile& file, UInt64 at, TFloatVector& out )
{
    for ( UInt32 c=0; c<3; ++c )
        out.push_back( MATH::SrgbToLinear( (Float32) file.ReadUnsigned( at + c, 1 ) / 255.0f ) );
    out.push_back( (Float32) file.ReadUnsigned( at + 3, 1 ) / 255.0f );
}

/** The colour attribute that the mesh shows: the active one, else the first; per corner */
void
ReadColours( const CBlendStructView& mesh, const CBlendFile& file, const CBlendCustomData& vdata, const CBlendCustomData& ldata, CMeshData& data )
{
    CORE::CString active;
    UInt64 nameOffset = 0, nameBytes = 0;
    if ( mesh.GetData( "active_color_attribute", nameOffset, nameBytes ) && nameBytes > 0 )
    {
        const UInt8* text = file.GetBytes( nameOffset, 1 );
        UInt64 length = 0;
        while ( GUCEF_NULL != text && length < nameBytes && 0 != file.GetBytes( nameOffset + length, 1 )[ 0 ] )
            ++length;
        active = CORE::CString( reinterpret_cast< const char* >( file.GetBytes( nameOffset, length > 0 ? length : 1 ) ), (UInt32) length );
    }

    for ( UInt32 domain=0; domain<2; ++domain )         // corners first: the layers of corners are the colours of faces in Blender
    {
        const CBlendCustomData& source = 0 == domain ? ldata : vdata;
        GUCEF::vector< const CBlendCustomDataLayer* > layers;
        source.FindLayers( CBlendCustomData::TYPE_PROP_COLOR, layers );
        source.FindLayers( CBlendCustomData::TYPE_PROP_BYTE_COLOR, layers );
        const CBlendCustomDataLayer* chosen = GUCEF_NULL;
        for ( size_t i=0; i<layers.size() && GUCEF_NULL == chosen; ++i )
            if ( !active.IsNULLOrEmpty() && layers[ i ]->GetName() == active )
                chosen = layers[ i ];
        if ( GUCEF_NULL == chosen && !layers.empty() && ( active.IsNULLOrEmpty() || 0 == domain ) )
            chosen = layers.front();
        if ( GUCEF_NULL == chosen )
            continue;

        const bool isFloat = CBlendCustomData::TYPE_PROP_COLOR == chosen->GetType();
        const UInt32 stride = isFloat ? 16 : 4;
        const UInt64 count = 0 == domain ? data.cornerCount : data.positions.size() / 3;
        if ( count * stride > chosen->GetAvailableBytes() )
            continue;
        TFloatVector perElement;
        for ( UInt64 i=0; i<count; ++i )
        {
            const UInt64 at = chosen->GetDataOffset() + i * stride;
            if ( isFloat )
                for ( UInt32 c=0; c<4; ++c )
                    perElement.push_back( file.ReadFloat32( at + c * 4 ) );
            else
                AddByteColour( file, at, perElement );
        }
        if ( 0 == domain )
            data.colours = perElement;
        else
            for ( UInt32 c=0; c<data.cornerCount; ++c )
                for ( UInt32 k=0; k<4; ++k )
                    data.colours.push_back( perElement[ (size_t) data.cornerVerts[ c ] * 4 + k ] );
        return;
    }
}

/** Blender 3.6 and later: every array is an attribute */
bool
ReadAttributeMesh( const CBlendStructView& mesh, const CBlendFile& file, const CBlendCustomData& vdata, const CBlendCustomData& edata, const CBlendCustomData& pdata, const CBlendCustomData& ldata, CMeshData& data )
{
    const CBlendCustomDataLayer* position = vdata.FindLayer( CBlendCustomData::TYPE_PROP_FLOAT3, "position" );
    const CBlendCustomDataLayer* cornerVert = ldata.FindLayer( CBlendCustomData::TYPE_PROP_INT32, ".corner_vert" );
    if ( GUCEF_NULL == position || GUCEF_NULL == cornerVert )
        return false;

    const UInt64 vertCount = (UInt64) FirstInt( mesh, "totvert", "verts_num" );
    const UInt64 faceCount = (UInt64) FirstInt( mesh, "totpoly", "faces_num" );
    const UInt64 cornerCount = (UInt64) FirstInt( mesh, "totloop", "corners_num" );
    if ( vertCount * 12 > position->GetAvailableBytes() || cornerCount * 4 > cornerVert->GetAvailableBytes() )
        return false;

    data.positions.reserve( (size_t) vertCount * 3 );
    for ( UInt64 i=0; i<vertCount * 3; ++i )
        data.positions.push_back( file.ReadFloat32( position->GetDataOffset() + i * 4 ) );
    for ( UInt64 i=0; i<cornerCount; ++i )
        data.cornerVerts.push_back( (UInt32) file.ReadUnsigned( cornerVert->GetDataOffset() + i * 4, 4 ) );
    data.cornerCount = (UInt32) cornerCount;

    // the face offsets: an array of the mesh; absent when the mesh is only triangles
    CArray offsets = PointerArray( mesh, "poly_offset_indices", 4 );
    if ( !offsets.Holds( faceCount + 1 ) )
        offsets = PointerArray( mesh, "face_offset_indices", 4 );
    if ( offsets.Holds( faceCount + 1 ) )
        for ( UInt64 i=0; i<=faceCount; ++i )
            data.faceOffsets.push_back( (UInt32) file.ReadUnsigned( offsets.At( i ), 4 ) );
    else
    {
        if ( faceCount * 3 != cornerCount )
            return false;
        for ( UInt64 i=0; i<=faceCount; ++i )
            data.faceOffsets.push_back( (UInt32) ( i * 3 ) );
    }

    // slots and shading of the faces
    const CBlendCustomDataLayer* material = pdata.FindLayer( CBlendCustomData::TYPE_PROP_INT32, "material_index" );
    const CBlendCustomDataLayer* sharpFace = pdata.FindLayer( CBlendCustomData::TYPE_PROP_BOOL, "sharp_face" );
    for ( UInt64 f=0; f<faceCount; ++f )
    {
        data.faceSlots.push_back( GUCEF_NULL != material && ( f + 1 ) * 4 <= material->GetAvailableBytes() ? (UInt32) file.ReadSigned( material->GetDataOffset() + f * 4, 4 ) : 0 );
        const bool isFlat = GUCEF_NULL != sharpFace && f < sharpFace->GetAvailableBytes() && 0 != file.ReadUnsigned( sharpFace->GetDataOffset() + f, 1 );
        data.faceIsSmooth.push_back( isFlat ? 0 : 1 );
    }

    // sharp edges: the edges are vertex pairs
    const CBlendCustomDataLayer* edgeVerts = edata.FindLayer( CBlendCustomData::TYPE_PROP_INT32_2D, ".edge_verts" );
    const CBlendCustomDataLayer* sharpEdge = edata.FindLayer( CBlendCustomData::TYPE_PROP_BOOL, "sharp_edge" );
    const UInt64 edgeCount = (UInt64) FirstInt( mesh, "totedge", "edges_num" );
    if ( GUCEF_NULL != edgeVerts && GUCEF_NULL != sharpEdge && edgeCount * 8 <= edgeVerts->GetAvailableBytes() && edgeCount <= sharpEdge->GetAvailableBytes() )
        for ( UInt64 e=0; e<edgeCount; ++e )
            if ( 0 != file.ReadUnsigned( sharpEdge->GetDataOffset() + e, 1 ) )
            {
                data.sharpEdges.push_back( (UInt32) file.ReadUnsigned( edgeVerts->GetDataOffset() + e * 8, 4 ) );
                data.sharpEdges.push_back( (UInt32) file.ReadUnsigned( edgeVerts->GetDataOffset() + e * 8 + 4, 4 ) );
            }

    // UV maps: float2 layers of the corners that are not internal (internal ones start with a dot)
    GUCEF::vector< const CBlendCustomDataLayer* > uvLayers;
    ldata.FindLayers( CBlendCustomData::TYPE_PROP_FLOAT2, uvLayers );
    for ( size_t l=0; l<uvLayers.size(); ++l )
    {
        if ( uvLayers[ l ]->GetName().Length() > 0 && '.' == uvLayers[ l ]->GetName().C_String()[ 0 ] )
            continue;
        if ( cornerCount * 8 > uvLayers[ l ]->GetAvailableBytes() )
            continue;
        TFloatVector uv;
        for ( UInt64 c=0; c<cornerCount; ++c )
        {
            uv.push_back( file.ReadFloat32( uvLayers[ l ]->GetDataOffset() + c * 8 ) );
            uv.push_back( 1.0f - file.ReadFloat32( uvLayers[ l ]->GetDataOffset() + c * 8 + 4 ) );
        }
        data.uvSets.push_back( uv );
        data.uvNames.push_back( uvLayers[ l ]->GetName() );
    }

    const CBlendCustomDataLayer* custom = ldata.FindLayer( CBlendCustomData::TYPE_CUSTOMLOOPNORMAL );
    if ( GUCEF_NULL != custom && cornerCount * 4 <= custom->GetAvailableBytes() )
        for ( UInt64 i=0; i<cornerCount * 2; ++i )
            data.customNormals.push_back( (Int16) file.ReadSigned( custom->GetDataOffset() + i * 2, 2 ) );

    ReadColours( mesh, file, vdata, ldata, data );
    return true;
}

/** The array of structs of a legacy mesh: its layer or its pointer */
CArray
LegacyArray( const CBlendStructView& mesh, const CBlendFile& file, const CBlendCustomData& source, Int32 layerType, const char* pointerField, const char* structName, UInt32& structSize )
{
    UInt32 offset = 0;
    structSize = 0;
    if ( !FieldOf( file, structName, GUCEF_NULL, structSize, offset ) )
        return CArray();
    CArray array = LayerArray( file, source.FindLayer( layerType ), structSize );
    return array.Holds( 1 ) ? array : PointerArray( mesh, pointerField, structSize );
}

/** MVert, MEdge arrays into positions and sharp edges */
bool
ReadLegacyVertices( const CBlendStructView& mesh, const CBlendFile& file, const CBlendCustomData& vdata, const CBlendCustomData& edata, CMeshData& data )
{
    UInt32 vertSize = 0, coOffset = 0;
    if ( !FieldOf( file, "MVert", "co", vertSize, coOffset ) )
        return false;
    const CArray verts = LegacyArray( mesh, file, vdata, CBlendCustomData::TYPE_MVERT, "mvert", "MVert", vertSize );
    const UInt64 vertCount = (UInt64) FirstInt( mesh, "totvert", GUCEF_NULL );
    if ( !verts.Holds( vertCount ) )
        return false;
    for ( UInt64 v=0; v<vertCount; ++v )
        for ( UInt32 c=0; c<3; ++c )
            data.positions.push_back( file.ReadFloat32( verts.At( v ) + coOffset + c * 4 ) );

    UInt32 edgeSize = 0, v1Offset = 0, v2Offset = 0, flagOffset = 0;
    if ( FieldOf( file, "MEdge", "v1", edgeSize, v1Offset ) && FieldOf( file, "MEdge", "v2", edgeSize, v2Offset ) && FieldOf( file, "MEdge", "flag", edgeSize, flagOffset ) )
    {
        const CArray edges = LegacyArray( mesh, file, edata, CBlendCustomData::TYPE_MEDGE, "medge", "MEdge", edgeSize );
        const UInt64 edgeCount = (UInt64) FirstInt( mesh, "totedge", GUCEF_NULL );
        if ( edges.Holds( edgeCount ) )
            for ( UInt64 e=0; e<edgeCount; ++e )
                if ( 0 != ( file.ReadUnsigned( edges.At( e ) + flagOffset, 2 ) & (UInt64) EdgeSharp ) )
                {
                    data.sharpEdges.push_back( (UInt32) file.ReadUnsigned( edges.At( e ) + v1Offset, 4 ) );
                    data.sharpEdges.push_back( (UInt32) file.ReadUnsigned( edges.At( e ) + v2Offset, 4 ) );
                }
    }
    return true;
}

/** Blender 2.63 up to 3.5: polygons with loops */
bool
ReadPolygonMesh( const CBlendStructView& mesh, const CBlendFile& file, const CBlendCustomData& vdata, const CBlendCustomData& edata, const CBlendCustomData& pdata, const CBlendCustomData& ldata, CMeshData& data )
{
    UInt32 polySize = 0, loopStartOffset = 0, totLoopOffset = 0, matOffset = 0, flagOffset = 0;
    UInt32 loopSize = 0, vOffset = 0;
    if ( !FieldOf( file, "MPoly", "loopstart", polySize, loopStartOffset ) || !FieldOf( file, "MPoly", "totloop", polySize, totLoopOffset ) ||
         !FieldOf( file, "MPoly", "mat_nr", polySize, matOffset ) || !FieldOf( file, "MPoly", "flag", polySize, flagOffset ) ||
         !FieldOf( file, "MLoop", "v", loopSize, vOffset ) )
        return false;
    const CArray polys = LegacyArray( mesh, file, pdata, CBlendCustomData::TYPE_MPOLY, "mpoly", "MPoly", polySize );
    const CArray loops = LegacyArray( mesh, file, ldata, CBlendCustomData::TYPE_MLOOP, "mloop", "MLoop", loopSize );
    const UInt64 faceCount = (UInt64) FirstInt( mesh, "totpoly", GUCEF_NULL );
    const UInt64 cornerCount = (UInt64) FirstInt( mesh, "totloop", GUCEF_NULL );
    if ( !polys.Holds( faceCount ) || !loops.Holds( cornerCount ) || !ReadLegacyVertices( mesh, file, vdata, edata, data ) )
        return false;

    for ( UInt64 c=0; c<cornerCount; ++c )
        data.cornerVerts.push_back( (UInt32) file.ReadUnsigned( loops.At( c ) + vOffset, 4 ) );
    data.cornerCount = (UInt32) cornerCount;

    // the faces are stored in the order of their loops: the offsets are the running sum of their sizes
    UInt32 at = 0;
    for ( UInt64 f=0; f<faceCount; ++f )
    {
        data.faceOffsets.push_back( at );
        at += (UInt32) file.ReadUnsigned( polys.At( f ) + totLoopOffset, 4 );
        data.faceSlots.push_back( (UInt32) file.ReadSigned( polys.At( f ) + matOffset, 2 ) );
        data.faceIsSmooth.push_back( 0 != ( file.ReadUnsigned( polys.At( f ) + flagOffset, 1 ) & (UInt64) FaceSmooth ) ? 1 : 0 );
    }
    data.faceOffsets.push_back( at );
    if ( at != cornerCount )
        return false;

    // UV maps
    UInt32 uvSize = 0, uvOffset = 0;
    GUCEF::vector< const CBlendCustomDataLayer* > uvLayers;
    ldata.FindLayers( CBlendCustomData::TYPE_MLOOPUV, uvLayers );
    if ( FieldOf( file, "MLoopUV", "uv", uvSize, uvOffset ) )
        for ( size_t l=0; l<uvLayers.size(); ++l )
        {
            if ( cornerCount * uvSize > uvLayers[ l ]->GetAvailableBytes() )
                continue;
            TFloatVector uv;
            for ( UInt64 c=0; c<cornerCount; ++c )
            {
                uv.push_back( file.ReadFloat32( uvLayers[ l ]->GetDataOffset() + c * uvSize + uvOffset ) );
                uv.push_back( 1.0f - file.ReadFloat32( uvLayers[ l ]->GetDataOffset() + c * uvSize + uvOffset + 4 ) );
            }
            data.uvSets.push_back( uv );
            data.uvNames.push_back( uvLayers[ l ]->GetName() );
        }

    const CBlendCustomDataLayer* custom = ldata.FindLayer( CBlendCustomData::TYPE_CUSTOMLOOPNORMAL );
    if ( GUCEF_NULL != custom && cornerCount * 4 <= custom->GetAvailableBytes() )
        for ( UInt64 i=0; i<cornerCount * 2; ++i )
            data.customNormals.push_back( (Int16) file.ReadSigned( custom->GetDataOffset() + i * 2, 2 ) );

    ReadColours( mesh, file, vdata, ldata, data );
    return true;
}

/** Up to Blender 2.62: triangles and quads */
bool
ReadTessfaceMesh( const CBlendStructView& mesh, const CBlendFile& file, const CBlendCustomData& vdata, const CBlendCustomData& edata, const CBlendCustomData& fdata, CMeshData& data )
{
    UInt32 faceSize = 0, v1 = 0, v2 = 0, v3 = 0, v4 = 0, matOffset = 0, flagOffset = 0;
    if ( !FieldOf( file, "MFace", "v1", faceSize, v1 ) || !FieldOf( file, "MFace", "v2", faceSize, v2 ) || !FieldOf( file, "MFace", "v3", faceSize, v3 ) ||
         !FieldOf( file, "MFace", "v4", faceSize, v4 ) || !FieldOf( file, "MFace", "mat_nr", faceSize, matOffset ) || !FieldOf( file, "MFace", "flag", faceSize, flagOffset ) )
        return false;
    const CArray faces = LegacyArray( mesh, file, fdata, CBlendCustomData::TYPE_MFACE, "mface", "MFace", faceSize );
    const UInt64 faceCount = (UInt64) FirstInt( mesh, "totface", GUCEF_NULL );
    if ( faceCount == 0 || !faces.Holds( faceCount ) || !ReadLegacyVertices( mesh, file, vdata, edata, data ) )
        return false;

    UInt32 tfaceSize = 0, uvOffset = 0;
    CArray tfaces;
    if ( FieldOf( file, "MTFace", "uv", tfaceSize, uvOffset ) )
    {
        tfaces = LegacyArray( mesh, file, fdata, CBlendCustomData::TYPE_MTFACE, "mtface", "MTFace", tfaceSize );
        if ( !tfaces.Holds( faceCount ) )
            tfaces = CArray();
    }

    TFloatVector uv;
    UInt32 cornerCount = 0;
    for ( UInt64 f=0; f<faceCount; ++f )
    {
        const UInt64 at = faces.At( f );
        const UInt32 corner[ 4 ] = { (UInt32) file.ReadUnsigned( at + v1, 4 ), (UInt32) file.ReadUnsigned( at + v2, 4 ), (UInt32) file.ReadUnsigned( at + v3, 4 ), (UInt32) file.ReadUnsigned( at + v4, 4 ) };
        const UInt32 size = 0 == corner[ 3 ] ? 3 : 4;                       // a fourth vertex 0 marks a triangle
        data.faceOffsets.push_back( cornerCount );
        data.faceSlots.push_back( (UInt32) file.ReadUnsigned( at + matOffset, 1 ) );
        data.faceIsSmooth.push_back( 0 != ( file.ReadUnsigned( at + flagOffset, 1 ) & (UInt64) FaceSmooth ) ? 1 : 0 );
        for ( UInt32 k=0; k<size; ++k )
        {
            data.cornerVerts.push_back( corner[ k ] );
            if ( tfaces.Holds( 1 ) )
            {
                uv.push_back( file.ReadFloat32( tfaces.At( f ) + uvOffset + k * 8 ) );
                uv.push_back( 1.0f - file.ReadFloat32( tfaces.At( f ) + uvOffset + k * 8 + 4 ) );
            }
        }
        cornerCount += size;
    }
    data.faceOffsets.push_back( cornerCount );
    data.cornerCount = cornerCount;
    if ( !uv.empty() )
    {
        data.uvSets.push_back( uv );
        data.uvNames.push_back( "UVMap" );
    }
    return true;
}

/** The triangles of a face as corner indices; the winding of the face is kept */
void
Triangulate( const CMeshData& data, UInt32 face, GEOMETRY::TFloat32PolygonTriangulator& triangulator, TUInt32Vector& triangles, bool& isBadFace )
{
    const UInt32 start = data.faceOffsets[ face ];
    const UInt32 size = data.faceOffsets[ face + 1 ] - start;
    if ( size < 3 )
        return;
    if ( 3 == size )
    {
        triangles.push_back( start );
        triangles.push_back( start + 1 );
        triangles.push_back( start + 2 );
        return;
    }

    typedef MATH::TFloat32Vector3D TVector;
    GUCEF::vector< TVector > points;
    for ( UInt32 i=0; i<size; ++i )
    {
        const UInt32 v = data.cornerVerts[ start + i ];
        points.push_back( TVector( data.positions[ v * 3 ], data.positions[ v * 3 + 1 ], data.positions[ v * 3 + 2 ] ) );
    }
    // the normal of the face (Newell) and a basis in its plane in which the winding is counter-clockwise
    TVector normal( 0.0f, 0.0f, 0.0f );
    for ( UInt32 i=0; i<size; ++i )
    {
        const TVector& a = points[ i ];
        const TVector& b = points[ ( i + 1 ) % size ];
        normal.x += ( a.y - b.y ) * ( a.z + b.z );
        normal.y += ( a.z - b.z ) * ( a.x + b.x );
        normal.z += ( a.x - b.x ) * ( a.y + b.y );
    }
    TVector unitNormal;
    if ( !normal.TryNormalize( unitNormal, 1.0e-20f ) )
    {
        isBadFace = true;
        for ( UInt32 i=1; i+1<size; ++i )
        {
            triangles.push_back( start );
            triangles.push_back( start + i );
            triangles.push_back( start + i + 1 );
        }
        return;
    }

    if ( 4 == size )
    {
        // the diagonal 0-2 unless that cuts the quad against its normal
        const TVector n012 = ( points[ 1 ] - points[ 0 ] ).Cross( points[ 2 ] - points[ 0 ] );
        const TVector n023 = ( points[ 2 ] - points[ 0 ] ).Cross( points[ 3 ] - points[ 0 ] );
        if ( n012.Dot( unitNormal ) > 0.0f && n023.Dot( unitNormal ) > 0.0f )
        {
            triangles.push_back( start ); triangles.push_back( start + 1 ); triangles.push_back( start + 2 );
            triangles.push_back( start ); triangles.push_back( start + 2 ); triangles.push_back( start + 3 );
        }
        else
        {
            triangles.push_back( start ); triangles.push_back( start + 1 ); triangles.push_back( start + 3 );
            triangles.push_back( start + 1 ); triangles.push_back( start + 2 ); triangles.push_back( start + 3 );
        }
        return;
    }

    const TVector axis = fabsf( unitNormal.x ) < 0.9f ? TVector( 1.0f, 0.0f, 0.0f ) : TVector( 0.0f, 1.0f, 0.0f );
    TVector u, v;
    unitNormal.Cross( axis ).TryNormalize( u, 1.0e-20f );
    v = unitNormal.Cross( u );
    GUCEF::vector< MATH::TFloat32Point2D > ring;
    for ( UInt32 i=0; i<size; ++i )
        ring.push_back( MATH::TFloat32Point2D( points[ i ].Dot( u ), points[ i ].Dot( v ) ) );
    GEOMETRY::TFloat32PolygonTriangulator::TIndexVector indices;
    const GEOMETRY::TTriangulationStatus status = triangulator.Triangulate( &ring[ 0 ], size, indices );
    if ( GEOMETRY::TRIANGULATION_OK != status )
        isBadFace = true;
    if ( indices.empty() )
    {
        for ( UInt32 i=1; i+1<size; ++i )
        {
            triangles.push_back( start );
            triangles.push_back( start + i );
            triangles.push_back( start + i + 1 );
        }
        return;
    }
    for ( size_t i=0; i<indices.size(); ++i )
        triangles.push_back( start + indices[ i ] );
}

}

/*-------------------------------------------------------------------------*/

bool
CBlendMeshReader::Read( const CBlendStructView& mesh, ASSETCONVERTER::CAssetMesh& out, GUCEF::vector< TUInt32Vector >* sourceVertices, GUCEF::vector< TUInt32Vector >* faceOfTriangle, CBlendMeshTopology* topology )
{GUCEF_TRACE;

    const CBlendFile& file = *mesh.GetFile();
    const CORE::CString idName = mesh.GetString( "id.name" );
    const CORE::CString name = idName.Length() > 2 ? CORE::CString( idName.C_String() + 2 ) : idName;
    out.name = name;

    CBlendCustomData vdata, edata, pdata, ldata, fdata;
    vdata.Read( mesh.Embedded( "vdata" ) );
    edata.Read( mesh.Embedded( "edata" ) );
    pdata.Read( mesh.Embedded( "pdata" ) );
    ldata.Read( mesh.Embedded( "ldata" ) );
    fdata.Read( mesh.Embedded( "fdata" ) );

    CMeshData data;
    const bool isRead = ReadAttributeMesh( mesh, file, vdata, edata, pdata, ldata, data ) ||
                        ( data = CMeshData(), ReadPolygonMesh( mesh, file, vdata, edata, pdata, ldata, data ) ) ||
                        ( data = CMeshData(), ReadTessfaceMesh( mesh, file, vdata, edata, fdata, data ) );
    if ( !isRead )
    {
        m_report.AddWarning( SourceName, name, "the mesh has no geometry in a layout that is read (attribute, polygon and tessellated meshes are; the attribute storage of Blender 5 is not)" );
        return false;
    }

    // the vertices of the faces have to exist
    const UInt32 vertCount = (UInt32) ( data.positions.size() / 3 );
    for ( size_t c=0; c<data.cornerVerts.size(); ++c )
        if ( data.cornerVerts[ c ] >= vertCount )
        {
            m_report.AddWarning( SourceName, name, "a face of the mesh uses vertex " + CORE::UInt32ToString( data.cornerVerts[ c ] ) + " and the mesh has " + CORE::UInt32ToString( vertCount ) + ": the mesh is skipped" );
            return false;
        }

    // the faces have to lie within the corners, and the streams of the faces and corners have to be as long as the faces and corners are many
    const UInt32 cornerTotal = (UInt32) data.cornerVerts.size();
    bool isConsistent = !data.faceOffsets.empty() && 0 == data.faceOffsets.front() && cornerTotal == data.faceOffsets.back();
    for ( size_t f=1; isConsistent && f<data.faceOffsets.size(); ++f )
        isConsistent = data.faceOffsets[ f ] >= data.faceOffsets[ f - 1 ];
    if ( !isConsistent )
    {
        m_report.AddWarning( SourceName, name, "the faces of the mesh do not fit the corners that it has: the mesh is skipped" );
        return false;
    }
    if ( GUCEF_NULL != topology )
        topology->Set( data.positions, data.faceOffsets, data.cornerVerts );
    const size_t faceTotal = data.faceOffsets.size() - 1;
    data.faceIsSmooth.resize( faceTotal, 0 );
    if ( !data.faceSlots.empty() )
        data.faceSlots.resize( faceTotal, 0 );
    for ( size_t s=0; s<data.uvSets.size(); ++s )
        data.uvSets[ s ].resize( (size_t) cornerTotal * 2, 0.0f );
    if ( !data.colours.empty() )
        data.colours.resize( (size_t) cornerTotal * 4, 1.0f );
    if ( data.customNormals.size() < (size_t) cornerTotal * 2 )
        data.customNormals.clear();

    // the shading that this version of Blender applied
    const bool isAutoSmoothVersion = file.GetVersion() < VersionWithoutAutoSmooth;
    const bool hasAutoSmooth = !isAutoSmoothVersion || 0 != ( mesh.GetInt( "flag" ) & MeshAutoSmooth );
    Float32 smoothAngle = 3.14159265f;
    if ( isAutoSmoothVersion && hasAutoSmooth && mesh.Has( "smoothresh" ) )
    {
        const CBlendField* field = mesh.FindField( "smoothresh" );
        const Float32 value = (Float32) mesh.GetFloat( "smoothresh" );
        smoothAngle = "float" == field->GetTypeName() ? value : MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( value );
    }
    // without auto smooth the sharp flags of the edges and the custom normals have no effect
    const TUInt32Vector noSharp;
    const GUCEF::vector< Int16 > noCustom;
    CBlendNormalCalculator::TFloatVector cornerNormals;
    CBlendNormalCalculator calculator;
    calculator.Calculate( data.positions, data.faceOffsets, data.cornerVerts, data.faceIsSmooth, hasAutoSmooth ? data.sharpEdges : noSharp, hasAutoSmooth ? smoothAngle : 3.14159265f,
                          hasAutoSmooth ? data.customNormals : noCustom, cornerNormals );

    if ( data.uvSets.size() > ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
        m_report.AddSkipped( SourceName, name, "the mesh has " + CORE::UInt32ToString( (UInt32) data.uvSets.size() ) + " UV maps and the model holds " + CORE::UInt32ToString( ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) + ": the others are left out" );

    // the triangles per slot
    const Int64 slotCount = mesh.GetInt( "totcol" );
    GEOMETRY::TFloat32PolygonTriangulator triangulator;
    const UInt32 faceCount = (UInt32) data.faceOffsets.size() - 1;
    GUCEF::vector< TUInt32Vector > triangles;
    GUCEF::vector< TUInt32Vector > triangleFaces;
    UInt32 badFaces = 0;
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        Int64 slot = data.faceSlots.empty() ? 0 : (Int32) data.faceSlots[ f ];
        if ( slot < 0 || ( slotCount > 0 && slot >= slotCount ) )
            slot = slotCount > 0 ? slotCount - 1 : 0;
        if ( (size_t) slot >= triangles.size() )
        {
            triangles.resize( (size_t) slot + 1 );
            triangleFaces.resize( (size_t) slot + 1 );
        }
        bool isBadFace = false;
        Triangulate( data, f, triangulator, triangles[ (size_t) slot ], isBadFace );
        triangleFaces[ (size_t) slot ].resize( triangles[ (size_t) slot ].size() / 3, f );
        if ( isBadFace )
            ++badFaces;
    }
    if ( badFaces > 0 )
        m_report.AddWarning( SourceName, name, CORE::UInt32ToString( badFaces ) + " face(s) of the mesh are degenerate or not simple: triangulated as well as possible" );

    const UInt32 uvCount = (UInt32) ( data.uvSets.size() < ASSETCONVERTER::CAssetSubMesh::MaxUvSets ? data.uvSets.size() : ASSETCONVERTER::CAssetSubMesh::MaxUvSets );
    for ( size_t slot=0; slot<triangles.size(); ++slot )
    {
        if ( triangles[ slot ].empty() )
            continue;
        ASSETCONVERTER::CAssetSubMesh sub;
        sub.m_materialIndex = (Int32) slot;
        // one vertex per vertex and set of corner attributes that the corners using it share
        GUCEF::vector< Int32 > firstVariant( vertCount, -1 );
        GUCEF::vector< Int32 > nextVariant;
        TUInt32Vector sourceCorner;
        for ( size_t i=0; i<triangles[ slot ].size(); ++i )
        {
            const UInt32 corner = triangles[ slot ][ i ];
            const UInt32 vertex = data.cornerVerts[ corner ];
            Int32 found = -1;
            for ( Int32 variant = firstVariant[ vertex ]; variant >= 0 && found < 0; variant = nextVariant[ variant ] )
            {
                const UInt32 other = sourceCorner[ variant ];
                bool isSame = 0 == memcmp( &cornerNormals[ (size_t) corner * 3 ], &cornerNormals[ (size_t) other * 3 ], 12 );
                for ( UInt32 s=0; s<uvCount && isSame; ++s )
                    isSame = 0 == memcmp( &data.uvSets[ s ][ (size_t) corner * 2 ], &data.uvSets[ s ][ (size_t) other * 2 ], 8 );
                if ( isSame && !data.colours.empty() )
                    isSame = 0 == memcmp( &data.colours[ (size_t) corner * 4 ], &data.colours[ (size_t) other * 4 ], 16 );
                if ( isSame )
                    found = variant;
            }
            if ( found < 0 )
            {
                found = (Int32) sourceCorner.size();
                nextVariant.push_back( firstVariant[ vertex ] );
                firstVariant[ vertex ] = found;
                sourceCorner.push_back( corner );
                for ( UInt32 c=0; c<3; ++c )
                {
                    sub.m_positions.push_back( data.positions[ (size_t) vertex * 3 + c ] );
                    sub.m_normals.push_back( cornerNormals[ (size_t) corner * 3 + c ] );
                }
                for ( UInt32 s=0; s<uvCount; ++s )
                {
                    sub.m_uvSets[ s ].push_back( data.uvSets[ s ][ (size_t) corner * 2 ] );
                    sub.m_uvSets[ s ].push_back( data.uvSets[ s ][ (size_t) corner * 2 + 1 ] );
                }
                if ( !data.colours.empty() )
                    for ( UInt32 c=0; c<4; ++c )
                        sub.m_colours.push_back( data.colours[ (size_t) corner * 4 + c ] );
            }
            sub.m_indices.push_back( (UInt32) found );
        }
        out.subMeshes.push_back( sub );
        if ( GUCEF_NULL != faceOfTriangle )
            faceOfTriangle->push_back( triangleFaces[ slot ] );
        if ( GUCEF_NULL != sourceVertices )
        {
            sourceVertices->push_back( TUInt32Vector() );
            for ( size_t v=0; v<sourceCorner.size(); ++v )
                sourceVertices->back().push_back( data.cornerVerts[ sourceCorner[ v ] ] );
        }
    }
    return !out.subMeshes.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
