/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#include "assetpluginUSD_CUsdStage.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H
#include "assetpluginUSD_CUsdListOpComposer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H ? */

#include "assetpluginUSD_CUsdPrim.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdPrim::CUsdPrim( void )
    : m_stage( GUCEF_NULL )
    , m_index( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdPrim::CUsdPrim( const CUsdStage& stage, const CUsdPrimIndex& index )
    : m_stage( &stage )
    , m_index( &index )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::IsValid( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_index;
}

/*-------------------------------------------------------------------------*/

const CUsdStage&
CUsdPrim::GetStage( void ) const
{GUCEF_TRACE;

    return *m_stage;
}

/*-------------------------------------------------------------------------*/

const CUsdPrimIndex&
CUsdPrim::GetIndex( void ) const
{GUCEF_TRACE;

    return *m_index;
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrim::GetPath( void ) const
{GUCEF_TRACE;

    return m_index->GetPath();
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrim::GetSourcePath( void ) const
{GUCEF_TRACE;

    return m_index->GetSourcePath();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdPrim::GetName( void ) const
{GUCEF_TRACE;

    return m_index->GetPath().GetName();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetMetadata( const CORE::CString& field, CUsdValue& out ) const
{GUCEF_TRACE;

    for ( UInt32 s=0; s<m_index->GetSiteCount(); ++s )
    {
        const CUsdValue* value = m_index->GetSiteSpec( s ).FindField( field );
        if ( GUCEF_NULL != value )
        {
            out = *value;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdPrim::GetTypeName( void ) const
{GUCEF_TRACE;

    CUsdValue value;
    if ( GetMetadata( "typeName", value ) )
        return value.GetString();
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The strongest opinion of the prim that is not an over: 0 def, 2 class, -1 none */
static Int32
StrongestDefinition( const CUsdPrimIndex& index )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<index.GetSiteCount(); ++s )
    {
        const CUsdValue* value = index.GetSiteSpec( s ).FindField( "specifier" );
        if ( GUCEF_NULL != value && CUsdValue::KIND_SPECIFIER == value->GetKind() && 1 != value->GetEnumeration() )
            return value->GetEnumeration();
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::IsDefined( void ) const
{GUCEF_TRACE;

    return StrongestDefinition( *m_index ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::IsAbstract( void ) const
{GUCEF_TRACE;

    if ( 2 == StrongestDefinition( *m_index ) )
        return true;
    // a prim below a class prim is abstract as well
    CUsdPrim parent;
    return GetParent( parent ) && parent.IsAbstract();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::IsActive( void ) const
{GUCEF_TRACE;

    CUsdValue value;
    if ( GetMetadata( "active", value ) && value.GetNumberCount() > 0 && 0 == value.GetInt( 0 ) )
        return false;
    CUsdPrim parent;
    return !GetParent( parent ) || parent.IsActive();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::IsInstance( void ) const
{GUCEF_TRACE;

    return m_index->IsInstance();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::IsInstanceProxy( void ) const
{GUCEF_TRACE;

    return m_index->IsInstanceProxy();
}

/*-------------------------------------------------------------------------*/

void
CUsdPrim::GetApiSchemas( CORE::CString::StringVector& schemas ) const
{GUCEF_TRACE;

    schemas.clear();
    CUsdListOpComposer::TItemVector items;
    for ( UInt32 s=m_index->GetSiteCount(); s>0; --s )
    {
        const CUsdValue* value = m_index->GetSiteSpec( s - 1 ).FindField( "apiSchemas" );
        if ( GUCEF_NULL != value )
            CUsdListOpComposer::Apply( *value, items );
    }
    for ( size_t i=0; i<items.size(); ++i )
        schemas.push_back( items[ i ].GetString() );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::HasApiSchema( const CORE::CString& schema ) const
{GUCEF_TRACE;

    CORE::CString::StringVector schemas;
    GetApiSchemas( schemas );
    for ( size_t i=0; i<schemas.size(); ++i )
        if ( schemas[ i ] == schema || schemas[ i ].StartsWith( schema + ":" ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrim::GetChildNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    m_stage->GetChildNames( m_index->GetPath(), names );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetChild( const CORE::CString& name, CUsdPrim& out ) const
{GUCEF_TRACE;

    return m_stage->GetPrim( m_index->GetPath().AppendChild( name ), out );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetParent( CUsdPrim& out ) const
{GUCEF_TRACE;

    const CUsdPath parent = m_index->GetPath().GetParentPath();
    if ( parent.IsAbsoluteRoot() || parent.IsEmpty() )
        return false;
    return m_stage->GetPrim( parent, out );
}

/*-------------------------------------------------------------------------*/

void
CUsdPrim::GetPropertyNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( UInt32 s=0; s<m_index->GetSiteCount(); ++s )
    {
        // the properties below an instance come from its prototype and its own opinions
        const CUsdValue* properties = m_index->GetSiteSpec( s ).FindField( "properties" );
        if ( GUCEF_NULL == properties )
            continue;
        for ( UInt32 i=0; i<properties->GetListItemCount(); ++i )
        {
            const CORE::CString& name = properties->GetListItem( i ).GetString();
            bool known = false;
            for ( size_t n=0; n<names.size() && !known; ++n )
                known = names[ n ] == name;
            if ( !known )
                names.push_back( name );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::HasProperty( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 s=0; s<m_index->GetSiteCount(); ++s )
        if ( m_index->GetSiteLayer( s ).HasSpec( m_index->GetSitePath( s ).AppendProperty( name ) ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetAttributeWithLayer( const CORE::CString& name, CUsdValue& out, CORE::CString& layerIdentifier ) const
{GUCEF_TRACE;

    // the strongest default value; a block hides the weaker values
    for ( UInt32 s=0; s<m_index->GetSiteCount(); ++s )
    {
        const CUsdSpec* spec = m_index->GetSiteLayer( s ).FindSpec( m_index->GetSitePath( s ).AppendProperty( name ) );
        if ( GUCEF_NULL == spec )
            continue;
        const CUsdValue* value = spec->FindField( "default" );
        if ( GUCEF_NULL != value )
        {
            if ( CUsdValue::KIND_BLOCK == value->GetKind() )
                return false;
            out = *value;
            layerIdentifier = m_index->GetSiteLayerIdentifier( s );
            return true;
        }
        const CUsdValue* samples = spec->FindField( "timeSamples" );
        if ( GUCEF_NULL != samples && samples->GetTimeSampleCount() > 0 )
        {
            out = samples->GetTimeSampleValue( 0 );
            layerIdentifier = m_index->GetSiteLayerIdentifier( s );
            return CUsdValue::KIND_BLOCK != out.GetKind();
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetAttribute( const CORE::CString& name, CUsdValue& out ) const
{GUCEF_TRACE;

    CORE::CString layerIdentifier;
    return GetAttributeWithLayer( name, out, layerIdentifier );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetTimeSamples( const CORE::CString& name, CUsdValue& samples ) const
{GUCEF_TRACE;

    for ( UInt32 s=0; s<m_index->GetSiteCount(); ++s )
    {
        const CUsdSpec* spec = m_index->GetSiteLayer( s ).FindSpec( m_index->GetSitePath( s ).AppendProperty( name ) );
        if ( GUCEF_NULL == spec )
            continue;
        const CUsdValue* found = spec->FindField( "timeSamples" );
        if ( GUCEF_NULL == found || found->GetTimeSampleCount() == 0 )
        {
            // a default value of a stronger opinion hides weaker samples
            if ( spec->HasField( "default" ) )
                return false;
            continue;
        }
        const Float64 offset = m_index->GetSiteOffset( s );
        const Float64 scale = m_index->GetSiteScale( s );
        samples.SetTimeSamples();
        for ( UInt32 i=0; i<found->GetTimeSampleCount(); ++i )
            samples.AddTimeSample( scale * found->GetTimeSampleTime( i ) + offset, found->GetTimeSampleValue( i ) );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrim::GetPropertyMetadata( const CORE::CString& name, const CORE::CString& field, CUsdValue& out ) const
{GUCEF_TRACE;

    for ( UInt32 s=0; s<m_index->GetSiteCount(); ++s )
    {
        const CUsdSpec* spec = m_index->GetSiteLayer( s ).FindSpec( m_index->GetSitePath( s ).AppendProperty( name ) );
        const CUsdValue* value = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( field );
        if ( GUCEF_NULL != value )
        {
            out = *value;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrim::ComposePaths( const CORE::CString& property, const char* field, CORE::CString::StringVector& paths ) const
{GUCEF_TRACE;

    paths.clear();
    CUsdListOpComposer::TItemVector items;
    CUsdListOpComposer::TTagVector tags;
    for ( UInt32 s=m_index->GetSiteCount(); s>0; --s )
    {
        const CUsdSpec* spec = m_index->GetSiteLayer( s - 1 ).FindSpec( m_index->GetSitePath( s - 1 ).AppendProperty( property ) );
        const CUsdValue* value = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( field );
        if ( GUCEF_NULL != value )
            CUsdListOpComposer::Apply( *value, s - 1, items, tags );
    }
    for ( size_t i=0; i<items.size(); ++i )
        paths.push_back( m_index->GetSiteNode( tags[ i ] ).MapToStage( CUsdPath( items[ i ].GetString() ) ).GetText() );
}

/*-------------------------------------------------------------------------*/

void
CUsdPrim::GetRelationshipTargets( const CORE::CString& name, CORE::CString::StringVector& targets ) const
{GUCEF_TRACE;

    ComposePaths( name, "targetPaths", targets );
}

/*-------------------------------------------------------------------------*/

void
CUsdPrim::GetConnections( const CORE::CString& name, CORE::CString::StringVector& targets ) const
{GUCEF_TRACE;

    ComposePaths( name, "connectionPaths", targets );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
