/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_ANIMATION_CCHUNKLISTIO_H
#include "gucefANIMATION_CChunkListIo.h"
#define GUCEF_ANIMATION_CCHUNKLISTIO_H
#endif /* GUCEF_ANIMATION_CCHUNKLISTIO_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#include "gucefANIMATION_CAnimationChunkReader.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#include "gucefANIMATION_CAnimationChunkWriter.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H ? */

#include "gucefANIMATION_CClothDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CClothDefinition::Magic = "GUPCLOTH";
const char* const CClothDefinition::FileExtension = "gupcloth";
const UInt32 CClothDefinition::ProxyDataStride;
const UInt32 CClothDefinition::RenderKinematic;
const UInt32 CClothDefinition::InvalidIndex;
const UInt16 CClothDefinition::VersionMajor;
const UInt16 CClothDefinition::VersionMinor;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CClothDefinition::SContent TContent;

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const char* why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
AllBelow( const CClothDefinition::TUInt32Vector& values, size_t limit )
{GUCEF_TRACE;
    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ] >= limit )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
AddChunk( CAnimationChunkWriter& file, const char* fourCC, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;
    file.AddChunk( CAnimationChunkWriter::MakeFourCC( fourCC ), CAnimationChunkWriter::CHUNKFLAG_REQUIRED, data.GetConstBufferPtr(), data.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

const CAnimationChunkReader::SChunk*
FindChunk( const CAnimationChunkReader& file, const char* fourCC, CORE::CString& problem )
{GUCEF_TRACE;
    const CAnimationChunkReader::SChunk* chunk = file.FindChunk( CAnimationChunkWriter::MakeFourCC( fourCC ) );
    if ( GUCEF_NULL == chunk )
        problem = CORE::CString( "missing chunk " ) + fourCC;
    return chunk;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClothDefinition::SParameter::SParameter( void )
    : name()
    , low( 0.0f )
    , high( 0.0f )
    , weightMap()
    , text()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::SCollider::SCollider( void )
    : boneName()
    , shape( COLLIDERSHAPE_SPHERE )
    , radius( 0.0f )
    , halfHeight( 0.0f )
{GUCEF_TRACE;
    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0f;
    rotation[ 3 ] = 1.0f;
    halfExtents[ 0 ] = halfExtents[ 1 ] = halfExtents[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::SContent::SContent( void )
    : name()
    , simPositions()
    , simNormals()
    , simTriangles()
    , simPatternPositions()
    , simPatternTriangles()
    , simPatternToSim()
    , boneNames()
    , influences( 0 )
    , simBones()
    , simWeights()
    , tetherStarts()
    , tetherAnchors()
    , tetherLengths()
    , isProxyMapping( false )
    , renderToSim()
    , proxyInfluences( 0 )
    , proxyTriangles()
    , proxyData()
    , weightMaps()
    , parameters()
    , colliders()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::CClothDefinition( void )
    : m_content()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CClothDefinition::SContent&
CClothDefinition::GetContent( void ) const
{GUCEF_TRACE;
    return m_content;
}

/*-------------------------------------------------------------------------*/

void
CClothDefinition::SetContent( const SContent& content )
{GUCEF_TRACE;
    m_content = content;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::GetSimVertexCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_content.simPositions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::GetRenderVertexCount( void ) const
{GUCEF_TRACE;
    if ( !m_content.isProxyMapping )
        return static_cast< UInt32 >( m_content.renderToSim.size() );
    return m_content.proxyInfluences > 0 ? static_cast< UInt32 >( m_content.proxyTriangles.size() / m_content.proxyInfluences ) : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::FindWeightMap( const CORE::CString& name ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<m_content.weightMaps.size(); ++i )
        if ( m_content.weightMaps[ i ].name == name )
            return static_cast< UInt32 >( i );
    return InvalidIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::FindParameter( const CORE::CString& name ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<m_content.parameters.size(); ++i )
        if ( m_content.parameters[ i ].name == name )
            return static_cast< UInt32 >( i );
    return InvalidIndex;
}

/*-------------------------------------------------------------------------*/

bool
CClothDefinition::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;
    const SContent& c = m_content;
    const size_t vertices = c.simPositions.size() / 3;
    if ( 0 != c.simPositions.size() % 3 || vertices == 0 )
        return Fail( problem, "simPositions needs 3 floats per vertex and at least one vertex" );
    if ( !c.simNormals.empty() && c.simNormals.size() != c.simPositions.size() )
        return Fail( problem, "simNormals needs 3 floats per vertex" );
    if ( 0 != c.simTriangles.size() % 3 || !AllBelow( c.simTriangles, vertices ) )
        return Fail( problem, "simTriangles needs 3 vertex indices per triangle" );
    if ( 0 != c.simPatternPositions.size() % 2 || 0 != c.simPatternTriangles.size() % 3 )
        return Fail( problem, "the pattern needs 2 floats per vertex and 3 indices per triangle" );
    const size_t patternVertices = c.simPatternPositions.size() / 2;
    if ( !AllBelow( c.simPatternTriangles, patternVertices ) || c.simPatternToSim.size() != patternVertices || !AllBelow( c.simPatternToSim, vertices ) )
        return Fail( problem, "the pattern refers beyond its vertices or the simulation vertices" );
    if ( c.influences > 0 )
    {
        if ( c.simBones.size() != vertices * c.influences || c.simWeights.size() != vertices * c.influences || !AllBelow( c.simBones, c.boneNames.size() ) )
            return Fail( problem, "the skinning needs 'influences' bones and weights per vertex, bones inside boneNames" );
    }
    else if ( !c.simBones.empty() || !c.simWeights.empty() )
        return Fail( problem, "the skinning lists need influences above 0" );
    if ( !c.tetherStarts.empty() )
    {
        if ( c.tetherStarts.size() != vertices + 1 || c.tetherStarts[ 0 ] != 0 || c.tetherStarts[ vertices ] != c.tetherAnchors.size() || c.tetherAnchors.size() != c.tetherLengths.size() )
            return Fail( problem, "the tether rows are not closed over the anchors and lengths" );
        for ( size_t v=0; v<vertices; ++v )
            if ( c.tetherStarts[ v + 1 ] < c.tetherStarts[ v ] )
                return Fail( problem, "the tether rows decrease" );
        if ( !AllBelow( c.tetherAnchors, vertices ) )
            return Fail( problem, "a tether anchor is beyond the vertices" );
    }
    else if ( !c.tetherAnchors.empty() || !c.tetherLengths.empty() )
        return Fail( problem, "tethers without rows" );
    if ( c.isProxyMapping )
    {
        if ( c.proxyInfluences == 0 || c.proxyData.size() != c.proxyTriangles.size() * ProxyDataStride || 0 != c.proxyTriangles.size() % c.proxyInfluences ||
             !AllBelow( c.proxyTriangles, c.simTriangles.size() / 3 ) )
            return Fail( problem, "the proxy mapping needs triangles inside the simulation mesh and 5 floats per entry" );
    }
    else
    {
        for ( size_t r=0; r<c.renderToSim.size(); ++r )
            if ( c.renderToSim[ r ] != RenderKinematic && c.renderToSim[ r ] >= vertices )
                return Fail( problem, "renderToSim refers beyond the simulation vertices" );
    }
    for ( size_t m=0; m<c.weightMaps.size(); ++m )
        if ( c.weightMaps[ m ].values.size() != vertices )
            return Fail( problem, "a weight map needs one value per simulation vertex" );
    for ( size_t p=0; p<c.parameters.size(); ++p )
        if ( !c.parameters[ p ].weightMap.IsNULLOrEmpty() && InvalidIndex == FindWeightMap( c.parameters[ p ].weightMap ) )
            return Fail( problem, "a parameter names a weight map that does not exist" );
    for ( size_t k=0; k<c.colliders.size(); ++k )
        if ( c.colliders[ k ].shape > COLLIDERSHAPE_BOX )
            return Fail( problem, "a collider has an unknown shape" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClothDefinition::Write( CORE::CDynamicBuffer& out, CORE::CString& problem ) const
{GUCEF_TRACE;
    if ( !IsValid( problem ) )
        return false;
    const SContent& c = m_content;
    CAnimationChunkWriter file;
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteString( c.name );
        writer.WriteFixed32( c.influences );
        writer.WriteFixed32( c.isProxyMapping ? 1u : 0u );
        writer.WriteFixed32( c.proxyInfluences );
        CChunkListIo::WriteStrings( writer, c.boneNames );
        AddChunk( file, "HEAD", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteFloats( writer, c.simPositions );
        CChunkListIo::WriteFloats( writer, c.simNormals );
        AddChunk( file, "SIMV", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteUInt32s( writer, c.simTriangles );
        CChunkListIo::WriteFloats( writer, c.simPatternPositions );
        CChunkListIo::WriteUInt32s( writer, c.simPatternTriangles );
        CChunkListIo::WriteUInt32s( writer, c.simPatternToSim );
        AddChunk( file, "TRIS", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteUInt32s( writer, c.simBones );
        CChunkListIo::WriteFloats( writer, c.simWeights );
        AddChunk( file, "SKIN", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteUInt32s( writer, c.tetherStarts );
        CChunkListIo::WriteUInt32s( writer, c.tetherAnchors );
        CChunkListIo::WriteFloats( writer, c.tetherLengths );
        AddChunk( file, "TETH", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        if ( c.isProxyMapping )
        {
            CChunkListIo::WriteUInt32s( writer, c.proxyTriangles );
            CChunkListIo::WriteFloats( writer, c.proxyData );
            AddChunk( file, "MAPP", chunk );
        }
        else
        {
            CChunkListIo::WriteUInt32s( writer, c.renderToSim );
            AddChunk( file, "MAPD", chunk );
        }
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteFixed32( static_cast< UInt32 >( c.weightMaps.size() ) );
        for ( size_t m=0; m<c.weightMaps.size(); ++m )
        {
            writer.WriteString( c.weightMaps[ m ].name );
            CChunkListIo::WriteFloats( writer, c.weightMaps[ m ].values );
        }
        AddChunk( file, "WMAP", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteFixed32( static_cast< UInt32 >( c.parameters.size() ) );
        for ( size_t p=0; p<c.parameters.size(); ++p )
        {
            writer.WriteString( c.parameters[ p ].name );
            writer.WriteFloat32( c.parameters[ p ].low );
            writer.WriteFloat32( c.parameters[ p ].high );
            writer.WriteString( c.parameters[ p ].weightMap );
            writer.WriteString( c.parameters[ p ].text );
        }
        AddChunk( file, "PARM", chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteFixed32( static_cast< UInt32 >( c.colliders.size() ) );
        for ( size_t k=0; k<c.colliders.size(); ++k )
        {
            const SCollider& collider = c.colliders[ k ];
            writer.WriteString( collider.boneName );
            writer.WriteFixed32( static_cast< UInt32 >( collider.shape ) );
            for ( UInt32 i=0; i<3; ++i )
                writer.WriteFloat32( collider.position[ i ] );
            for ( UInt32 i=0; i<4; ++i )
                writer.WriteFloat32( collider.rotation[ i ] );
            writer.WriteFloat32( collider.radius );
            writer.WriteFloat32( collider.halfHeight );
            for ( UInt32 i=0; i<3; ++i )
                writer.WriteFloat32( collider.halfExtents[ i ] );
        }
        AddChunk( file, "COLL", chunk );
    }
    if ( !file.Write( Magic, VersionMajor, VersionMinor, 0, out ) )
        return Fail( problem, "the definition does not fit 32 bits" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClothDefinition::Read( const void* data, UInt32 size, CORE::CString& problem )
{GUCEF_TRACE;
    CAnimationChunkReader file;
    if ( !file.Open( data, size, Magic, VersionMajor, problem ) )
        return false;
    SContent c;
    const CAnimationChunkReader::SChunk* chunk = GUCEF_NULL;

    if ( GUCEF_NULL == ( chunk = FindChunk( file, "HEAD", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 proxy = 0;
        if ( !reader.ReadString( c.name ) || !reader.ReadFixed32( c.influences ) || !reader.ReadFixed32( proxy ) || !reader.ReadFixed32( c.proxyInfluences ) ||
             !CChunkListIo::ReadStrings( reader, c.boneNames ) )
            return Fail( problem, "the HEAD chunk is damaged" );
        c.isProxyMapping = 0 != proxy;
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "SIMV", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadFloats( reader, c.simPositions ) || !CChunkListIo::ReadFloats( reader, c.simNormals ) )
            return Fail( problem, "the SIMV chunk is damaged" );
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "TRIS", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadUInt32s( reader, c.simTriangles ) || !CChunkListIo::ReadFloats( reader, c.simPatternPositions ) ||
             !CChunkListIo::ReadUInt32s( reader, c.simPatternTriangles ) || !CChunkListIo::ReadUInt32s( reader, c.simPatternToSim ) )
            return Fail( problem, "the TRIS chunk is damaged" );
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "SKIN", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadUInt32s( reader, c.simBones ) || !CChunkListIo::ReadFloats( reader, c.simWeights ) )
            return Fail( problem, "the SKIN chunk is damaged" );
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "TETH", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadUInt32s( reader, c.tetherStarts ) || !CChunkListIo::ReadUInt32s( reader, c.tetherAnchors ) || !CChunkListIo::ReadFloats( reader, c.tetherLengths ) )
            return Fail( problem, "the TETH chunk is damaged" );
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, c.isProxyMapping ? "MAPP" : "MAPD", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        const bool good = c.isProxyMapping ? ( CChunkListIo::ReadUInt32s( reader, c.proxyTriangles ) && CChunkListIo::ReadFloats( reader, c.proxyData ) )
                                           : CChunkListIo::ReadUInt32s( reader, c.renderToSim );
        if ( !good )
            return Fail( problem, "the mapping chunk is damaged" );
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "WMAP", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() )
            return Fail( problem, "the WMAP chunk is damaged" );
        c.weightMaps.resize( count );
        for ( UInt32 m=0; m<count; ++m )
            if ( !reader.ReadString( c.weightMaps[ m ].name ) || !CChunkListIo::ReadFloats( reader, c.weightMaps[ m ].values ) )
                return Fail( problem, "the WMAP chunk is damaged" );
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "PARM", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() )
            return Fail( problem, "the PARM chunk is damaged" );
        c.parameters.resize( count );
        for ( UInt32 p=0; p<count; ++p )
        {
            SParameter& parameter = c.parameters[ p ];
            if ( !reader.ReadString( parameter.name ) || !reader.ReadFloat32( parameter.low ) || !reader.ReadFloat32( parameter.high ) ||
                 !reader.ReadString( parameter.weightMap ) || !reader.ReadString( parameter.text ) )
                return Fail( problem, "the PARM chunk is damaged" );
        }
    }
    if ( GUCEF_NULL == ( chunk = FindChunk( file, "COLL", problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 count = 0;
        if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() )
            return Fail( problem, "the COLL chunk is damaged" );
        c.colliders.resize( count );
        for ( UInt32 k=0; k<count; ++k )
        {
            SCollider& collider = c.colliders[ k ];
            UInt32 shape = 0;
            bool good = reader.ReadString( collider.boneName ) && reader.ReadFixed32( shape );
            for ( UInt32 i=0; i<3 && good; ++i )
                good = reader.ReadFloat32( collider.position[ i ] );
            for ( UInt32 i=0; i<4 && good; ++i )
                good = reader.ReadFloat32( collider.rotation[ i ] );
            good = good && reader.ReadFloat32( collider.radius ) && reader.ReadFloat32( collider.halfHeight );
            for ( UInt32 i=0; i<3 && good; ++i )
                good = reader.ReadFloat32( collider.halfExtents[ i ] );
            if ( !good || shape > COLLIDERSHAPE_BOX )
                return Fail( problem, "the COLL chunk is damaged" );
            collider.shape = static_cast< TColliderShape >( shape );
        }
    }

    CClothDefinition candidate;
    candidate.SetContent( c );
    if ( !candidate.IsValid( problem ) )
        return false;
    m_content = c;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
