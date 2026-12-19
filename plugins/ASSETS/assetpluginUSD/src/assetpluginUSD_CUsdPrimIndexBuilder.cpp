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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H
#include "assetpluginUSD_CUsdAssetResolver.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "assetpluginUSD_CUsdPrimIndexBuilder.h"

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

static bool
ContainsKey( const CORE::CString::StringVector& keys, const CORE::CString& key )
{GUCEF_TRACE;

    for ( size_t i=0; i<keys.size(); ++i )
        if ( keys[ i ] == key )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CUsdPrimIndexBuilder::CUsdPrimIndexBuilder( const CUsdStage& stage )
    : m_stage( &stage )
    , m_primPath()
    , m_selectionSets()
    , m_selections()
    , m_warnings()
    , m_currentNodes( GUCEF_NULL )
    , m_currentSpecializes( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::ComposeItems( const CUsdPrimNode& node, const char* field, CUsdListOpComposer::TItemVector& items, CUsdListOpComposer::TTagVector& tags ) const
{GUCEF_TRACE;

    const CUsdLayerStack* stack = node.GetLayerStack();
    for ( UInt32 l=stack->GetLayerCount(); l>0; --l )
    {
        const CUsdSpec* spec = stack->GetLayer( l - 1 ).FindSpec( node.GetPath() );
        const CUsdValue* value = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( field );
        if ( GUCEF_NULL != value )
            CUsdListOpComposer::Apply( *value, l - 1, items, tags );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::CollectSelections( const TNodeVector& nodes, CORE::CString::StringVector& sets, CORE::CString::StringVector& selections ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const CUsdLayerStack* stack = nodes[ n ].GetLayerStack();
        for ( UInt32 l=0; l<stack->GetLayerCount(); ++l )
        {
            const CUsdSpec* spec = stack->GetLayer( l ).FindSpec( nodes[ n ].GetPath() );
            const CUsdValue* value = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( "variantSelection" );
            if ( GUCEF_NULL == value )
                continue;
            for ( UInt32 e=0; e<value->GetEntryCount(); ++e )
            {
                if ( ContainsKey( sets, value->GetEntryKey( e ) ) )
                    continue;
                sets.push_back( value->GetEntryKey( e ) );
                selections.push_back( value->GetEntryValue( e ).GetString() );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimIndexBuilder::FindSelection( const CORE::CString& set, CORE::CString& selection ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_selectionSets.size(); ++i )
        if ( m_selectionSets[ i ] == set )
        {
            selection = m_selections[ i ];
            return !selection.IsNULLOrEmpty();
        }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::AddClassNodes( const CUsdPrimNode& node, const CUsdPath& classPath, CUsdPrimNode::EArc arc, TNodeVector& target, CORE::CString::StringVector& chain )
{GUCEF_TRACE;

    if ( !classPath.IsPrimPath() )
    {
        m_warnings.push_back( "The path " + classPath.GetText() + " of an inherits or specializes arc of " + m_primPath.GetText() + " is not a prim path" );
        return;
    }
    if ( classPath == m_primPath || ContainsKey( chain, "class|" + classPath.GetText() ) )
    {
        m_warnings.push_back( "The prim " + m_primPath.GetText() + " inherits or specializes from a prim that is part of its own composition: " + classPath.GetText() );
        return;
    }
    // a class below the prim itself is made of the places the prim has so far, moved down to the class
    const CORE::CString prefix = m_primPath.GetText() + "/";
    if ( classPath.GetText().StartsWith( prefix ) && GUCEF_NULL != m_currentNodes && GUCEF_NULL != m_currentSpecializes )
    {
        const CORE::CString relative = classPath.GetText().SubstrFromRange( prefix.Length(), classPath.GetText().Length() );
        CORE::CString::StringVector names;
        CORE::CString part;
        for ( UInt32 c=0; c<=relative.Length(); ++c )
        {
            if ( c == relative.Length() || '/' == relative[ c ] )
            {
                names.push_back( part );
                part.Clear();
            }
            else
                part += CORE::CString( relative.C_String() + c, 1 );
        }
        const size_t count = m_currentNodes->size();
        for ( size_t i=0; i<count; ++i )
        {
            CUsdPrimNode candidate( (*m_currentNodes)[ i ] );
            for ( size_t n=0; n<names.size(); ++n )
                candidate = candidate.MakeChild( names[ n ] );
            candidate.SetArc( arc );
            candidate.SetIsLocal( false );
            candidate.AddPathMap( classPath, m_primPath );
            AddWithArcs( candidate, target, *m_currentSpecializes, chain );
        }
        return;
    }

    const CUsdPrimIndex* classIndex = m_stage->AcquireIndex( classPath );
    if ( GUCEF_NULL == classIndex )
    {
        m_warnings.push_back( "The prim " + m_primPath.GetText() + " inherits or specializes " + classPath.GetText() + ", whose composition depends on the prim: the arc is ignored" );
        return;
    }
    for ( UInt32 i=0; i<classIndex->GetNodeCount(); ++i )
    {
        CUsdPrimNode copy( classIndex->GetNode( i ) );
        copy.SetArc( arc );
        copy.SetIsLocal( false );
        copy.AddPathMap( classPath, m_primPath );
        target.push_back( copy );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::AddVariants( const CUsdPrimNode& node, TNodeVector& nodes, TNodeVector& specializes, CORE::CString::StringVector& chain )
{GUCEF_TRACE;

    const CUsdLayerStack* stack = node.GetLayerStack();
    CORE::CString::StringVector setNames;
    for ( UInt32 l=0; l<stack->GetLayerCount(); ++l )
    {
        const CUsdSpec* spec = stack->GetLayer( l ).FindSpec( node.GetPath() );
        const CUsdValue* value = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( "variantSetChildren" );
        if ( GUCEF_NULL == value )
            continue;
        for ( UInt32 i=0; i<value->GetListItemCount(); ++i )
            if ( !ContainsKey( setNames, value->GetListItem( i ).GetString() ) )
                setNames.push_back( value->GetListItem( i ).GetString() );
    }
    for ( size_t s=0; s<setNames.size(); ++s )
    {
        CORE::CString selection;
        if ( !FindSelection( setNames[ s ], selection ) )
            continue;
        CUsdPrimNode variant( node );
        variant.SetPath( node.GetPath().AppendElementToken( "{" + setNames[ s ] + "=" + selection + "}" ) );
        variant.SetArc( CUsdPrimNode::ARC_VARIANT );
        AddWithArcs( variant, nodes, specializes, chain );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::AddReferences( const CUsdPrimNode& node, const char* field, CUsdPrimNode::EArc arc, TNodeVector& nodes, TNodeVector& specializes, CORE::CString::StringVector& chain )
{GUCEF_TRACE;

    CUsdListOpComposer::TItemVector items;
    CUsdListOpComposer::TTagVector tags;
    ComposeItems( node, field, items, tags );
    const CUsdLayerStack* stack = node.GetLayerStack();
    CUsdAssetResolver& resolver = m_stage->GetResolver();

    for ( size_t i=0; i<items.size(); ++i )
    {
        const CUsdValue& reference = items[ i ];
        if ( CUsdValue::KIND_REFERENCE != reference.GetKind() && CUsdValue::KIND_PAYLOAD != reference.GetKind() )
            continue;
        const UInt32 layerIndex = tags[ i ];
        const CUsdLayerStack* targetStack = stack;
        if ( !reference.GetAssetPath().IsNULLOrEmpty() )
        {
            const CORE::CString identifier = resolver.Resolve( stack->GetLayerIdentifier( layerIndex ), reference.GetAssetPath() );
            CORE::CString error;
            if ( identifier.IsNULLOrEmpty() )
            {
                m_warnings.push_back( "The file " + reference.GetAssetPath() + " that " + m_primPath.GetText() + " refers to is not found" );
                continue;
            }
            targetStack = m_stage->AcquireLayerStack( identifier, error );
            if ( GUCEF_NULL == targetStack )
            {
                m_warnings.push_back( "The file " + identifier + " that " + m_primPath.GetText() + " refers to is not read: " + error );
                continue;
            }
        }
        CUsdPath targetPath;
        if ( reference.GetPrimPath().IsNULLOrEmpty() )
        {
            CUsdValue defaultPrim;
            if ( targetStack->GetLayerCount() == 0 || !targetStack->GetLayer( 0 ).GetField( CUsdPath::AbsoluteRoot(), "defaultPrim", defaultPrim ) || defaultPrim.GetString().IsNULLOrEmpty() )
            {
                m_warnings.push_back( "The reference of " + m_primPath.GetText() + " to " + targetStack->GetIdentifier() + " names no prim and the file has no default prim" );
                continue;
            }
            targetPath = CUsdPath::AbsoluteRoot().AppendChild( defaultPrim.GetString() );
        }
        else
            targetPath = CUsdPath( reference.GetPrimPath() );

        CUsdPrimNode target;
        target.SetLayerStack( targetStack );
        target.SetPath( targetPath );
        target.SetArc( arc );
        target.SetIsLocal( false );
        if ( ContainsKey( chain, target.GetKey() ) )
        {
            m_warnings.push_back( "The reference of " + m_primPath.GetText() + " to " + targetPath.GetText() + " in " + targetStack->GetIdentifier() + " is a cycle" );
            continue;
        }

        // the time of the target goes through the offset of the reference, the offset of the layer that authored it and the offset of the node
        const Float64 layerScale = stack->GetLayerScale( layerIndex );
        const Float64 layerOffset = stack->GetLayerOffset( layerIndex );
        const Float64 arcScale = reference.GetLayerOffsetScale();
        const Float64 arcOffset = reference.GetLayerOffsetOffset();
        const Float64 scale = node.GetScale() * layerScale * arcScale;
        const Float64 offset = node.GetScale() * ( layerScale * arcOffset + layerOffset ) + node.GetOffset();
        target.SetTimeMap( offset, scale );

        target.AddPathMap( targetPath, node.GetPath() );
        for ( UInt32 m=0; m<node.GetPathMapCount(); ++m )
            target.AddPathMap( node.GetPathMapFrom( m ), node.GetPathMapTo( m ) );
        AddWithArcs( target, nodes, specializes, chain );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::AddWithArcs( const CUsdPrimNode& node, TNodeVector& nodes, TNodeVector& specializes, CORE::CString::StringVector& chain )
{GUCEF_TRACE;

    const CUsdLayerStack* stack = node.GetLayerStack();
    bool hasSpec = false;
    for ( UInt32 l=0; l<stack->GetLayerCount() && !hasSpec; ++l )
        hasSpec = stack->GetLayer( l ).HasSpec( node.GetPath() );
    if ( !hasSpec )
        return;

    nodes.push_back( node );
    chain.push_back( node.GetKey() );

    CUsdListOpComposer::TItemVector items;
    CUsdListOpComposer::TTagVector tags;
    ComposeItems( node, "inheritPaths", items, tags );
    for ( size_t i=0; i<items.size(); ++i )
        AddClassNodes( node, node.MapToStage( CUsdPath( items[ i ].GetString() ) ), CUsdPrimNode::ARC_INHERIT, nodes, chain );

    AddVariants( node, nodes, specializes, chain );
    AddReferences( node, "references", CUsdPrimNode::ARC_REFERENCE, nodes, specializes, chain );
    AddReferences( node, "payload", CUsdPrimNode::ARC_PAYLOAD, nodes, specializes, chain );

    items.clear();
    tags.clear();
    ComposeItems( node, "specializes", items, tags );
    for ( size_t i=0; i<items.size(); ++i )
        AddClassNodes( node, node.MapToStage( CUsdPath( items[ i ].GetString() ) ), CUsdPrimNode::ARC_SPECIALIZE, specializes, chain );

    chain.pop_back();
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimIndexBuilder::Compose( const TNodeVector& seeds, TNodeVector& nodes )
{GUCEF_TRACE;

    nodes.clear();
    TNodeVector specializes;
    m_currentNodes = &nodes;
    m_currentSpecializes = &specializes;
    for ( size_t i=0; i<seeds.size(); ++i )
    {
        CORE::CString::StringVector chain;
        AddWithArcs( seeds[ i ], nodes, specializes, chain );
    }
    for ( size_t i=0; i<specializes.size(); ++i )
        nodes.push_back( specializes[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimIndexBuilder::MakeSeeds( const CUsdPath& path, TNodeVector& seeds, bool& isProxy, CUsdPrimIndex& out )
{GUCEF_TRACE;

    isProxy = false;
    const CUsdPath parent = path.GetParentPath();
    const CUsdLayerStack* rootStack = m_stage->GetRootLayerStack();
    if ( parent.IsAbsoluteRoot() )
    {
        CUsdPrimNode root;
        root.SetLayerStack( rootStack );
        root.SetPath( path );
        root.SetArc( CUsdPrimNode::ARC_ROOT );
        root.SetIsLocal( true );
        seeds.push_back( root );
    }
    else
    {
        const CUsdPrimIndex* parentIndex = m_stage->AcquireIndex( parent );
        if ( GUCEF_NULL == parentIndex )
            return false;
        const CORE::CString name = path.GetName();
        isProxy = parentIndex->IsInstance() || parentIndex->IsInstanceProxy();
        for ( UInt32 i=0; i<parentIndex->GetNodeCount(); ++i )
        {
            const CUsdPrimNode& node = parentIndex->GetNode( i );
            // the local opinions below an instance are not part of it
            if ( isProxy && node.IsLocal() )
                continue;
            seeds.push_back( node.MakeChild( name ) );
        }
    }

    // a prim that is the target of a relocation takes the opinions of its source: the ones that are not at the source itself
    for ( UInt32 r=0; r<rootStack->GetRelocateCount(); ++r )
    {
        if ( rootStack->GetRelocateTarget( r ) != path )
            continue;
        const CUsdPath& source = rootStack->GetRelocateSource( r );
        const CUsdPrimIndex* sourceIndex = m_stage->AcquireIndex( source );
        if ( GUCEF_NULL == sourceIndex )
            break;
        for ( UInt32 i=0; i<sourceIndex->GetNodeCount(); ++i )
        {
            CUsdPrimNode node( sourceIndex->GetNode( i ) );
            if ( node.IsLocal() && node.GetPath() == source )
                continue;
            if ( node.IsLocal() )
                node.SetIsLocal( false );
            node.SetArc( CUsdPrimNode::ARC_RELOCATE );
            seeds.push_back( node );
        }
        out.AddWarning( "The prim " + path.GetText() + " is the relocation of " + source.GetText() );
        break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimIndexBuilder::Build( const CUsdPath& path, CUsdPrimIndex& out )
{GUCEF_TRACE;

    m_primPath = path;
    out.SetPath( path );

    TNodeVector seeds;
    bool isProxy = false;
    if ( !MakeSeeds( path, seeds, isProxy, out ) )
        return false;

    // the selections of the nodes found so far decide which variants are added, which can bring selections of their own
    TNodeVector nodes;
    m_selectionSets.clear();
    m_selections.clear();
    Compose( seeds, nodes );
    for ( UInt32 round=0; round<(UInt32) ( nodes.size() + 8 ); ++round )
    {
        CORE::CString::StringVector sets;
        CORE::CString::StringVector selections;
        CollectSelections( nodes, sets, selections );
        if ( sets == m_selectionSets && selections == m_selections )
            break;
        m_selectionSets = sets;
        m_selections = selections;
        m_warnings.clear();
        Compose( seeds, nodes );
    }

    for ( size_t i=0; i<nodes.size(); ++i )
        out.AddNode( nodes[ i ] );
    out.BuildSites();
    for ( size_t i=0; i<m_warnings.size(); ++i )
        out.AddWarning( m_warnings[ i ] );

    // instances: instanceable prims whose content comes from arcs share a prototype with the prims of the same arcs
    if ( isProxy )
    {
        const CUsdPrimIndex* parentIndex = m_stage->AcquireIndex( path.GetParentPath() );
        out.SetIsInstanceProxy( true );
        out.SetSourcePath( parentIndex->GetSourcePath().AppendChild( path.GetName() ) );
        return true;
    }
    out.SetSourcePath( path );
    bool instanceable = false;
    CORE::CString key;
    for ( UInt32 s=0; s<out.GetSiteCount(); ++s )
    {
        const CUsdValue* value = out.GetSiteSpec( s ).FindField( "instanceable" );
        if ( GUCEF_NULL != value )
        {
            instanceable = CUsdValue::KIND_NUMERIC == value->GetKind() && value->GetNumberCount() > 0 && 0 != value->GetInt( 0 );
            break;
        }
    }
    if ( instanceable )
    {
        for ( UInt32 i=0; i<out.GetNodeCount(); ++i )
            if ( !out.GetNode( i ).IsLocal() )
                key += out.GetNode( i ).GetKey() + "#" + CORE::UInt32ToString( (UInt32) out.GetNode( i ).GetArc() ) + ";";
        if ( !key.IsNULLOrEmpty() )
        {
            out.SetIsInstance( true );
            out.SetInstanceKey( key );
            out.SetSourcePath( m_stage->AcquirePrototypePath( key ) );
        }
    }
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
