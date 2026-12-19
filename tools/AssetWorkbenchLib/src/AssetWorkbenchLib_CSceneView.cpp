/*
 *  AssetWorkbenchLib: the scene view: a scene file in a stage with a tree of nodes and objects, selection and framing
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

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetWorkbenchLib_CSceneView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The name a kind of object has in the tree of the content browser */
CORE::CString
GetKindName( CStageSceneObjectInfo::EKind kind )
{
    switch ( kind )
    {
        case CStageSceneObjectInfo::KIND_ENTITY:            return "entity";
        case CStageSceneObjectInfo::KIND_ITEM:              return "item";
        case CStageSceneObjectInfo::KIND_LIGHT:             return "light";
        case CStageSceneObjectInfo::KIND_CAMERA:            return "camera";
        case CStageSceneObjectInfo::KIND_PARTICLESYSTEM:    return "particles";
        default:                                            return "object";
    }
}

Float32
BiggestSide( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box )
{
    if ( box.IsEmpty() )
        return 0.0f;
    return std::max( box.max.x - box.min.x, std::max( box.max.y - box.min.y, box.max.z - box.min.z ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The problem list of a scene view whose stage makes no scene */
const CORE::CString::StringVector&
NoProblems( void )
{GUCEF_TRACE;

    static const CORE::CString::StringVector none;
    return none;
}

}

/*-------------------------------------------------------------------------*/

CSceneView::CSceneView( CIWorkbenchStage& stage )
    : m_stage( stage )
    , m_scene( stage.CreateScene() )
    , m_tree( GUCEF_NEW CSceneTreeFileSystemAccess( "Scene" ) )
    , m_treePtr( m_tree )
    , m_stageTree()
    , m_groupName()
    , m_sceneName()
    , m_selectedPath( "/" )
    , m_updateTick( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneView::~CSceneView()
{GUCEF_TRACE;

    Unload();
    m_stage.DestroyObject( m_scene );
    m_scene = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIStageScene&
CSceneView::GetScene( void )
{GUCEF_TRACE;

    return *m_scene;
}

/*-------------------------------------------------------------------------*/

const CIStageScene&
CSceneView::GetScene( void ) const
{GUCEF_TRACE;

    return *m_scene;
}

/*-------------------------------------------------------------------------*/

CORE::TFileSystemAccessPtr
CSceneView::GetFileSystem( void ) const
{GUCEF_TRACE;

    return m_treePtr;
}

/*-------------------------------------------------------------------------*/

void
CSceneView::Unload( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scene )
        m_scene->Unload();
    m_stageTree.Clear();
    m_selectedPath = "/";
    m_tree->SetTree( CSceneTreeFileSystemAccess::TNodeVector() );
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene && m_scene->IsLoaded();
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::GetSingleSkinnedMesh( CORE::CString& meshName ) const
{GUCEF_TRACE;

    meshName.Clear();
    return GUCEF_NULL != m_scene && m_scene->GetSingleSkinnedMesh( meshName );
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneView::GetNodeCount( void ) const
{GUCEF_TRACE;

    // the node the scene hangs on is not counted
    const UInt32 nodes = m_stageTree.GetNodeCount();
    return nodes > 0 ? nodes - 1 : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneView::GetObjectCount( void ) const
{GUCEF_TRACE;

    return m_stageTree.GetObjectCount();
}

/*-------------------------------------------------------------------------*/

void
CSceneView::BuildTree( void )
{GUCEF_TRACE;

    CSceneTreeFileSystemAccess::TNodeVector nodes;
    GUCEF::vector< CORE::CString > paths;
    for ( UInt32 i=0; i<m_stageTree.GetNodeCount(); ++i )
    {
        const CStageSceneNodeInfo* info = m_stageTree.GetNodeByIndex( i );
        CSceneTreeFileSystemAccess::SNode entry;
        if ( CStageSceneNodeInfo::NoNodeId == info->GetParentId() )
            entry.path = "/";
        else
            entry.path = CSceneTreeFileSystemAccess::JoinPath( paths[ info->GetParentId() ], info->GetName() );
        paths.push_back( entry.path );
        const CStageSceneNodeInfo::TObjectVector& objects = info->GetObjects();
        for ( size_t o=0; o<objects.size(); ++o )
        {
            CSceneTreeFileSystemAccess::SObject item;
            item.name = objects[ o ].GetName();
            item.kind = GetKindName( objects[ o ].GetKind() );
            entry.objects.push_back( item );
        }
        nodes.push_back( entry );
    }
    m_tree->SetTree( nodes );
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::Load( const CORE::CString& groupName, const CORE::CString& sceneName )
{GUCEF_TRACE;

    Unload();
    CORE::CString problem;
    if ( GUCEF_NULL == m_scene || !m_scene->Load( groupName, sceneName, problem ) )
        return false;
    m_groupName = groupName;
    m_sceneName = sceneName;
    m_scene->GetTree( m_stageTree );
    BuildTree();
    m_selectedPath = "/";
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneView::GetTerrainCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene ? m_scene->GetTerrainCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::IsTerrainOnMeshPath( UInt32 index ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene && m_scene->IsTerrainOnMeshPath( index );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSceneView::GetTerrainProblems( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene ? m_scene->GetTerrainProblems() : NoProblems();
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneView::GetReferencedSceneCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene ? m_scene->GetReferencedSceneCount() : 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSceneView::GetReferenceProblems( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene ? m_scene->GetReferenceProblems() : NoProblems();
}

/*-------------------------------------------------------------------------*/

void
CSceneView::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scene )
        m_scene->Update( deltaSeconds );
}

/*-------------------------------------------------------------------------*/

void
CSceneView::Update( void )
{GUCEF_TRACE;

    const UInt64 now = MT::PrecisionTickCount();
    const UInt64 resolution = MT::PrecisionTimerResolution();
    const Float32 seconds = 0 != resolution && 0 != m_updateTick ? (Float32) ( (Float64) ( now - m_updateTick ) / (Float64) resolution ) : 0.0f;
    m_updateTick = now;
    Update( seconds < 0.25f ? seconds : 0.25f );
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::GetFramingBox( const GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >& boxes, const CORE::CString::StringVector& names, Float32 maxRatio, GEOMETRY::CTAxisAlignedBox3D< Float32 >& box, UInt32& left )
{GUCEF_TRACE;

    box = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    left = 0;
    if ( boxes.empty() )
        return false;
    GUCEF::vector< Float32 > sides;
    for ( size_t i=0; i<boxes.size(); ++i )
        sides.push_back( BiggestSide( boxes[ i ] ) );
    GUCEF::vector< Float32 > sorted = sides;
    std::sort( sorted.begin(), sorted.end() );
    const Float32 median = sorted[ sorted.size() / 2 ];
    const Float32 limit = median > 1e-6f ? median * maxRatio : 1e30f;

    bool any = false;
    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    for ( size_t i=0; i<boxes.size(); ++i )
    {
        const CORE::CString lower = i < names.size() ? names[ i ].Lowercase() : CORE::CString::Empty;
        const bool sky = lower.HasSubstr( "sky" ) >= 0 || lower.HasSubstr( "cloud" ) >= 0;
        if ( sky || sides[ i ] > limit )
        {
            ++left;
            continue;
        }
        if ( boxes[ i ].IsEmpty() )
            continue;
        const Float32 boxLow[ 3 ] = { boxes[ i ].min.x, boxes[ i ].min.y, boxes[ i ].min.z };
        const Float32 boxHigh[ 3 ] = { boxes[ i ].max.x, boxes[ i ].max.y, boxes[ i ].max.z };
        for ( UInt32 a=0; a<3; ++a )
        {
            low[ a ] = any ? std::min( low[ a ], boxLow[ a ] ) : boxLow[ a ];
            high[ a ] = any ? std::max( high[ a ], boxHigh[ a ] ) : boxHigh[ a ];
        }
        any = true;
    }
    if ( !any )
    {
        // everything is a sky or giant: the scene is that
        left = 0;
        for ( size_t i=0; i<boxes.size(); ++i )
        {
            if ( boxes[ i ].IsEmpty() )
                continue;
            const Float32 boxLow[ 3 ] = { boxes[ i ].min.x, boxes[ i ].min.y, boxes[ i ].min.z };
            const Float32 boxHigh[ 3 ] = { boxes[ i ].max.x, boxes[ i ].max.y, boxes[ i ].max.z };
            for ( UInt32 a=0; a<3; ++a )
            {
                low[ a ] = any ? std::min( low[ a ], boxLow[ a ] ) : boxLow[ a ];
                high[ a ] = any ? std::max( high[ a ], boxHigh[ a ] ) : boxHigh[ a ];
            }
            any = true;
        }
    }
    if ( !any )
        return false;
    box = GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( low[ 0 ], low[ 1 ], low[ 2 ] ), MATH::CTPoint3D< Float32 >( high[ 0 ], high[ 1 ], high[ 2 ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneView::GetReach( void ) const
{GUCEF_TRACE;

    if ( !IsLoaded() )
        return 0.0f;
    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    GetBoundingSphere( center, radius );
    GEOMETRY::CTAxisAlignedBox3D< Float32 > all;
    if ( !m_scene->GetNodeBounds( 0, all ) || all.IsEmpty() )
        return 0.0f;
    Float32 reach = 0.0f;
    for ( UInt32 c=0; c<8; ++c )
    {
        const Float32 x = 0 != ( c & 1 ) ? all.max.x : all.min.x;
        const Float32 y = 0 != ( c & 2 ) ? all.max.y : all.min.y;
        const Float32 z = 0 != ( c & 4 ) ? all.max.z : all.min.z;
        const Float32 dx = x - center.x, dy = y - center.y, dz = z - center.z;
        reach = std::max( reach, sqrtf( dx*dx + dy*dy + dz*dz ) );
    }
    return reach;
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::GetBoundingBox( COrbitController::SVector3& minimum, COrbitController::SVector3& maximum ) const
{GUCEF_TRACE;

    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    if ( GUCEF_NULL == m_scene || !m_scene->GetFramingBounds( box ) || box.IsEmpty() )
        return false;
    minimum = COrbitController::SVector3( box.min.x, box.min.y, box.min.z );
    maximum = COrbitController::SVector3( box.max.x, box.max.y, box.max.z );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneView::GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const
{GUCEF_TRACE;

    center = COrbitController::SVector3();
    radius = 1.0f;
    COrbitController::SVector3 low, high;
    if ( !GetBoundingBox( low, high ) )
        return;
    center = COrbitController::SVector3( 0.5f * ( low.x + high.x ), 0.5f * ( low.y + high.y ), 0.5f * ( low.z + high.z ) );
    const Float32 dx = high.x - low.x, dy = high.y - low.y, dz = high.z - low.z;
    radius = 0.5f * sqrtf( dx * dx + dy * dy + dz * dz );
    if ( radius < 1e-6f )
        radius = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::FindPath( const CORE::CString& path, UInt32& nodeId, Int32& objectIndex ) const
{GUCEF_TRACE;

    nodeId = CStageSceneNodeInfo::NoNodeId;
    objectIndex = -1;
    if ( 0 == m_stageTree.GetNodeCount() )
        return false;

    // a node: the names of the path, one level down each
    const CORE::CString::StringVector parts = path.ParseElements( '/', false );
    UInt32 node = 0;
    bool found = true;
    for ( size_t i=0; i<parts.size() && found; ++i )
    {
        CStageSceneTree::TIdVector children;
        m_stageTree.GetChildIds( node, children );
        found = false;
        for ( size_t c=0; c<children.size(); ++c )
            if ( m_stageTree.FindNode( children[ c ] )->GetName() == parts[ i ] )
            {
                node = children[ c ];
                found = true;
            }
    }
    if ( found || "/" == path )
    {
        nodeId = "/" == path ? 0 : node;
        return true;
    }

    // an object: the folder of the file names the node, the file name the object
    const CORE::CString nodePath = CSceneTreeFileSystemAccess::ParentOf( path );
    const CORE::CString::StringVector folders = nodePath.ParseElements( '/', false );
    node = 0;
    found = true;
    for ( size_t i=0; i<folders.size() && found; ++i )
    {
        CStageSceneTree::TIdVector children;
        m_stageTree.GetChildIds( node, children );
        found = false;
        for ( size_t c=0; c<children.size(); ++c )
            if ( m_stageTree.FindNode( children[ c ] )->GetName() == folders[ i ] )
            {
                node = children[ c ];
                found = true;
            }
    }
    if ( !found )
        return false;
    const CORE::CString fileName = path.SubstrFromRange( path.HasChar( '/', false ) + 1, path.Length() );
    const CStageSceneNodeInfo::TObjectVector& objects = m_stageTree.FindNode( node )->GetObjects();
    for ( size_t o=0; o<objects.size(); ++o )
    {
        if ( fileName == objects[ o ].GetName() + "." + GetKindName( objects[ o ].GetKind() ) )
        {
            nodeId = node;
            objectIndex = (Int32) o;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSceneView::Select( const CORE::CString& path )
{GUCEF_TRACE;

    if ( !IsLoaded() )
        return false;
    UInt32 nodeId = CStageSceneNodeInfo::NoNodeId;
    Int32 objectIndex = -1;
    if ( !FindPath( path, nodeId, objectIndex ) )
        return false;
    if ( objectIndex < 0 )
        m_scene->SetHighlightedNode( nodeId );
    else
    if ( !m_scene->SetHighlightedObject( nodeId, (UInt32) objectIndex ) )
        return false;
    m_selectedPath = path;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneView::GetSelectedPath( void ) const
{GUCEF_TRACE;

    return m_selectedPath;
}

/*-------------------------------------------------------------------------*/

void
CSceneView::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    root.SetName( "Scene" );
    root.SetAttribute( "Name", m_sceneName );
    CORE::CDataNode* scene = root.AddChild( "Scene" );
    scene->SetAttribute( "Nodes", CORE::UInt32ToString( GetNodeCount() ) );
    scene->SetAttribute( "Objects", CORE::UInt32ToString( GetObjectCount() ) );
    scene->SetAttribute( "Selected", m_selectedPath );
    if ( !IsLoaded() )
        return;

    UInt32 nodeId = CStageSceneNodeInfo::NoNodeId;
    Int32 objectIndex = -1;
    if ( FindPath( m_selectedPath, nodeId, objectIndex ) )
        m_scene->WriteInspectorData( nodeId, objectIndex, root );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
