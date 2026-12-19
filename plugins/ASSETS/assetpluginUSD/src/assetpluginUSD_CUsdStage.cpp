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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#include "assetpluginUSD_CUsdPrim.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEXBUILDER_H
#include "assetpluginUSD_CUsdPrimIndexBuilder.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEXBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEXBUILDER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "assetpluginUSD_CUsdStage.h"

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

CUsdStage::CUsdStage( void )
    : m_resolver()
    , m_rootIdentifier()
    , m_rootStack( GUCEF_NULL )
    , m_stacks()
    , m_indexes()
    , m_building()
    , m_prototypes()
    , m_warnings()
    , m_isOpen( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdStage::~CUsdStage()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CUsdStage::Close( void )
{GUCEF_TRACE;

    for ( TIndexMap::iterator i = m_indexes.begin(); i != m_indexes.end(); ++i )
        delete (*i).second;
    m_indexes.clear();
    for ( TStackMap::iterator i = m_stacks.begin(); i != m_stacks.end(); ++i )
        delete (*i).second;
    m_stacks.clear();
    m_building.clear();
    m_prototypes.clear();
    m_warnings.clear();
    m_rootStack = GUCEF_NULL;
    m_rootIdentifier.Clear();
    m_resolver.Clear();
    m_isOpen = false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdStage::IsOpen( void ) const
{GUCEF_TRACE;

    return m_isOpen;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdStage::GetRootIdentifier( void ) const
{GUCEF_TRACE;

    return m_rootIdentifier;
}

/*-------------------------------------------------------------------------*/

CUsdAssetResolver&
CUsdStage::GetResolver( void ) const
{GUCEF_TRACE;

    return m_resolver;
}

/*-------------------------------------------------------------------------*/

const CUsdLayerStack*
CUsdStage::GetRootLayerStack( void ) const
{GUCEF_TRACE;

    return m_rootStack;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUsdStage::GetWarnings( void ) const
{GUCEF_TRACE;

    return m_warnings;
}

/*-------------------------------------------------------------------------*/

void
CUsdStage::AddWarning( const CORE::CString& warning ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_warnings.size(); ++i )
        if ( m_warnings[ i ] == warning )
            return;
    m_warnings.push_back( warning );
}

/*-------------------------------------------------------------------------*/

bool
CUsdStage::Open( const CORE::CString& rootLayerPath, CORE::CString& error )
{GUCEF_TRACE;

    Close();
    if ( !m_resolver.ResolveRoot( rootLayerPath, m_rootIdentifier, error ) )
        return false;
    m_rootStack = AcquireLayerStack( m_rootIdentifier, error );
    if ( GUCEF_NULL == m_rootStack )
    {
        Close();
        return false;
    }
    m_isOpen = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdStage::BuildStack( const CORE::CString& identifier, Float64 offset, Float64 scale, CUsdLayerStack& stack, CORE::CString::StringVector& visiting, CORE::CString& error ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<visiting.size(); ++i )
        if ( visiting[ i ] == identifier )
        {
            AddWarning( "The sublayer " + identifier + " is part of its own sublayers: it is used once" );
            return true;
        }
    const CUsdLayer* layer = m_resolver.GetLayer( identifier, error );
    if ( GUCEF_NULL == layer )
        return false;
    stack.AddLayer( layer, identifier, offset, scale );
    visiting.push_back( identifier );

    CUsdValue relocates;
    if ( layer->GetField( CUsdPath::AbsoluteRoot(), "layerRelocates", relocates ) )
        for ( UInt32 i=0; i<relocates.GetRelocateCount(); ++i )
            stack.AddRelocate( CUsdPath( relocates.GetRelocateSource( i ) ), CUsdPath( relocates.GetRelocateTarget( i ) ) );

    CUsdValue subLayers;
    CUsdValue subLayerOffsets;
    if ( layer->GetField( CUsdPath::AbsoluteRoot(), "subLayers", subLayers ) )
    {
        layer->GetField( CUsdPath::AbsoluteRoot(), "subLayerOffsets", subLayerOffsets );
        for ( UInt32 i=0; i<subLayers.GetListItemCount(); ++i )
        {
            const CORE::CString subPath = subLayers.GetListItem( i ).GetString();
            const CORE::CString subIdentifier = m_resolver.Resolve( identifier, subPath );
            if ( subIdentifier.IsNULLOrEmpty() )
            {
                AddWarning( "The sublayer " + subPath + " of " + identifier + " is not found" );
                continue;
            }
            Float64 subOffset = 0;
            Float64 subScale = 1;
            if ( i < subLayerOffsets.GetListItemCount() )
            {
                subOffset = subLayerOffsets.GetListItem( i ).GetLayerOffsetOffset();
                subScale = subLayerOffsets.GetListItem( i ).GetLayerOffsetScale();
            }
            CORE::CString subError;
            if ( !BuildStack( subIdentifier, scale * subOffset + offset, scale * subScale, stack, visiting, subError ) )
                AddWarning( "The sublayer " + subIdentifier + " of " + identifier + " is not read: " + subError );
        }
    }
    visiting.pop_back();
    return true;
}

/*-------------------------------------------------------------------------*/

const CUsdLayerStack*
CUsdStage::AcquireLayerStack( const CORE::CString& identifier, CORE::CString& error ) const
{GUCEF_TRACE;

    TStackMap::const_iterator known = m_stacks.find( identifier );
    if ( known != m_stacks.end() )
        return (*known).second;

    CUsdLayerStack* stack = GUCEF_NEW CUsdLayerStack();
    stack->SetIdentifier( identifier );
    CORE::CString::StringVector visiting;
    if ( !BuildStack( identifier, 0, 1, *stack, visiting, error ) )
    {
        delete stack;
        return GUCEF_NULL;
    }
    m_stacks[ identifier ] = stack;
    return stack;
}

/*-------------------------------------------------------------------------*/

const CUsdPrimIndex*
CUsdStage::AcquireIndex( const CUsdPath& path ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator known = m_indexes.find( path.GetText() );
    if ( known != m_indexes.end() )
        return (*known).second;
    for ( size_t i=0; i<m_building.size(); ++i )
        if ( m_building[ i ] == path.GetText() )
            return GUCEF_NULL;

    m_building.push_back( path.GetText() );
    CUsdPrimIndex* index = GUCEF_NEW CUsdPrimIndex();
    CUsdPrimIndexBuilder builder( *this );
    const bool built = builder.Build( path, *index );
    m_building.pop_back();
    if ( !built )
    {
        delete index;
        return GUCEF_NULL;
    }
    for ( size_t i=0; i<index->GetWarnings().size(); ++i )
        AddWarning( index->GetWarnings()[ i ] );
    m_indexes[ path.GetText() ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdStage::AcquirePrototypePath( const CORE::CString& key ) const
{GUCEF_TRACE;

    TKeyMap::const_iterator known = m_prototypes.find( key );
    if ( known != m_prototypes.end() )
        return CUsdPath( "/__Prototype_" + CORE::UInt32ToString( (*known).second ) );
    const UInt32 number = (UInt32) m_prototypes.size() + 1;
    m_prototypes[ key ] = number;
    return CUsdPath( "/__Prototype_" + CORE::UInt32ToString( number ) );
}

/*-------------------------------------------------------------------------*/

bool
CUsdStage::GetPrim( const CUsdPath& path, CUsdPrim& out ) const
{GUCEF_TRACE;

    if ( !m_isOpen || !path.IsPrimPath() || path.IsAbsoluteRoot() )
        return false;
    const CUsdPrimIndex* index = AcquireIndex( path );
    if ( GUCEF_NULL == index || !index->HasSpecs() )
        return false;
    out = CUsdPrim( *this, *index );
    return true;
}

/*-------------------------------------------------------------------------*/

static void
AddUnique( CORE::CString::StringVector& names, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return;
    names.push_back( name );
}

/*-------------------------------------------------------------------------*/

void
CUsdStage::GetChildNames( const CUsdPath& path, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    if ( !m_isOpen )
        return;

    CORE::CString::StringVector order;
    if ( path.IsAbsoluteRoot() )
    {
        for ( UInt32 l=0; l<m_rootStack->GetLayerCount(); ++l )
        {
            CORE::CString::StringVector layerNames;
            m_rootStack->GetLayer( l ).GetChildren( path, layerNames );
            for ( size_t n=0; n<layerNames.size(); ++n )
                AddUnique( names, layerNames[ n ] );
            CUsdValue primOrder;
            if ( order.empty() && m_rootStack->GetLayer( l ).GetField( path, "primOrder", primOrder ) )
                for ( UInt32 i=0; i<primOrder.GetListItemCount(); ++i )
                    order.push_back( primOrder.GetListItem( i ).GetString() );
        }
    }
    else
    {
        const CUsdPrimIndex* index = AcquireIndex( path );
        if ( GUCEF_NULL == index )
            return;
        bool active = true;
        bool activeKnown = false;
        for ( UInt32 s=0; s<index->GetSiteCount(); ++s )
        {
            const CUsdSpec& spec = index->GetSiteSpec( s );
            const CUsdValue* activeValue = spec.FindField( "active" );
            if ( !activeKnown && GUCEF_NULL != activeValue && activeValue->GetNumberCount() > 0 )
            {
                active = 0 != activeValue->GetInt( 0 );
                activeKnown = true;
            }
            // the opinions of an instance prim itself do not carry its children: the prototype does
            if ( index->IsInstance() && index->GetSiteNode( s ).IsLocal() )
                continue;
            CORE::CString::StringVector layerNames;
            index->GetSiteLayer( s ).GetChildren( index->GetSitePath( s ), layerNames );
            for ( size_t n=0; n<layerNames.size(); ++n )
                AddUnique( names, layerNames[ n ] );
            const CUsdValue* primOrder = spec.FindField( "primOrder" );
            if ( order.empty() && GUCEF_NULL != primOrder )
                for ( UInt32 i=0; i<primOrder->GetListItemCount(); ++i )
                    order.push_back( primOrder->GetListItem( i ).GetString() );
        }
        if ( !active )
        {
            names.clear();
            return;
        }
    }

    // relocations of the root layer stack move prims to another place
    for ( UInt32 r=0; r<m_rootStack->GetRelocateCount(); ++r )
    {
        const CUsdPath& source = m_rootStack->GetRelocateSource( r );
        const CUsdPath& target = m_rootStack->GetRelocateTarget( r );
        if ( source.GetParentPath() == path )
            for ( size_t n=0; n<names.size(); ++n )
                if ( names[ n ] == source.GetName() )
                {
                    names.erase( names.begin() + n );
                    break;
                }
        if ( target.GetParentPath() == path && !target.GetName().IsNULLOrEmpty() )
            AddUnique( names, target.GetName() );
    }

    if ( !order.empty() )
    {
        CORE::CString::StringVector ordered;
        for ( size_t o=0; o<order.size(); ++o )
            for ( size_t n=0; n<names.size(); ++n )
                if ( names[ n ] == order[ o ] )
                    AddUnique( ordered, names[ n ] );
        for ( size_t n=0; n<names.size(); ++n )
            AddUnique( ordered, names[ n ] );
        names = ordered;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdStage::GetMetadata( const CORE::CString& field, CUsdValue& out ) const
{GUCEF_TRACE;

    if ( !m_isOpen )
        return false;
    for ( UInt32 l=0; l<m_rootStack->GetLayerCount(); ++l )
        if ( m_rootStack->GetLayer( l ).GetField( CUsdPath::AbsoluteRoot(), field, out ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdStage::GetDefaultPrimName( void ) const
{GUCEF_TRACE;

    CUsdValue value;
    if ( GetMetadata( "defaultPrim", value ) )
        return value.GetString();
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Float64
CUsdStage::GetMetersPerUnit( void ) const
{GUCEF_TRACE;

    CUsdValue value;
    if ( GetMetadata( "metersPerUnit", value ) && CUsdValue::KIND_NUMERIC == value.GetKind() && value.GetNumberCount() > 0 && value.GetReal( 0 ) > 0 )
        return value.GetReal( 0 );
    return 0.01;
}

/*-------------------------------------------------------------------------*/

char
CUsdStage::GetUpAxis( void ) const
{GUCEF_TRACE;

    CUsdValue value;
    if ( GetMetadata( "upAxis", value ) && value.GetString() == "Z" )
        return 'Z';
    return 'Y';
}

/*-------------------------------------------------------------------------*/

Float64
CUsdStage::GetTimeCodesPerSecond( void ) const
{GUCEF_TRACE;

    CUsdValue value;
    if ( GetMetadata( "timeCodesPerSecond", value ) && CUsdValue::KIND_NUMERIC == value.GetKind() && value.GetNumberCount() > 0 && value.GetReal( 0 ) > 0 )
        return value.GetReal( 0 );
    if ( GetMetadata( "framesPerSecond", value ) && CUsdValue::KIND_NUMERIC == value.GetKind() && value.GetNumberCount() > 0 && value.GetReal( 0 ) > 0 )
        return value.GetReal( 0 );
    return 24;
}

/*-------------------------------------------------------------------------*/

bool
CUsdStage::GetTimeCodeRange( Float64& start, Float64& end ) const
{GUCEF_TRACE;

    CUsdValue first;
    CUsdValue last;
    if ( !GetMetadata( "startTimeCode", first ) || !GetMetadata( "endTimeCode", last ) || first.GetNumberCount() < 1 || last.GetNumberCount() < 1 )
        return false;
    start = first.GetReal( 0 );
    end = last.GetReal( 0 );
    return true;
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
