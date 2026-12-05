/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#include "gucefANIMATION_CAnimationResourceLoader.h"
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H
#include "gucefANIMATION_CAnimationGraphNodeRegistry.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CSUBGRAPHNODE_H
#include "gucefANIMATION_CSubGraphNode.h"
#define GUCEF_ANIMATION_CSUBGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CSUBGRAPHNODE_H ? */

#include "gucefANIMATION_CAnimationGraphDefinition.h"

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

const char* const CAnimationGraphDefinition::FormatName = "animgraph";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The graphs that are being loaded as sub-graphs, per thread: a graph that includes itself is found in it */
static MT::CMutex g_subGraphLoadLock;
static GUCEF::map< GUCEF::TThreadId, CORE::CString::StringSet > g_subGraphLoads;

/*-------------------------------------------------------------------------*/

static CORE::CString
NodePath( UInt32 index, const CORE::CString& id )
{GUCEF_TRACE;

    return "nodes[" + CORE::ToString( index ) + "] '" + id + "': ";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationGraphDefinition::CAnimationGraphDefinition( void )
    : CORE::CIDataNodeSerializable()
    , m_profileId()
    , m_parameters()
    , m_nodes()
    , m_authoredNodeCount( 0 )
    , m_rootId()
    , m_rootIndex( 0 )
    , m_evaluationOrder()
    , m_syncGroups()
    , m_clips()
    , m_subGraphs()
    , m_finalized( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationGraphDefinition::CAnimationGraphDefinition( const CAnimationGraphDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , m_profileId( src.m_profileId )
    , m_parameters( src.m_parameters )
    , m_nodes( src.m_nodes )
    , m_authoredNodeCount( src.m_authoredNodeCount )
    , m_rootId( src.m_rootId )
    , m_rootIndex( src.m_rootIndex )
    , m_evaluationOrder( src.m_evaluationOrder )
    , m_syncGroups( src.m_syncGroups )
    , m_clips( src.m_clips )
    , m_subGraphs( src.m_subGraphs )
    , m_finalized( src.m_finalized )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationGraphDefinition::~CAnimationGraphDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationGraphDefinition&
CAnimationGraphDefinition::operator=( const CAnimationGraphDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_profileId = src.m_profileId;
        m_parameters = src.m_parameters;
        m_nodes = src.m_nodes;
        m_authoredNodeCount = src.m_authoredNodeCount;
        m_rootId = src.m_rootId;
        m_rootIndex = src.m_rootIndex;
        m_evaluationOrder = src.m_evaluationOrder;
        m_syncGroups = src.m_syncGroups;
        m_clips = src.m_clips;
        m_subGraphs = src.m_subGraphs;
        m_finalized = src.m_finalized;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::Clear( void )
{GUCEF_TRACE;

    *this = CAnimationGraphDefinition();
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::SetProfileId( const CORE::CString& profileId )
{GUCEF_TRACE;

    m_profileId = profileId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphDefinition::GetProfileId( void ) const
{GUCEF_TRACE;

    return m_profileId;
}

/*-------------------------------------------------------------------------*/

CAnimationParameterBlock&
CAnimationGraphDefinition::GetParameters( void )
{GUCEF_TRACE;

    m_finalized = false;
    return m_parameters;
}

/*-------------------------------------------------------------------------*/

const CAnimationParameterBlock&
CAnimationGraphDefinition::GetParameters( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_parameters;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDefinition::AddNode( const CAnimationGraphNodeDefinition& node )
{GUCEF_TRACE;

    m_finalized = false;
    m_nodes.resize( m_authoredNodeCount );
    m_nodes.push_back( node );
    m_nodes.back().scope.Clear();
    m_nodes.back().inputs.clear();
    m_nodes.back().settings.SetAttribute( "id", node.id );
    m_nodes.back().settings.SetAttribute( "kind", node.kind );
    return m_authoredNodeCount++;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::SetRootId( const CORE::CString& rootId )
{GUCEF_TRACE;

    m_finalized = false;
    m_rootId = rootId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphDefinition::GetRootId( void ) const
{GUCEF_TRACE;

    return m_rootId;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::ValidateNode( const CAnimationGraphNodeDefinition& node, CORE::CString::StringVector& inputs, CORE::CString& problem ) const
{GUCEF_TRACE;

    return CAnimationGlobal::Instance()->GetGraphNodeRegistry().ValidateNode( node, m_parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::CollectClipPaths( const CAnimationGraphNodeDefinition& node, CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    CAnimationGlobal::Instance()->GetGraphNodeRegistry().CollectClipPaths( node, paths );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::ExpandSubGraph( UInt32 index, UInt32& root, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString path = m_nodes[ index ].GetString( "graph" );
    TSubGraphMap::const_iterator found = m_subGraphs.find( path );
    if ( m_subGraphs.end() == found || (*found).second.IsNULL() )
    {
        problem = "graph: the sub-graph \"" + path + "\" is not loaded";
        return false;
    }
    // held by a copy of the pointer: the map may change below
    const TAnimationGraphDefinitionPtr childPtr = (*found).second;
    const CAnimationGraphDefinition& child = *childPtr;
    if ( !child.IsFinalized() )
    {
        problem = "graph: the sub-graph \"" + path + "\" is not finalised";
        return false;
    }
    // parameters are bound by name
    const CAnimationParameterBlock& childParameters = child.GetParameters();
    for ( UInt32 p=0; p<childParameters.GetParameterCount(); ++p )
    {
        const CAnimationParameterBlock::SParameterInfo& info = childParameters.GetParameterInfo( p );
        const UInt32 own = m_parameters.GetParameterIndex( info.name );
        if ( CAnimationParameterBlock::InvalidIndex == own )
        {
            problem = "graph: the parameter \"" + info.name + "\" of the sub-graph \"" + path + "\" is not a parameter of this graph";
            return false;
        }
        if ( m_parameters.GetType( own ) != info.type )
        {
            problem = "graph: the parameter \"" + info.name + "\" of the sub-graph \"" + path + "\" has another type in this graph";
            return false;
        }
    }
    // the nodes the root of the sub-graph reaches, their inputs mapped to the indices here
    const CORE::CString prefix = m_nodes[ index ].id + "/";
    const TUInt32Vector& order = child.GetEvaluationOrder();
    TUInt32Vector mapped( child.GetNodeCount(), 0xFFFFFFFF );
    const UInt32 first = static_cast< UInt32 >( m_nodes.size() );
    for ( size_t e=0; e<order.size(); ++e )
        mapped[ order[ e ] ] = first + static_cast< UInt32 >( e );
    for ( size_t e=0; e<order.size(); ++e )
    {
        CAnimationGraphNodeDefinition node = child.GetNode( order[ e ] );
        node.id = prefix + node.id;
        node.scope = prefix + node.scope;
        for ( size_t i=0; i<node.inputs.size(); ++i )
            node.inputs[ i ] = mapped[ node.inputs[ i ] ];
        m_nodes.push_back( node );
    }
    root = mapped[ child.GetRootIndex() ];
    // the clips of the sub-graph
    TClipMap::const_iterator clip = child.m_clips.begin();
    while ( clip != child.m_clips.end() )
    {
        if ( m_clips.end() == m_clips.find( (*clip).first ) )
            m_clips[ (*clip).first ] = (*clip).second;
        ++clip;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::Finalize( CORE::CString* problem )
{GUCEF_TRACE;

    m_finalized = false;
    CORE::CString reason;

    // the nodes of the sub-graphs join after the nodes of the file
    m_nodes.resize( m_authoredNodeCount );
    TUInt32Vector subGraphRoots( m_authoredNodeCount, 0xFFFFFFFF );
    for ( UInt32 n=0; n<m_authoredNodeCount && reason.IsNULLOrEmpty(); ++n )
    {
        if ( m_nodes[ n ].kind != CSubGraphNode::KindName )
            continue;
        CORE::CString nodeProblem;
        if ( !ExpandSubGraph( n, subGraphRoots[ n ], nodeProblem ) )
            reason = NodePath( n, m_nodes[ n ].id ) + nodeProblem;
    }
    const UInt32 count = static_cast< UInt32 >( m_nodes.size() );

    // ids
    GUCEF::map< CORE::CString, UInt32 > indices;
    for ( UInt32 n=0; n<count && reason.IsNULLOrEmpty(); ++n )
    {
        const CORE::CString& id = m_nodes[ n ].id;
        if ( id.IsNULLOrEmpty() )
            reason = NodePath( n, id ) + "the node has no id";
        else
        if ( indices.end() != indices.find( id ) )
            reason = NodePath( n, id ) + "the id is used by nodes[" + CORE::ToString( indices[ id ] ) + "] too";
        else
            indices[ id ] = n;
    }
    if ( reason.IsNULLOrEmpty() )
    {
        if ( m_rootId.IsNULLOrEmpty() )
            reason = "root: no root node is named";
        else
        if ( indices.end() == indices.find( m_rootId ) )
            reason = "root: no node has the id \"" + m_rootId + "\"";
    }

    // settings and inputs
    TUInt32Vector parents( count, 0xFFFFFFFF );
    for ( UInt32 n=0; n<count && reason.IsNULLOrEmpty(); ++n )
    {
        CAnimationGraphNodeDefinition& node = m_nodes[ n ];
        if ( n >= m_authoredNodeCount )
        {
            // a node of a sub-graph: validated and resolved there
            for ( size_t i=0; i<node.inputs.size(); ++i )
            {
                const UInt32 input = node.inputs[ i ];
                if ( input >= count || 0xFFFFFFFF != parents[ input ] )
                {
                    reason = NodePath( n, node.id ) + "the inputs of the sub-graph node are inconsistent";
                    break;
                }
                parents[ input ] = n;
            }
            continue;
        }
        node.inputs.clear();
        CORE::CString::StringVector inputs;
        CORE::CString nodeProblem;
        if ( !ValidateNode( node, inputs, nodeProblem ) )
        {
            reason = NodePath( n, node.id ) + nodeProblem;
            break;
        }
        for ( size_t i=0; i<inputs.size(); ++i )
        {
            GUCEF::map< CORE::CString, UInt32 >::iterator found = indices.find( inputs[ i ] );
            if ( indices.end() == found )
            {
                reason = NodePath( n, node.id ) + "the input \"" + inputs[ i ] + "\" is not a node";
                break;
            }
            const UInt32 input = (*found).second;
            if ( input == n )
            {
                reason = NodePath( n, node.id ) + "the node is its own input";
                break;
            }
            if ( 0xFFFFFFFF != parents[ input ] )
            {
                reason = NodePath( n, node.id ) + "the input \"" + inputs[ i ] + "\" is the input of \"" + m_nodes[ parents[ input ] ].id + "\" already";
                break;
            }
            parents[ input ] = n;
            node.inputs.push_back( input );
        }
        if ( reason.IsNULLOrEmpty() && 0xFFFFFFFF != subGraphRoots[ n ] )
        {
            parents[ subGraphRoots[ n ] ] = n;
            node.inputs.push_back( subGraphRoots[ n ] );
        }
    }

    // the evaluation order from the root, inputs first; a cycle is an input reached again on the path
    m_evaluationOrder.clear();
    if ( reason.IsNULLOrEmpty() )
    {
        m_rootIndex = indices[ m_rootId ];
        TUInt32Vector state( count, 0 );            // 0 unseen, 1 on the path, 2 done
        TUInt32Vector stack;
        TUInt32Vector next;
        stack.push_back( m_rootIndex );
        next.push_back( 0 );
        state[ m_rootIndex ] = 1;
        while ( !stack.empty() && reason.IsNULLOrEmpty() )
        {
            const UInt32 node = stack.back();
            if ( next.back() < m_nodes[ node ].inputs.size() )
            {
                const UInt32 input = m_nodes[ node ].inputs[ next.back()++ ];
                if ( 1 == state[ input ] )
                    reason = NodePath( node, m_nodes[ node ].id ) + "the input \"" + m_nodes[ input ].id + "\" makes a cycle";
                else
                if ( 0 == state[ input ] )
                {
                    state[ input ] = 1;
                    stack.push_back( input );
                    next.push_back( 0 );
                }
                continue;
            }
            state[ node ] = 2;
            m_evaluationOrder.push_back( node );
            stack.pop_back();
            next.pop_back();
        }
        if ( reason.IsNULLOrEmpty() )
        {
            for ( UInt32 n=0; n<count; ++n )
            {
                if ( 0 == state[ n ] )
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AnimationGraphDefinition: " << NodePath( n, m_nodes[ n ].id ) << "the root does not reach the node, instances leave it out" );
            }
        }
    }

    // the sync groups of the nodes the root reaches
    m_syncGroups.clear();
    if ( reason.IsNULLOrEmpty() )
    {
        CORE::CString::StringSet groups;
        for ( size_t e=0; e<m_evaluationOrder.size(); ++e )
        {
            const CORE::CString group = m_nodes[ m_evaluationOrder[ e ] ].GetString( "sync" );
            if ( !group.IsNULLOrEmpty() )
                groups.insert( group );
        }
        m_syncGroups.assign( groups.begin(), groups.end() );
    }

    if ( !reason.IsNULLOrEmpty() )
    {
        m_nodes.resize( m_authoredNodeCount );
        m_evaluationOrder.clear();
        m_syncGroups.clear();
        if ( GUCEF_NULL != problem )
            *problem = reason;
        return false;
    }
    m_finalized = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::IsFinalized( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_finalized;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDefinition::GetNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_nodes.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDefinition::GetAuthoredNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_authoredNodeCount;
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphNodeDefinition&
CAnimationGraphDefinition::GetNode( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_nodes.size() );
    return m_nodes[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationGraphDefinition::FindNode( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( m_nodes[ n ].id == id )
            return static_cast< Int32 >( n );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDefinition::GetRootIndex( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootIndex;
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphDefinition::TUInt32Vector&
CAnimationGraphDefinition::GetEvaluationOrder( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_evaluationOrder;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDefinition::GetSyncGroupCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_syncGroups.size() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphDefinition::GetSyncGroupName( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_syncGroups.size() ? m_syncGroups[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationGraphDefinition::FindSyncGroup( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<m_syncGroups.size(); ++g )
    {
        if ( m_syncGroups[ g ] == name )
            return static_cast< Int32 >( g );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::GetClipPaths( CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    if ( m_finalized )
    {
        for ( size_t e=0; e<m_evaluationOrder.size(); ++e )
            CollectClipPaths( m_nodes[ m_evaluationOrder[ e ] ], paths );
        return;
    }
    for ( size_t n=0; n<m_nodes.size(); ++n )
        CollectClipPaths( m_nodes[ n ], paths );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::SetClip( const CORE::CString& path, const TAnimationClipPtr& clip )
{GUCEF_TRACE;

    if ( clip.IsNULL() )
        m_clips.erase( path );
    else
        m_clips[ path ] = clip;
}

/*-------------------------------------------------------------------------*/

TAnimationClipPtr
CAnimationGraphDefinition::GetClip( const CORE::CString& path ) const
{GUCEF_TRACE;

    TClipMap::const_iterator i = m_clips.find( path );
    return m_clips.end() != i ? (*i).second : TAnimationClipPtr();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::HasAllClips( CORE::CString::StringSet* missing ) const
{GUCEF_TRACE;

    CORE::CString::StringSet paths;
    GetClipPaths( paths );
    bool all = true;
    CORE::CString::StringSet::const_iterator i = paths.begin();
    while ( i != paths.end() )
    {
        if ( m_clips.end() == m_clips.find( *i ) )
        {
            all = false;
            if ( GUCEF_NULL != missing )
                missing->insert( *i );
        }
        ++i;
    }
    return all;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::LoadClips( CORE::CString* reason )
{GUCEF_TRACE;

    CAnimationResourceLoader loader;
    CORE::CString::StringSet paths;
    GetClipPaths( paths );
    bool ok = true;
    CORE::CString::StringSet::const_iterator i = paths.begin();
    while ( i != paths.end() )
    {
        if ( m_clips.end() == m_clips.find( *i ) )
        {
            TAnimationClipPtr clip;
            CORE::CString why;
            CORE::CString failed = *i;
            if ( loader.LoadClip( *i, clip, &why ) )
            {
                m_clips[ *i ] = clip;

                // the reference of an additive clip against another clip
                const CORE::CString& reference = clip->GetInfo().additiveReferenceClip;
                if ( ANIMATIONADDITIVEKIND_REFERENCE_CLIP == clip->GetInfo().additiveKind && !reference.IsNULLOrEmpty() &&
                     m_clips.end() == m_clips.find( reference ) )
                {
                    TAnimationClipPtr referenceClip;
                    if ( loader.LoadClip( reference, referenceClip, &why ) )
                        m_clips[ reference ] = referenceClip;
                    else
                    {
                        ok = false;
                        failed = reference;
                    }
                }
            }
            else
                ok = false;
            if ( !ok && GUCEF_NULL != reason && reason->IsNULLOrEmpty() )
                *reason = "the clip \"" + failed + "\": " + why;
        }
        ++i;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::GetSubGraphPaths( CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    for ( UInt32 n=0; n<m_authoredNodeCount && n<m_nodes.size(); ++n )
    {
        if ( m_nodes[ n ].kind == CSubGraphNode::KindName )
        {
            const CORE::CString path = m_nodes[ n ].GetString( "graph" );
            if ( !path.IsNULLOrEmpty() )
                paths.insert( path );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDefinition::SetSubGraph( const CORE::CString& path, const TAnimationGraphDefinitionPtr& graph )
{GUCEF_TRACE;

    m_finalized = false;
    if ( graph.IsNULL() )
        m_subGraphs.erase( path );
    else
        m_subGraphs[ path ] = graph;
}

/*-------------------------------------------------------------------------*/

TAnimationGraphDefinitionPtr
CAnimationGraphDefinition::GetSubGraph( const CORE::CString& path ) const
{GUCEF_TRACE;

    TSubGraphMap::const_iterator i = m_subGraphs.find( path );
    return m_subGraphs.end() != i ? (*i).second : TAnimationGraphDefinitionPtr();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::LoadSubGraphs( CORE::CString* reason )
{GUCEF_TRACE;

    CORE::CString::StringSet paths;
    GetSubGraphPaths( paths );
    const GUCEF::TThreadId thread = MT::GetCurrentThreadID();
    CORE::CString::StringSet::const_iterator i = paths.begin();
    while ( i != paths.end() )
    {
        const CORE::CString& path = *i;
        ++i;
        if ( m_subGraphs.end() != m_subGraphs.find( path ) )
            continue;
        {
            MT::CObjectScopeLock lock( &g_subGraphLoadLock );
            CORE::CString::StringSet& loading = g_subGraphLoads[ thread ];
            if ( loading.end() != loading.find( path ) )
            {
                if ( GUCEF_NULL != reason )
                    *reason = "the sub-graph \"" + path + "\" includes itself";
                return false;
            }
            loading.insert( path );
        }
        TAnimationGraphDefinitionPtr graph;
        CORE::CString why;
        const bool loaded = CAnimationResourceLoader().LoadGraph( path, graph, &why );
        {
            MT::CObjectScopeLock lock( &g_subGraphLoadLock );
            CORE::CString::StringSet& loading = g_subGraphLoads[ thread ];
            loading.erase( path );
            if ( loading.empty() )
                g_subGraphLoads.erase( thread );
        }
        if ( !loaded )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the sub-graph \"" + path + "\" cannot be loaded: " + why;
            return false;
        }
        SetSubGraph( path, graph );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::Serialize( CORE::CDataNode& domRootNode                            ,
                                      const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion ) )
        return false;
    if ( !m_profileId.IsNULLOrEmpty() && !domRootNode.SetAttribute( "profile", m_profileId ) )
        return false;
    CORE::CDataNode* parameters = domRootNode.AddChild( CORE::CString( "parameters" ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == parameters || !m_parameters.Serialize( *parameters ) )
        return false;
    if ( !domRootNode.SetAttribute( "root", m_rootId ) )
        return false;
    CORE::CDataNode* nodes = domRootNode.AddChild( CORE::CString( "nodes" ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == nodes )
        return false;
    for ( UInt32 n=0; n<m_authoredNodeCount && n<m_nodes.size(); ++n )
    {
        CORE::CDataNode* node = nodes->AddChild( m_nodes[ n ].settings );
        if ( GUCEF_NULL == node )
            return false;
        node->SetName( CORE::CString( "node" ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::Read( const CORE::CDataNode& domRootNode, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
    {
        problem = "not a document of format \"" + CORE::CString( FormatName ) + "\" up to version " + CORE::ToString( FormatVersion );
        return false;
    }
    CAnimationGraphDefinition parsed;
    parsed.m_clips = m_clips;
    parsed.m_subGraphs = m_subGraphs;
    parsed.m_profileId = ReadStringMember( domRootNode, "profile" );
    parsed.m_rootId = ReadStringMember( domRootNode, "root" );
    const CORE::CDataNode* parameters = domRootNode.FindChild( "parameters" );
    if ( GUCEF_NULL != parameters && !parsed.m_parameters.Deserialize( *parameters, problem ) )
        return false;
    const CORE::CDataNode* nodes = domRootNode.FindChild( "nodes" );
    if ( GUCEF_NULL != nodes )
    {
        CORE::CDataNode::const_iterator i = nodes->ConstBegin();
        while ( i != nodes->ConstEnd() )
        {
            CAnimationGraphNodeDefinition node;
            node.settings = *(*i);
            node.id = ReadStringMember( node.settings, "id" );
            node.kind = ReadStringMember( node.settings, "kind" );
            parsed.m_nodes.push_back( node );
            ++i;
        }
    }
    parsed.m_authoredNodeCount = static_cast< UInt32 >( parsed.m_nodes.size() );
    if ( !parsed.LoadSubGraphs( &problem ) )
        return false;
    if ( !parsed.Finalize( &problem ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                        const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( Read( domRootNode, problem ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationGraphDefinition: Invalid graph: " << problem );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationGraphDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationGraphDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CAnimationGraphDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
