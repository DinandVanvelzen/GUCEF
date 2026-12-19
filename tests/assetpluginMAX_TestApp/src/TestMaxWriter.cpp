/*
 *  assetpluginMAX_TestApp: writers of synthetic 3ds Max files: chunks, objects and the compound file around them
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "assetpluginMAX_Ids.h"
#include "TestMaxCfbWriter.h"
#include "TestMaxWriter.h"

using namespace GUCEF::ASSETPLUGIN::MAX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt16 ChunkNodeUnknown = 0x09CE;

void
PutLE( UInt8* p, UInt64 value, UInt32 bytes )
{
    for ( UInt32 b=0; b<bytes; ++b )
        p[ b ] = (UInt8) ( ( value >> ( 8 * b ) ) & 0xFF );
}

}

/*-------------------------------------------------------------------------*/

CTestMaxBytes::CTestMaxBytes( void )
    : m_buffer()
{
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::U16( UInt16 value )
{
    UInt8 bytes[ 2 ];
    PutLE( bytes, value, 2 );
    m_buffer.Append( bytes, 2 );
    return *this;
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::U32( UInt32 value )
{
    UInt8 bytes[ 4 ];
    PutLE( bytes, value, 4 );
    m_buffer.Append( bytes, 4 );
    return *this;
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::I32( Int32 value )
{
    return U32( (UInt32) value );
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::F32( Float32 value )
{
    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    return U32( bits );
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::F32s( const Float32* values, UInt32 count )
{
    for ( UInt32 v=0; v<count; ++v )
        F32( values[ v ] );
    return *this;
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::Zeros( UInt32 count )
{
    for ( UInt32 z=0; z<count; ++z )
        m_buffer.Append( "\0", 1 );
    return *this;
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::Raw( const UInt8* bytes, UInt32 count )
{
    m_buffer.Append( bytes, count );
    return *this;
}

/*-------------------------------------------------------------------------*/

CTestMaxBytes&
CTestMaxBytes::Utf16( const CORE::CString& text, bool withNul )
{
    // the test texts are ASCII: one unit per byte
    for ( UInt32 c=0; c<text.Length(); ++c )
        U16( (UInt16) (UInt8) text[ c ] );
    if ( withNul )
        U16( 0 );
    return *this;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CTestMaxBytes::GetBuffer( void ) const
{
    return m_buffer;
}

/*-------------------------------------------------------------------------*/

CTestMaxChunk::CTestMaxChunk( void )
    : id( 0 )
    , isContainer( false )
    , data()
    , children()
{
}

/*-------------------------------------------------------------------------*/

CTestMaxChunk
CTestMaxChunk::Leaf( UInt16 chunkId, const CTestMaxBytes& bytes )
{
    CTestMaxChunk chunk;
    chunk.id = chunkId;
    chunk.data = bytes.GetBuffer();
    return chunk;
}

/*-------------------------------------------------------------------------*/

CTestMaxChunk
CTestMaxChunk::Container( UInt16 chunkId )
{
    CTestMaxChunk chunk;
    chunk.id = chunkId;
    chunk.isContainer = true;
    return chunk;
}

/*-------------------------------------------------------------------------*/

CTestMaxChunk&
CTestMaxChunk::Add( const CTestMaxChunk& child )
{
    isContainer = true;
    children.push_back( child );
    return children.back();
}

/*-------------------------------------------------------------------------*/

CTestMaxChunk*
CTestMaxChunk::FindChild( UInt16 chunkId )
{
    for ( size_t c=0; c<children.size(); ++c )
        if ( children[ c ].id == chunkId )
            return &children[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxChunk::Serialize( CORE::CDynamicBuffer& out, bool longHeader ) const
{
    // the children first, so that the size is known
    CORE::CDynamicBuffer body;
    if ( isContainer )
    {
        for ( size_t c=0; c<children.size(); ++c )
            children[ c ].Serialize( body, longHeader );
    }
    else
    {
        body = data;
    }
    const UInt32 headerSize = longHeader ? 14 : 6;
    const UInt64 size = headerSize + body.GetDataSize();
    UInt8 header[ 14 ];
    PutLE( header, id, 2 );
    if ( longHeader )
    {
        PutLE( header + 2, 0, 4 );
        PutLE( header + 6, size | ( isContainer ? ( (UInt64) 1 << 63 ) : 0 ), 8 );
    }
    else
    {
        PutLE( header + 2, size | ( isContainer ? 0x80000000ULL : 0 ), 4 );
    }
    out.Append( header, headerSize );
    if ( body.GetDataSize() > 0 )
        out.Append( body.GetConstBufferPtr(), body.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

CTestMaxChannelSpec::CTestMaxChannelSpec( void )
    : channel( 1 )
    , values()
    , faces()
{
}

/*-------------------------------------------------------------------------*/

CTestMaxPolySpec::CTestMaxPolySpec( void )
    : positions()
    , polygons()
    , smoothingGroups()
    , materialIds()
    , diagonals()
    , channels()
    , writeUnknownWord( false )
{
}

/*-------------------------------------------------------------------------*/

void
CTestMaxPolySpec::AddVertex( Float32 x, Float32 y, Float32 z )
{
    positions.push_back( x );
    positions.push_back( y );
    positions.push_back( z );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxPolySpec::AddPolygon( const UInt32* vertices, UInt32 count, UInt32 smoothing, UInt16 materialId )
{
    polygons.push_back( vector< UInt32 >( vertices, vertices + count ) );
    smoothingGroups.push_back( smoothing );
    materialIds.push_back( materialId );
    vector< UInt32 > none;
    // a quad is cut along its first diagonal, a larger polygon has no diagonals unless the test sets them
    if ( 4 == count )
    {
        none.push_back( 0 );
        none.push_back( 2 );
    }
    diagonals.push_back( none );
}

/*-------------------------------------------------------------------------*/

CTestMaxMeshSpec::CTestMaxMeshSpec( void )
    : positions()
    , faces()
    , smoothingGroups()
    , materialIds()
    , edgeFlags()
    , channels()
    , normals()
    , normalFaces()
    , explicitNormals()
    , writeLegacyTextureVertices( false )
{
}

/*-------------------------------------------------------------------------*/

void
CTestMaxMeshSpec::AddVertex( Float32 x, Float32 y, Float32 z )
{
    positions.push_back( x );
    positions.push_back( y );
    positions.push_back( z );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxMeshSpec::AddFace( UInt32 v0, UInt32 v1, UInt32 v2, UInt32 smoothing, UInt16 materialId )
{
    faces.push_back( v0 );
    faces.push_back( v1 );
    faces.push_back( v2 );
    smoothingGroups.push_back( smoothing );
    materialIds.push_back( materialId );
    edgeFlags.push_back( 7 );
}

/*-------------------------------------------------------------------------*/

CTestMaxPlacementSpec::CTestMaxPlacementSpec( void )
    : channel( 1 )
    , offsetU( 0.0f )
    , offsetV( 0.0f )
    , tilingU( 1.0f )
    , tilingV( 1.0f )
    , angle( 0.0f )
{
}

/*-------------------------------------------------------------------------*/

CTestMaxBuilder::CTestMaxBuilder( void )
    : m_longHeaders( false )
    , m_objectListId( ChunkObjectList )
    , m_gzip( false )
    , m_assetVersion2( false )
    , m_classes()
    , m_objects()
    , m_assets()
{
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetLongHeaders( bool longHeaders )
{
    m_longHeaders = longHeaders;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetObjectListId( UInt16 id )
{
    m_objectListId = id;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetGzipStreams( bool gzip )
{
    m_gzip = gzip;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetAssetRecordVersion2( bool version2 )
{
    m_assetVersion2 = version2;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMaxBuilder::EnsureClass( const CORE::CString& name, UInt32 superClass, UInt32 classIdA, UInt32 classIdB )
{
    for ( size_t c=0; c<m_classes.size(); ++c )
        if ( m_classes[ c ].name == name && m_classes[ c ].superClass == superClass && m_classes[ c ].classIdA == classIdA && m_classes[ c ].classIdB == classIdB )
            return (UInt32) c;
    CClassEntry entry;
    entry.name = name;
    entry.superClass = superClass;
    entry.classIdA = classIdA;
    entry.classIdB = classIdB;
    m_classes.push_back( entry );
    return (UInt32) m_classes.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddObject( UInt32 classIndex )
{
    m_objects.push_back( CTestMaxChunk::Container( (UInt16) classIndex ) );
    return (Int32) m_objects.size() - 1;
}

/*-------------------------------------------------------------------------*/

CTestMaxChunk&
CTestMaxBuilder::GetObject( Int32 object )
{
    return m_objects[ (size_t) object ];
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetReferences( Int32 object, const vector< Int32 >& references )
{
    CTestMaxBytes bytes;
    for ( size_t r=0; r<references.size(); ++r )
        bytes.I32( references[ r ] );
    GetObject( object ).Add( CTestMaxChunk::Leaf( ChunkReferenceList, bytes ) );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetSparseReferences( Int32 object, UInt32 slotCount, const vector< Int32 >& slots, const vector< Int32 >& references )
{
    CTestMaxBytes bytes;
    bytes.U32( slotCount );
    for ( size_t r=0; r<references.size(); ++r )
        bytes.I32( slots[ r ] ).I32( references[ r ] );
    GetObject( object ).Add( CTestMaxChunk::Leaf( ChunkReferenceSlots, bytes ) );
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddRoot( void )
{
    const Int32 root = AddObject( EnsureClass( "RootNode", SuperClassNode, 2, 0 ) );
    SetSparseReferences( root, 16, vector< Int32 >(), vector< Int32 >() );
    return root;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddFloatController( Float32 value, bool withKeys )
{
    const Int32 controller = AddObject( EnsureClass( "Bezier Float", SuperClassFloatController, ClassBezierFloatA, 0 ) );
    SetSparseReferences( controller, 2, vector< Int32 >(), vector< Int32 >() );
    GetObject( controller ).Add( CTestMaxChunk::Leaf( ChunkControllerValue, CTestMaxBytes().F32( value ) ) );
    if ( withKeys )
        GetObject( controller ).Add( CTestMaxChunk::Leaf( 0x2503, CTestMaxBytes().U32( 2 ).F32( 0.0f ).F32( 1.0f ) ) );
    return controller;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddTransformController( const Float32* position, const Float32* euler, const Float32* scale, bool keyedPosition )
{
    vector< Int32 > axes;
    for ( UInt32 a=0; a<3; ++a )
        axes.push_back( AddFloatController( position[ a ], keyedPosition && 0 == a ) );
    const Int32 positionController = AddObject( EnsureClass( "Position XYZ", SuperClassPositionController, ClassPositionXyzA, ClassPositionXyzB ) );
    SetReferences( positionController, axes );

    axes.clear();
    for ( UInt32 a=0; a<3; ++a )
        axes.push_back( AddFloatController( euler[ a ], false ) );
    const Int32 rotationController = AddObject( EnsureClass( "Euler XYZ", SuperClassRotationController, ClassEulerXyzA, 0 ) );
    SetReferences( rotationController, axes );

    const Int32 scaleController = AddObject( EnsureClass( "Bezier Scale", SuperClassScaleController, ClassBezierScaleA, 0 ) );
    SetSparseReferences( scaleController, 2, vector< Int32 >(), vector< Int32 >() );
    const Float32 axesQuaternion[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GetObject( scaleController ).Add( CTestMaxChunk::Leaf( ChunkControllerScaleValue, CTestMaxBytes().F32s( scale, 3 ).F32s( axesQuaternion, 4 ) ) );

    vector< Int32 > parts;
    parts.push_back( positionController );
    parts.push_back( rotationController );
    parts.push_back( scaleController );
    const Int32 prs = AddObject( EnsureClass( "Position/Rotation/Scale", SuperClassPrsController, ClassPrsControllerA, 0 ) );
    SetReferences( prs, parts );
    return prs;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddNode( const CORE::CString& name, Int32 parent, Int32 controller, Int32 geometry, Int32 material )
{
    const Int32 node = AddObject( EnsureClass( "Node", SuperClassNode, ClassNodeA, ClassNodeB ) );
    vector< Int32 > slots;
    vector< Int32 > references;
    if ( controller >= 0 )
    {
        slots.push_back( (Int32) NodeSlotTransform );
        references.push_back( controller );
    }
    if ( geometry >= 0 )
    {
        slots.push_back( (Int32) NodeSlotObject );
        references.push_back( geometry );
    }
    if ( material >= 0 )
    {
        slots.push_back( (Int32) NodeSlotMaterial );
        references.push_back( material );
    }
    SetSparseReferences( node, 16, slots, references );
    CTestMaxChunk& object = GetObject( node );
    object.Add( CTestMaxChunk::Leaf( ChunkNodeUnknown, CTestMaxBytes().U32( 700 ) ) );
    object.Add( CTestMaxChunk::Leaf( ChunkNodeParent, CTestMaxBytes().U32( (UInt32) parent ).U32( 0 ) ) );
    object.Add( CTestMaxChunk::Leaf( ChunkNodeName, CTestMaxBytes().Utf16( name, false ) ) );
    const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
    const Float32 identity[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
    object.Add( CTestMaxChunk::Leaf( ChunkNodeOffsetPosition, CTestMaxBytes().F32s( zero, 3 ) ) );
    object.Add( CTestMaxChunk::Leaf( ChunkNodeOffsetRotation, CTestMaxBytes().F32s( identity, 4 ) ) );
    object.Add( CTestMaxChunk::Leaf( ChunkNodeOffsetScale, CTestMaxBytes().F32s( one, 3 ).F32s( identity, 4 ) ) );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::SetNodeOffsetPosition( Int32 node, const Float32* position )
{
    CTestMaxChunk* chunk = GetObject( node ).FindChild( ChunkNodeOffsetPosition );
    if ( GUCEF_NULL != chunk )
        chunk->data = CTestMaxBytes().F32s( position, 3 ).GetBuffer();
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddEditablePoly( const CTestMaxPolySpec& spec )
{
    const Int32 poly = AddObject( EnsureClass( "Editable Poly", SuperClassGeometry, ClassEditablePolyA, ClassEditablePolyB ) );
    SetReferences( poly, vector< Int32 >() );
    CTestMaxChunk mesh = CTestMaxChunk::Container( ChunkPolyMesh );

    const UInt32 vertexCount = (UInt32) spec.positions.size() / 3;
    CTestMaxBytes vertices;
    vertices.U32( vertexCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
        vertices.U32( 0 ).F32s( &spec.positions[ (size_t) v * 3 ], 3 );
    mesh.Add( CTestMaxChunk::Leaf( ChunkPolyVertices, vertices ) );
    mesh.Add( CTestMaxChunk::Leaf( ChunkPolyEdges, CTestMaxBytes().U32( 0 ) ) );

    CTestMaxBytes polygons;
    polygons.U32( (UInt32) spec.polygons.size() );
    for ( size_t p=0; p<spec.polygons.size(); ++p )
    {
        const vector< UInt32 >& corners = spec.polygons[ p ];
        const vector< UInt32 > noDiagonals;
        const vector< UInt32 >& diagonals = p < spec.diagonals.size() ? spec.diagonals[ p ] : noDiagonals;
        UInt16 flags = PolyFlagSmoothingGroups | PolyFlagMaterialId;
        if ( !diagonals.empty() )
            flags |= PolyFlagDiagonals;
        if ( spec.writeUnknownWord && 0 == p )
            flags |= PolyFlagUnknownWord;
        polygons.U32( (UInt32) corners.size() );
        for ( size_t c=0; c<corners.size(); ++c )
            polygons.U32( corners[ c ] );
        polygons.U16( flags );
        polygons.U32( p < spec.smoothingGroups.size() ? spec.smoothingGroups[ p ] : 0 );
        polygons.U16( p < spec.materialIds.size() ? spec.materialIds[ p ] : 0 );
        if ( 0 != ( flags & PolyFlagUnknownWord ) )
            polygons.U32( 0xDEADBEEF );
        for ( size_t d=0; d<diagonals.size(); ++d )
            polygons.U32( diagonals[ d ] );
    }
    mesh.Add( CTestMaxChunk::Leaf( ChunkPolyPolygons, polygons ) );

    for ( size_t c=0; c<spec.channels.size(); ++c )
    {
        const CTestMaxChannelSpec& channel = spec.channels[ c ];
        mesh.Add( CTestMaxChunk::Leaf( ChunkPolyMapChannelIndex, CTestMaxBytes().I32( channel.channel ) ) );
        CTestMaxBytes values;
        values.U32( (UInt32) channel.values.size() / 3 );
        for ( size_t v=0; v<channel.values.size(); ++v )
            values.F32( channel.values[ v ] );
        mesh.Add( CTestMaxChunk::Leaf( ChunkPolyMapVertices, values ) );
        CTestMaxBytes faces;
        for ( size_t p=0; p<channel.faces.size(); ++p )
        {
            faces.U32( (UInt32) channel.faces[ p ].size() );
            for ( size_t k=0; k<channel.faces[ p ].size(); ++k )
                faces.U32( channel.faces[ p ][ k ] );
        }
        mesh.Add( CTestMaxChunk::Leaf( ChunkPolyMapFaces, faces ) );
    }
    GetObject( poly ).Add( mesh );
    return poly;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddEditableMesh( const CTestMaxMeshSpec& spec )
{
    const Int32 object = AddObject( EnsureClass( "Editable Mesh", SuperClassGeometry, ClassEditableMeshA, ClassEditableMeshB ) );
    SetReferences( object, vector< Int32 >() );
    CTestMaxChunk mesh = CTestMaxChunk::Container( ChunkPolyMesh );
    mesh.Add( CTestMaxChunk::Leaf( 0x0906, CTestMaxBytes().U32( 2 ) ) );
    mesh.Add( CTestMaxChunk::Leaf( 0x0908, CTestMaxBytes().F32( 10.0f ) ) );

    const UInt32 vertexCount = (UInt32) spec.positions.size() / 3;
    CTestMaxBytes vertices;
    vertices.U32( vertexCount ).F32s( vertexCount > 0 ? &spec.positions[ 0 ] : GUCEF_NULL, vertexCount * 3 );
    mesh.Add( CTestMaxChunk::Leaf( ChunkMeshVertices, vertices ) );

    const UInt32 faceCount = (UInt32) spec.faces.size() / 3;
    CTestMaxBytes faces;
    faces.U32( faceCount );
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        const UInt32 edges = f < spec.edgeFlags.size() ? spec.edgeFlags[ f ] : 7;
        const UInt32 material = f < spec.materialIds.size() ? spec.materialIds[ f ] : 0;
        faces.U32( spec.faces[ f * 3 ] ).U32( spec.faces[ f * 3 + 1 ] ).U32( spec.faces[ f * 3 + 2 ] );
        faces.U32( f < spec.smoothingGroups.size() ? spec.smoothingGroups[ f ] : 0 );
        faces.U32( edges | ( material << MeshFaceMaterialShift ) );
    }
    mesh.Add( CTestMaxChunk::Leaf( ChunkMeshFaces, faces ) );

    // the legacy texture vertex chunks hold a single number in the files that were read
    CTestMaxBytes legacy;
    legacy.U32( 0 );
    if ( spec.writeLegacyTextureVertices )
        legacy.U32( 1 );
    mesh.Add( CTestMaxChunk::Leaf( ChunkMeshTextureVertices, legacy ) );
    mesh.Add( CTestMaxChunk::Leaf( ChunkMeshTextureFaces, CTestMaxBytes().U32( 0 ) ) );
    mesh.Add( CTestMaxChunk::Leaf( 0x092A, CTestMaxBytes().U32( 1 ) ) );
    if ( !spec.channels.empty() )
    {
        Int32 highest = 0;
        for ( size_t c=0; c<spec.channels.size(); ++c )
            if ( spec.channels[ c ].channel > highest )
                highest = spec.channels[ c ].channel;
        mesh.Add( CTestMaxChunk::Leaf( ChunkMeshMapChannelCount, CTestMaxBytes().U32( (UInt32) highest + 1 ) ) );
    }
    for ( size_t c=0; c<spec.channels.size(); ++c )
    {
        const CTestMaxChannelSpec& channel = spec.channels[ c ];
        mesh.Add( CTestMaxChunk::Leaf( ChunkMeshMapChannel, CTestMaxBytes().I32( channel.channel ) ) );
        mesh.Add( CTestMaxChunk::Leaf( ChunkMeshMapChannelFlags, CTestMaxBytes().U32( 1 ) ) );
        CTestMaxBytes values;
        values.U32( (UInt32) channel.values.size() / 3 );
        for ( size_t v=0; v<channel.values.size(); ++v )
            values.F32( channel.values[ v ] );
        mesh.Add( CTestMaxChunk::Leaf( ChunkMeshMapVertices, values ) );
        CTestMaxBytes mapFaces;
        mapFaces.U32( (UInt32) channel.faces.size() );
        for ( size_t p=0; p<channel.faces.size(); ++p )
            for ( size_t k=0; k<channel.faces[ p ].size(); ++k )
                mapFaces.U32( channel.faces[ p ][ k ] );
        mesh.Add( CTestMaxChunk::Leaf( ChunkMeshMapFaces, mapFaces ) );
    }

    if ( !spec.normals.empty() )
    {
        const UInt32 normalCount = (UInt32) spec.normals.size() / 3;
        CTestMaxChunk normals = CTestMaxChunk::Container( ChunkMeshNormalSpec );
        normals.Add( CTestMaxChunk::Leaf( ChunkNormalSpecVersion, CTestMaxBytes().U32( 1 ) ) );
        normals.Add( CTestMaxChunk::Leaf( ChunkNormalSpecFlags, CTestMaxBytes().U32( 11 ) ) );
        CTestMaxBytes values;
        values.U32( normalCount ).F32s( &spec.normals[ 0 ], normalCount * 3 );
        normals.Add( CTestMaxChunk::Leaf( ChunkNormalSpecNormals, values ) );
        CTestMaxChunk flags = CTestMaxChunk::Container( ChunkNormalSpecExplicit );
        CTestMaxBytes bits;
        bits.U32( normalCount );
        for ( UInt32 w=0; w<( normalCount + 7 ) / 8; ++w )
        {
            UInt32 byte = 0;
            for ( UInt32 b=0; b<8 && w * 8 + b < normalCount; ++b )
                if ( w * 8 + b >= spec.explicitNormals.size() || spec.explicitNormals[ w * 8 + b ] )
                    byte |= 1u << b;
            const UInt8 packed = (UInt8) byte;
            bits.Raw( &packed, 1 );
        }
        flags.Add( CTestMaxChunk::Leaf( ChunkNormalSpecBits, bits ) );
        normals.Add( flags );
        normals.Add( CTestMaxChunk::Leaf( ChunkNormalSpecFaceCount, CTestMaxBytes().U32( faceCount ) ) );
        for ( UInt32 f=0; f<faceCount; ++f )
        {
            normals.Add( CTestMaxChunk::Leaf( ChunkNormalSpecFaceIndex, CTestMaxBytes().U32( f ) ) );
            CTestMaxChunk face = CTestMaxChunk::Container( ChunkNormalSpecFace );
            face.Add( CTestMaxChunk::Leaf( ChunkNormalSpecCorners, CTestMaxBytes().U32( spec.normalFaces[ f * 3 ] ).U32( spec.normalFaces[ f * 3 + 1 ] ).U32( spec.normalFaces[ f * 3 + 2 ] ) ) );
            face.Add( CTestMaxChunk::Leaf( ChunkNormalSpecFaceFlags, CTestMaxBytes().U32( 7 ) ) );
            normals.Add( face );
        }
        mesh.Add( normals );
    }
    GetObject( object ).Add( mesh );
    return object;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddOtherObject( const CORE::CString& className, UInt32 superClass, UInt32 classIdA )
{
    const Int32 object = AddObject( EnsureClass( className, superClass, classIdA, 0 ) );
    SetReferences( object, vector< Int32 >() );
    return object;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddDerivedObject( Int32 baseObject, const CORE::CString& modifierName )
{
    const Int32 modifier = AddOtherObject( modifierName, SuperClassModifier, 0x7777 );
    const Int32 derived = AddObject( ChunkDerivedObject );
    vector< Int32 > references;
    references.push_back( modifier );
    references.push_back( baseObject );
    SetReferences( derived, references );
    return derived;
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
CTestMaxBuilder::Parameter( UInt16 id, UInt16 type, const Float32* values, UInt32 count )
{
    // the identifier, the type, 11 bytes of flags and the value
    CTestMaxBytes bytes;
    bytes.U16( id ).U16( type ).Zeros( 11 ).F32s( values, count );
    return bytes.GetBuffer();
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
CTestMaxBuilder::ParameterInt( UInt16 id, Int32 value )
{
    CTestMaxBytes bytes;
    bytes.U16( id ).U16( 1 ).Zeros( 11 ).I32( value );
    return bytes.GetBuffer();
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddParamBlock2( UInt32 descriptor, UInt16 blockIndex, const vector< CORE::CDynamicBuffer >& parameters )
{
    const Int32 block = AddObject( EnsureClass( "ParamBlock2", SuperClassParamBlock2, 0x82, 0 ) );
    SetReferences( block, vector< Int32 >( 1, -1 ) );
    CTestMaxChunk& object = GetObject( block );
    object.Add( CTestMaxChunk::Leaf( ChunkParamBlock2Header, CTestMaxBytes().U32( descriptor ).U16( blockIndex ).U16( 0x4000 ).U32( 0x006590 ) ) );
    for ( size_t p=0; p<parameters.size(); ++p )
    {
        CTestMaxChunk parameter;
        parameter.id = ChunkParamBlock2Param;
        parameter.data = parameters[ p ];
        object.Add( parameter );
    }
    return block;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddStandardMaterial( const CORE::CString& name, const Float32* diffuse, Float32 opacity, bool twoSided, Int32 diffuseBitmap )
{
    // the shader holds the colours
    vector< CORE::CDynamicBuffer > shaderParameters;
    shaderParameters.push_back( Parameter( (UInt16) ShaderDiffuse, 2, diffuse, 3 ) );
    const Float32 amount = 0.0f;
    shaderParameters.push_back( Parameter( (UInt16) ShaderSelfIllumAmount, 6, &amount, 1 ) );
    shaderParameters.push_back( Parameter( (UInt16) ShaderSpecularLevel, 6, &amount, 1 ) );
    shaderParameters.push_back( Parameter( (UInt16) ShaderGlossiness, 6, &amount, 1 ) );
    const Int32 shaderBlock = AddParamBlock2( 0x0E, 0, shaderParameters );
    const Int32 shader = AddObject( EnsureClass( "Blinn", SuperClassShader, ClassBlinnShaderA, 0 ) );
    SetReferences( shader, vector< Int32 >( 1, shaderBlock ) );

    vector< CORE::CDynamicBuffer > basicParameters;
    basicParameters.push_back( ParameterInt( (UInt16) StdMaterialTwoSided, twoSided ? 1 : 0 ) );
    const Int32 basic = AddParamBlock2( StdMaterialDescriptor, (UInt16) StdMaterialBlockBasic, basicParameters );
    vector< CORE::CDynamicBuffer > extendedParameters;
    extendedParameters.push_back( Parameter( (UInt16) StdMaterialOpacity, 6, &opacity, 1 ) );
    const Int32 extended = AddParamBlock2( StdMaterialDescriptor, (UInt16) StdMaterialBlockExtended, extendedParameters );

    Int32 texmaps = -1;
    if ( diffuseBitmap >= 0 )
    {
        texmaps = AddObject( EnsureClass( "Texmaps", SuperClassTexmapSet, ClassTexmapSetA, 0 ) );
        vector< Int32 > slots( 1, (Int32) ( TexmapDiffuse * 2 + 1 ) );
        SetSparseReferences( texmaps, 48, slots, vector< Int32 >( 1, diffuseBitmap ) );
    }

    const Int32 material = AddObject( EnsureClass( "Standard (Legacy)", SuperClassMaterial, ClassStandardMaterialA, 0 ) );
    vector< Int32 > references;
    references.push_back( -1 );
    references.push_back( texmaps );
    references.push_back( shader );
    references.push_back( basic );
    references.push_back( extended );
    SetReferences( material, references );
    CTestMaxChunk info = CTestMaxChunk::Container( ChunkMaterialInfo );
    info.Add( CTestMaxChunk::Leaf( ChunkMaterialName, CTestMaxBytes().Utf16( name, true ) ) );
    GetObject( material ).Add( info );
    return material;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddMultiMaterial( const CORE::CString& name, const vector< Int32 >& ids, const vector< Int32 >& subMaterials )
{
    // the material ids are an array parameter: the count, then a marker byte and the value of each element
    CTestMaxBytes idArray;
    idArray.U16( (UInt16) MultiMaterialIds ).U16( 0x0108 ).Zeros( 11 ).U32( (UInt32) ids.size() );
    for ( size_t i=0; i<ids.size(); ++i )
        idArray.Raw( reinterpret_cast< const UInt8* >( "\x40" ), 1 ).I32( ids[ i ] );
    vector< CORE::CDynamicBuffer > parameters( 1, idArray.GetBuffer() );
    const Int32 block = AddParamBlock2( 0x0F, 0, parameters );

    const Int32 material = AddObject( EnsureClass( "Multi/Sub-Object", SuperClassMaterial, ClassMultiMaterialA, 0 ) );
    vector< Int32 > references( 1, block );
    references.insert( references.end(), subMaterials.begin(), subMaterials.end() );
    SetReferences( material, references );
    CTestMaxChunk info = CTestMaxChunk::Container( ChunkMaterialInfo );
    info.Add( CTestMaxChunk::Leaf( ChunkMaterialName, CTestMaxBytes().Utf16( name, true ) ) );
    GetObject( material ).Add( info );
    return material;
}

/*-------------------------------------------------------------------------*/

Int32
CTestMaxBuilder::AddBitmap( const UInt8* identifier, const CTestMaxPlacementSpec& placement )
{
    // the Placement: the map channel and a parameter block with offset, tiling and angle
    const Float32 values[ 7 ] = { placement.offsetU, placement.offsetV, placement.tilingU, placement.tilingV, 0.0f, 0.0f, placement.angle };
    const Int32 placementBlock = AddObject( EnsureClass( "ParamBlock", SuperClassParamBlock, 0x8, 0 ) );
    SetReferences( placementBlock, vector< Int32 >() );
    CTestMaxChunk& block = GetObject( placementBlock );
    block.Add( CTestMaxChunk::Leaf( 0x0001, CTestMaxBytes().U32( 7 ) ) );
    for ( UInt32 v=0; v<7; ++v )
    {
        CTestMaxChunk entry = CTestMaxChunk::Container( ChunkParamBlock1Param );
        entry.Add( CTestMaxChunk::Leaf( ChunkParamBlock1Index, CTestMaxBytes().U32( v ) ) );
        entry.Add( CTestMaxChunk::Leaf( ChunkParamBlock1ValueFloat, CTestMaxBytes().F32( values[ v ] ) ) );
        block.Add( entry );
    }
    const Int32 placementObject = AddObject( EnsureClass( "Placement", SuperClassUvGen, ClassPlacementA, ClassPlacementB ) );
    SetReferences( placementObject, vector< Int32 >( 1, placementBlock ) );
    GetObject( placementObject ).Add( CTestMaxChunk::Leaf( ChunkUvGenMapChannel, CTestMaxBytes().U32( placement.channel ) ) );

    // the parameter block of the Bitmap holds the asset identifier of its file
    const Int32 bitmapBlock = AddParamBlock2( 0x0D, 0, vector< CORE::CDynamicBuffer >() );
    CTestMaxChunk asset = CTestMaxChunk::Container( ChunkBitmapAssetContainer );
    asset.Add( CTestMaxChunk::Leaf( ChunkBitmapAssetId, CTestMaxBytes().Raw( identifier, 16 ) ) );
    CTestMaxChunk wrapper = CTestMaxChunk::Container( 0x0003 );
    wrapper.Add( CTestMaxChunk::Leaf( 0x1201, CTestMaxBytes().Zeros( 8 ) ) );
    wrapper.Add( asset );
    GetObject( bitmapBlock ).Add( wrapper );

    const Int32 bitmap = AddObject( EnsureClass( "Bitmap", SuperClassTexmap, ClassBitmapA, 0 ) );
    vector< Int32 > references;
    references.push_back( placementObject );
    references.push_back( bitmapBlock );
    SetReferences( bitmap, references );
    return bitmap;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::MakeIdentifier( UInt8 seed, UInt8* identifier )
{
    for ( UInt32 b=0; b<16; ++b )
        identifier[ b ] = (UInt8) ( seed * 17 + b * 5 + 1 );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::AddAssetRecord( const UInt8* identifier, const CORE::CString& path, const CORE::CString& savedPath )
{
    CTestMaxBytes record;
    record.Raw( identifier, 16 );
    const CORE::CString texts[ 3 ] = { "Bitmap", path, savedPath };
    for ( UInt32 t=0; t<( m_assetVersion2 ? 2U : 3U ); ++t )
        record.U32( texts[ t ].Length() ).Utf16( texts[ t ], true );
    m_assets.Append( record.GetBuffer().GetConstBufferPtr(), record.GetBuffer().GetDataSize() );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::BuildScene( CORE::CDynamicBuffer& stream ) const
{
    CTestMaxChunk list = CTestMaxChunk::Container( m_objectListId );
    for ( size_t o=0; o<m_objects.size(); ++o )
        list.Add( m_objects[ o ] );
    stream.Clear();
    list.Serialize( stream, m_longHeaders );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxBuilder::BuildClassDirectory( CORE::CDynamicBuffer& stream ) const
{
    stream.Clear();
    for ( size_t c=0; c<m_classes.size(); ++c )
    {
        CTestMaxChunk entry = CTestMaxChunk::Container( ChunkClassContainer );
        entry.Add( CTestMaxChunk::Leaf( ChunkClassIds, CTestMaxBytes().I32( -1 ).U32( m_classes[ c ].classIdA ).U32( m_classes[ c ].classIdB ).U32( m_classes[ c ].superClass ) ) );
        entry.Add( CTestMaxChunk::Leaf( ChunkClassName, CTestMaxBytes().Utf16( m_classes[ c ].name, true ) ) );
        entry.Serialize( stream, m_longHeaders );
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxBuilder::Gzip( const CORE::CDynamicBuffer& plain, CORE::CDynamicBuffer& wrapped )
{
    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( !CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, "gzip", codecs ) || codecs.empty() )
        return false;
    CORE::CDynamicBuffer source( static_cast< const char* >( plain.GetConstBufferPtr() ), plain.GetDataSize(), false );
    CORE::CDynamicBufferAccess sourceAccess( &source, false );
    wrapped.Clear( true );
    CORE::CDynamicBufferAccess targetAccess( &wrapped, false );
    return codecs.front()->Encode( sourceAccess, targetAccess ) && wrapped.GetDataSize() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxBuilder::Build( CORE::CDynamicBuffer& file, EDamage damage )
{
    CORE::CDynamicBuffer scene;
    CORE::CDynamicBuffer classes;
    BuildScene( scene );
    BuildClassDirectory( classes );
    if ( m_gzip )
    {
        CORE::CDynamicBuffer wrapped;
        if ( !Gzip( scene, wrapped ) )
            return false;
        scene = wrapped;
        if ( !Gzip( classes, wrapped ) )
            return false;
        classes = wrapped;
        if ( DAMAGE_GZIP_CUT == damage && scene.GetDataSize() > 40 )
        {
            CORE::CDynamicBuffer cut;
            cut.Append( scene.GetConstBufferPtr(), scene.GetDataSize() / 2 );
            scene = cut;
        }
    }

    CTestMaxCfbWriter writer( 4 );
    if ( DAMAGE_NO_CLASSES != damage )
        writer.AddStream( 0, "ClassDirectory3", classes );
    if ( DAMAGE_NO_SCENE != damage )
    {
        if ( DAMAGE_SCENE_TRUNCATED == damage && !m_gzip && scene.GetDataSize() > 40 )
        {
            CORE::CDynamicBuffer shortScene;
            shortScene.Append( scene.GetConstBufferPtr(), scene.GetDataSize() - 23 );
            writer.AddStream( 0, "Scene", shortScene );
        }
        else
        {
            writer.AddStream( 0, "Scene", scene );
        }
    }
    if ( DAMAGE_NO_ASSETS != damage )
    {
        if ( DAMAGE_ASSETS_TRUNCATED == damage && m_assets.GetDataSize() > 30 )
        {
            CORE::CDynamicBuffer shortAssets;
            shortAssets.Append( m_assets.GetConstBufferPtr(), m_assets.GetDataSize() - 9 );
            writer.AddStream( 0, m_assetVersion2 ? "FileAssetMetaData2" : "FileAssetMetaData3", shortAssets );
        }
        else
        {
            writer.AddStream( 0, m_assetVersion2 ? "FileAssetMetaData2" : "FileAssetMetaData3", m_assets );
        }
    }
    // a stream of the file that the importer does not read
    CORE::CDynamicBuffer config;
    config.Append( "Config", 6 );
    writer.AddStream( 0, "Config", config );
    return writer.Build( file );
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxBuilder::BuildToFile( const CORE::CString& diskPath, EDamage damage )
{
    CORE::CDynamicBuffer file;
    if ( !Build( file, damage ) )
        return false;
    CORE::CreateDirs( CORE::StripFilename( diskPath ) );
    CORE::CFileAccess access( diskPath, "wb" );
    return access.IsValid() && access.Write( file.GetConstBufferPtr(), 1, file.GetDataSize() ) == file.GetDataSize();
}

/*-------------------------------------------------------------------------*/
