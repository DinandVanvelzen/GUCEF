/*
 *  assetpluginABC: CAbcGeomParam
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

#include "assetpluginABC_CAbcGeomParam.h"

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

CAbcGeomParam::CAbcGeomParam( void )
    : m_parent( GUCEF_NULL )
    , m_index( -1 )
    , m_inner()
    , m_valuesOwner( GUCEF_NULL )
    , m_valuesIndex( -1 )
    , m_indicesIndex( -1 )
    , m_scope( SCOPE_UNKNOWN )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcGeomParam::~CAbcGeomParam()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcGeomParam::Open( const CAbcCompound& parent, const char* name )
{GUCEF_TRACE;

    m_parent = GUCEF_NULL;
    m_valuesOwner = GUCEF_NULL;
    m_valuesIndex = m_indicesIndex = m_index = -1;
    m_scope = SCOPE_UNKNOWN;

    const Int32 index = parent.Find( name );
    if ( index < 0 )
        return false;
    const CAbcPropertyHeader& header = parent.GetHeader( (UInt32) index );
    CORE::CString scope = header.GetMetaData().Get( "geoScope" );
    if ( header.IsCompound() )
    {
        CORE::CString error;
        if ( !parent.OpenChild( (UInt32) index, m_inner, error ) )
            return false;
        m_valuesIndex = m_inner.Find( ".vals" );
        m_indicesIndex = m_inner.Find( ".indices" );
        if ( m_valuesIndex < 0 || !m_inner.GetHeader( (UInt32) m_valuesIndex ).IsArray() )
            return false;
        if ( m_indicesIndex >= 0 && !m_inner.GetHeader( (UInt32) m_indicesIndex ).IsArray() )
            m_indicesIndex = -1;
        m_valuesOwner = &m_inner;
        if ( scope.IsNULLOrEmpty() )
            scope = m_inner.GetHeader( (UInt32) m_valuesIndex ).GetMetaData().Get( "geoScope" );
    }
    else if ( header.IsArray() )
    {
        m_valuesOwner = &parent;
        m_valuesIndex = index;
    }
    else
    {
        return false;
    }
    m_parent = &parent;
    m_index = index;
    if ( scope == "con" ) m_scope = SCOPE_CONSTANT;
    else if ( scope == "uni" ) m_scope = SCOPE_UNIFORM;
    else if ( scope == "var" ) m_scope = SCOPE_VARYING;
    else if ( scope == "vtx" ) m_scope = SCOPE_VERTEX;
    else if ( scope == "fvr" ) m_scope = SCOPE_FACEVARYING;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAbcGeomParam::IsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_valuesOwner;
}

/*-------------------------------------------------------------------------*/

bool
CAbcGeomParam::IsIndexed( void ) const
{GUCEF_TRACE;

    return m_indicesIndex >= 0;
}

/*-------------------------------------------------------------------------*/

CAbcGeomParam::EScope
CAbcGeomParam::GetScope( void ) const
{GUCEF_TRACE;

    return m_scope;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcGeomParam::GetExtent( void ) const
{GUCEF_TRACE;

    return IsOpen() ? m_valuesOwner->GetHeader( (UInt32) m_valuesIndex ).GetExtent() : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CAbcGeomParam::GetSampleCount( void ) const
{GUCEF_TRACE;

    return IsOpen() ? m_valuesOwner->GetHeader( (UInt32) m_valuesIndex ).GetSampleCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CAbcGeomParam::IsConstant( void ) const
{GUCEF_TRACE;

    if ( !IsOpen() )
        return true;
    return m_valuesOwner->GetHeader( (UInt32) m_valuesIndex ).IsConstant() && ( !IsIndexed() || m_inner.GetHeader( (UInt32) m_indicesIndex ).IsConstant() );
}

/*-------------------------------------------------------------------------*/

const CAbcTimeSampling&
CAbcGeomParam::GetTimeSampling( void ) const
{GUCEF_TRACE;

    return m_valuesOwner->GetTimeSampling( (UInt32) m_valuesIndex );
}

/*-------------------------------------------------------------------------*/

bool
CAbcGeomParam::ReadSample( UInt64 sample, GUCEF::vector< Float64 >& values, GUCEF::vector< UInt32 >& indices ) const
{GUCEF_TRACE;

    values.clear();
    indices.clear();
    if ( !IsOpen() )
        return false;
    const UInt64 valueSamples = m_valuesOwner->GetHeader( (UInt32) m_valuesIndex ).GetSampleCount();
    if ( 0 == valueSamples || !m_valuesOwner->ReadNumbers( (UInt32) m_valuesIndex, sample < valueSamples ? sample : valueSamples - 1, values ) )
        return false;
    if ( IsIndexed() )
    {
        const UInt64 indexSamples = m_inner.GetHeader( (UInt32) m_indicesIndex ).GetSampleCount();
        GUCEF::vector< Float64 > raw;
        if ( 0 == indexSamples || !m_inner.ReadNumbers( (UInt32) m_indicesIndex, sample < indexSamples ? sample : indexSamples - 1, raw ) )
            return false;
        indices.resize( raw.size() );
        for ( size_t i=0; i<raw.size(); ++i )
            indices[ i ] = raw[ i ] < 0.0 ? 0xFFFFFFFFU : (UInt32) raw[ i ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAbcGeomParam::ReadAttribute( UInt64 sample, UInt32 pointCount, UInt32 faceCount, UInt32 cornerCount, bool flipSecondComponent, ASSETCONVERTER::CPolygonMeshBuilder::CAttribute& attribute ) const
{GUCEF_TRACE;

    GUCEF::vector< Float64 > values;
    GUCEF::vector< UInt32 > indices;
    const UInt32 extent = GetExtent();
    if ( 0 == extent || !ReadSample( sample, values, indices ) )
        return false;

    ASSETCONVERTER::CPolygonMeshBuilder::TFloatVector floats( values.size() );
    for ( size_t v=0; v<values.size(); ++v )
        floats[ v ] = (Float32) values[ v ];
    if ( flipSecondComponent && extent >= 2 )
        for ( size_t v=1; v<floats.size(); v += extent )
            floats[ v ] = 1.0f - floats[ v ];

    // the positions of the scope are counted by the indices when there are some, else by the values
    const UInt64 positions = IsIndexed() ? indices.size() : values.size() / extent;
    ASSETCONVERTER::CPolygonMeshBuilder::EScope scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CORNER;
    switch ( m_scope )
    {
        case SCOPE_CONSTANT      : scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CONSTANT; break;
        case SCOPE_UNIFORM       : scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_FACE; break;
        case SCOPE_VARYING       :
        case SCOPE_VERTEX        : scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_POINT; break;
        case SCOPE_FACEVARYING   : scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CORNER; break;
        default :
        {
            if ( 1 == positions )
                scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CONSTANT;
            else if ( positions == pointCount )
                scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_POINT;
            else if ( positions == faceCount && positions != cornerCount )
                scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_FACE;
            else
                scope = ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CORNER;
            break;
        }
    }
    attribute.Set( floats, extent, indices, scope );
    return true;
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
