/*
 *  assetpluginABC: CAbcMeshReader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#include "assetpluginABC_CAbcMeshReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
StartsWithNoCase( const CORE::CString& text, const char* prefix )
{
    const CORE::CString lower = text.Lowercase();
    const size_t length = strlen( prefix );
    return lower.ByteSize() > length && 0 == strncmp( lower.C_String(), prefix, length );
}

}

/*-------------------------------------------------------------------------*/

CAbcMeshReader::CAbcMeshReader( void )
    : m_properties()
    , m_geom()
    , m_arbitrary()
    , m_positionsIndex( -1 )
    , m_cornersIndex( -1 )
    , m_countsIndex( -1 )
    , m_isSubD( false )
    , m_normals()
    , m_uvSets()
    , m_colours()
    , m_unusedParameters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcMeshReader::~CAbcMeshReader()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CAbcMeshReader::Clear( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_uvSets.size(); ++s )
        GUCEF_DELETE m_uvSets[ s ];
    m_uvSets.clear();
    m_unusedParameters.clear();
    m_positionsIndex = m_cornersIndex = m_countsIndex = -1;
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::Open( const CAbcArchive& archive, UInt32 object, bool isSubD, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    m_isSubD = isSubD;
    if ( !archive.OpenProperties( object, m_properties, error ) || !m_properties.OpenChild( ".geom", m_geom, error ) )
        return false;
    m_positionsIndex = m_geom.Find( "P" );
    m_cornersIndex = m_geom.Find( ".faceIndices" );
    m_countsIndex = m_geom.Find( ".faceCounts" );
    if ( m_positionsIndex < 0 || m_cornersIndex < 0 || m_countsIndex < 0 )
    {
        error = "The shape lacks its positions, face indices or face counts";
        return false;
    }

    // the uv set that every shape names "uv", then those of the arbitrary parameters
    {
        CAbcGeomParam* first = GUCEF_NEW CAbcGeomParam();
        if ( first->Open( m_geom, "uv" ) )
            m_uvSets.push_back( first );
        else
            GUCEF_DELETE first;
    }
    m_normals.Open( m_geom, "N" );

    CORE::CString ignored;
    if ( m_geom.Has( ".arbGeomParams" ) && m_geom.OpenChild( ".arbGeomParams", m_arbitrary, ignored ) )
    {
        for ( UInt32 p=0; p<m_arbitrary.GetPropertyCount(); ++p )
        {
            const CORE::CString& name = m_arbitrary.GetHeader( p ).GetName();
            CAbcGeomParam* candidate = GUCEF_NEW CAbcGeomParam();
            const bool opened = candidate->Open( m_arbitrary, name.C_String() );
            if ( opened && 2 == candidate->GetExtent() && StartsWithNoCase( name, "uv" ) && m_uvSets.size() < ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
            {
                m_uvSets.push_back( candidate );
            }
            else if ( opened && ( 3 == candidate->GetExtent() || 4 == candidate->GetExtent() ) && !m_colours.IsOpen() &&
                      ( name == "Cd" || StartsWithNoCase( name, "color" ) || StartsWithNoCase( name, "colour" ) || name == "Cs" ) )
            {
                GUCEF_DELETE candidate;
                m_colours.Open( m_arbitrary, name.C_String() );
            }
            else
            {
                m_unusedParameters.push_back( name );
                GUCEF_DELETE candidate;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CAbcMeshReader::GetSampleCount( void ) const
{GUCEF_TRACE;

    return m_positionsIndex >= 0 ? m_geom.GetHeader( (UInt32) m_positionsIndex ).GetSampleCount() : 0;
}

/*-------------------------------------------------------------------------*/

const CAbcTimeSampling&
CAbcMeshReader::GetTimeSampling( void ) const
{GUCEF_TRACE;

    return m_geom.GetTimeSampling( (UInt32) m_positionsIndex );
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::IsTopologyConstant( void ) const
{GUCEF_TRACE;

    return m_geom.GetHeader( (UInt32) m_cornersIndex ).IsConstant() && m_geom.GetHeader( (UInt32) m_countsIndex ).IsConstant();
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::ArePositionsConstant( void ) const
{GUCEF_TRACE;

    return m_geom.GetHeader( (UInt32) m_positionsIndex ).IsConstant();
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::ReadPositions( UInt64 sample, GUCEF::vector< Float32 >& positions ) const
{GUCEF_TRACE;

    GUCEF::vector< Float64 > values;
    if ( !m_geom.ReadNumbers( (UInt32) m_positionsIndex, sample, values ) )
        return false;
    positions.resize( values.size() );
    for ( size_t v=0; v<values.size(); ++v )
        positions[ v ] = (Float32) values[ v ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::ReadTopology( UInt64 sample, GUCEF::vector< UInt32 >& faceCounts, GUCEF::vector< UInt32 >& cornerPoints ) const
{GUCEF_TRACE;

    GUCEF::vector< Float64 > counts;
    GUCEF::vector< Float64 > corners;
    const UInt64 countSamples = m_geom.GetHeader( (UInt32) m_countsIndex ).GetSampleCount();
    const UInt64 cornerSamples = m_geom.GetHeader( (UInt32) m_cornersIndex ).GetSampleCount();
    if ( 0 == countSamples || 0 == cornerSamples ||
         !m_geom.ReadNumbers( (UInt32) m_countsIndex, sample < countSamples ? sample : countSamples - 1, counts ) ||
         !m_geom.ReadNumbers( (UInt32) m_cornersIndex, sample < cornerSamples ? sample : cornerSamples - 1, corners ) )
        return false;
    faceCounts.resize( counts.size() );
    for ( size_t c=0; c<counts.size(); ++c )
        faceCounts[ c ] = counts[ c ] < 0.0 ? 0 : (UInt32) counts[ c ];
    cornerPoints.resize( corners.size() );
    for ( size_t c=0; c<corners.size(); ++c )
        cornerPoints[ c ] = corners[ c ] < 0.0 ? 0xFFFFFFFFU : (UInt32) corners[ c ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::Prepare( UInt64 sample, ASSETCONVERTER::CPolygonMeshBuilder& builder ) const
{GUCEF_TRACE;

    GUCEF::vector< Float32 > positions;
    GUCEF::vector< UInt32 > faceCounts;
    GUCEF::vector< UInt32 > cornerPoints;
    if ( !ReadPositions( sample, positions ) || !ReadTopology( sample, faceCounts, cornerPoints ) )
        return false;
    builder.SetPositions( positions );
    builder.SetTopology( faceCounts, cornerPoints );
    // the faces of Alembic wind clockwise
    builder.SetReverseWinding( true );

    const UInt32 pointCount = (UInt32) ( positions.size() / 3 );
    const UInt32 faceCount = (UInt32) faceCounts.size();
    const UInt32 cornerCount = (UInt32) cornerPoints.size();
    ASSETCONVERTER::CPolygonMeshBuilder::CAttribute attribute;
    if ( m_normals.IsOpen() && m_normals.GetExtent() >= 3 && m_normals.ReadAttribute( sample, pointCount, faceCount, cornerCount, false, attribute ) )
        builder.SetNormals( attribute );
    for ( size_t s=0; s<m_uvSets.size(); ++s )
    {
        ASSETCONVERTER::CPolygonMeshBuilder::CAttribute uvs;
        // the texture coordinates have v upwards, the model has it downwards
        if ( m_uvSets[ s ]->ReadAttribute( sample, pointCount, faceCount, cornerCount, true, uvs ) )
            builder.SetUvSet( (UInt32) s, uvs );
    }
    ASSETCONVERTER::CPolygonMeshBuilder::CAttribute colours;
    if ( m_colours.IsOpen() && m_colours.ReadAttribute( sample, pointCount, faceCount, cornerCount, false, colours ) )
        builder.SetColours( colours );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAbcMeshReader::GetSubdivisionScheme( void ) const
{GUCEF_TRACE;

    if ( !m_isSubD )
        return CORE::CString::Empty;
    const Int32 index = m_geom.Find( ".scheme" );
    CORE::CString::StringVector values;
    if ( index >= 0 && m_geom.ReadStrings( (UInt32) index, 0, values ) && !values.empty() )
        return values[ 0 ];
    return "catmull-clark";
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::HasCreases( void ) const
{GUCEF_TRACE;

    return m_geom.Has( ".creaseIndices" ) || m_geom.Has( ".cornerIndices" );
}

/*-------------------------------------------------------------------------*/

bool
CAbcMeshReader::HasHoles( void ) const
{GUCEF_TRACE;

    GUCEF::vector< Float64 > holes;
    const Int32 index = m_geom.Find( ".holes" );
    return index >= 0 && m_geom.ReadNumbers( (UInt32) index, 0, holes ) && !holes.empty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CAbcMeshReader::GetUnusedParameters( void ) const
{GUCEF_TRACE;

    return m_unusedParameters;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
