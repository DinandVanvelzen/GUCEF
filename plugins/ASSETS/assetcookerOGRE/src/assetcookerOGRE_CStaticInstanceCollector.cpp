/*
 *  assetcookerOGRE: the repeated objects of a scene that stand still, as instance batches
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

#include "assetcookerOGRE_CStaticInstanceCollector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

const char* const CStaticInstanceCollector::MinimumCountSetting = "staticInstanceMinimum";
const UInt32 CStaticInstanceCollector::DefaultMinimumCount;
const UInt32 CStaticInstanceCollector::MaxLocalLights;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStaticInstanceCollector::CGroup::CGroup( void )
    : root( 0 )
    , isTree( false )
    , batch()
    , nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStaticInstanceCollector::CStaticInstanceCollector( const ASSETCONVERTER::CAssetScene& scene     ,
                                                    OGRECOMMON::COutputNames& names              ,
                                                    ASSETCONVERTER::CConversionReport& report    )
    : m_scene( scene )
    , m_names( names )
    , m_report( report )
    , m_minimumCount( DefaultMinimumCount )
    , m_trees()
    , m_moved()
    , m_file()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStaticInstanceCollector::SetMinimumCount( UInt32 count )
{GUCEF_TRACE;

    m_minimumCount = count;
}

/*-------------------------------------------------------------------------*/

void
CStaticInstanceCollector::AddTree( UInt32 mesh )
{GUCEF_TRACE;

    m_trees.insert( mesh );
}

/*-------------------------------------------------------------------------*/

UInt32
CStaticInstanceCollector::GetMinimumCount( void ) const
{GUCEF_TRACE;

    return m_minimumCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStaticInstanceCollector::GetFile( void ) const
{GUCEF_TRACE;

    return m_file;
}

/*-------------------------------------------------------------------------*/

void
CStaticInstanceCollector::FindMovedNodes( void )
{GUCEF_TRACE;

    m_moved.clear();
    for ( size_t c=0; c<m_scene.m_animations.size(); ++c )
        for ( size_t h=0; h<m_scene.m_animations[ c ].channels.size(); ++h )
            m_moved.insert( m_scene.m_animations[ c ].channels[ h ].targetNode );
    for ( size_t n=0; n<m_scene.m_nodes.size(); ++n )
    {
        const CORE::CDataNode& extras = m_scene.m_nodes[ n ].extras;
        if ( GUCEF_NULL != extras.FindChild( "rigidbody" ) || extras.GetAttributeValue( "mobility" ).AsString().HasSubstr( "Movable" ) >= 0 )
            m_moved.insert( (UInt32) n );
    }
}

/*-------------------------------------------------------------------------*/

bool
CStaticInstanceCollector::CanShareMesh( UInt32 node ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];
    if ( source.skin >= 0 )
        return false;
    // the mesh of another asset is not known here: what draws the batch looks at it
    if ( source.mesh < 0 || (size_t) source.mesh >= m_scene.m_meshes.size() )
        return true;
    const ASSETCONVERTER::CAssetMesh& mesh = m_scene.m_meshes[ (size_t) source.mesh ];
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        if ( !subMesh.m_morphTargets.empty() || subMesh.GetUvSetCount() > PLUGINGLUE::OGRE::CInstancedCellRenderable::MaxMeshTexCoordSets )
            return false;
        if ( subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < m_scene.m_materials.size() &&
             ASSETCONVERTER::ALPHAMODE_BLEND == m_scene.m_materials[ (size_t) subMesh.m_materialIndex ].m_alphaMode )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStaticInstanceCollector::CollectBelow( UInt32 root, UInt32 node, const MATH::TFloat32Matrix4D& toRoot, const ASSETCONVERTER::CAssetPrefab* prefab, const CDotSceneWriter& dotScene, TGroupMap& groups ) const
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CSceneMath TMath;

    if ( node >= m_scene.m_nodes.size() || dotScene.IsLeftOutOfScene( node ) )
        return;
    // the root can move: its batches are below it
    if ( node != root && m_moved.find( node ) != m_moved.end() )
        return;
    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];

    CORE::CString mesh;
    bool isShared = dotScene.GetPlainEntity( node, mesh ) && CanShareMesh( node ) && source.extras.GetAttributeValue( "visible" ).AsBool( true );
    if ( isShared && GUCEF_NULL != prefab )
        for ( size_t i=0; i<prefab->instances.size() && isShared; ++i )
            isShared = prefab->instances[ i ].node != node || GUCEF_NULL == prefab->instances[ i ].overrides.FindChild( "materials" );
    if ( isShared )
    {
        const MATH::TFloat32Transform3D place = TMath::Decompose( toRoot );
        const MATH::TFloat32Matrix4D again = TMath::ToMatrix( place );
        const Float32 largest = std::max( (Float32) fabs( place.scale.x ), std::max( (Float32) fabs( place.scale.y ), (Float32) fabs( place.scale.z ) ) );
        isShared = place.scale.x > 0.0f && place.scale.y > 0.0f && place.scale.z > 0.0f;
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 c=0; c<3; ++c )
                isShared = isShared && fabs( again( r, c ) - toRoot( r, c ) ) <= 1.0e-4 * largest;
        if ( isShared )
        {
            const bool castShadows = source.extras.GetAttributeValue( "castShadows" ).AsBool( true );
            CGroup& group = groups[ CORE::UInt32ToString( root ) + ( castShadows ? "|1|" : "|0|" ) + mesh ];
            const Float32 position[ 3 ] = { place.position.x, place.position.y, place.position.z };
            const Float32 rotation[ 4 ] = { place.rotation.x, place.rotation.y, place.rotation.z, place.rotation.w };
            const Float32 scale[ 3 ] = { place.scale.x, place.scale.y, place.scale.z };
            group.root = root;
            group.isTree = source.mesh >= 0 && m_trees.find( (UInt32) source.mesh ) != m_trees.end();
            group.batch.mesh = mesh;
            group.batch.castShadows = castShadows;
            group.batch.AddInstance( position, rotation, scale );
            group.nodes.push_back( node );
        }
    }
    for ( size_t c=0; c<source.children.size(); ++c )
        if ( source.children[ c ] < m_scene.m_nodes.size() )
            CollectBelow( root, source.children[ c ], TMath::Multiply( toRoot, TMath::ToMatrix( m_scene.m_nodes[ source.children[ c ] ].transform ) ), prefab, dotScene, groups );
}

/*-------------------------------------------------------------------------*/

bool
CStaticInstanceCollector::Collect( const ASSETCONVERTER::CAssetPrefab* prefab, CDotSceneWriter& dotScene, OGRECOMMON::CFoliageCook::TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_file.Clear();
    if ( 0 == m_minimumCount )
        return true;
    FindMovedNodes();
    TGroupMap groups;
    for ( size_t r=0; r<m_scene.m_rootNodes.size(); ++r )
        CollectBelow( m_scene.m_rootNodes[ r ], m_scene.m_rootNodes[ r ], MATH::TFloat32Matrix4D(), prefab, dotScene, groups );
    UInt32 objects = 0;
    TGroupMap::iterator g = groups.begin();
    while ( g != groups.end() )
    {
        if ( (*g).second.nodes.size() < m_minimumCount && !(*g).second.isTree )
        {
            groups.erase( g++ );
            continue;
        }
        objects += (UInt32) (*g).second.nodes.size();
        ++g;
    }
    if ( groups.empty() )
        return true;

    const CORE::CString stem = m_names.GetAssetStem();
    UInt32 localLights = 0;
    for ( size_t n=0; n<m_scene.m_nodes.size(); ++n )
        if ( m_scene.m_nodes[ n ].light >= 0 && (size_t) m_scene.m_nodes[ n ].light < m_scene.m_lights.size() && ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL != m_scene.m_lights[ (size_t) m_scene.m_nodes[ n ].light ].type )
            ++localLights;
    if ( localLights > MaxLocalLights )
    {
        m_report.AddInfo( SourceName, stem, CORE::UInt32ToString( objects ) + " object(s) that repeat a mesh stay entities: the scene has " + CORE::UInt32ToString( localLights ) + " point and spot lights, which are chosen per drawn object" );
        return true;
    }

    SFX::CInstanceBatchFile file;
    CORE::CString::StringVector references;
    const CORE::CString fileName = m_names.MakeFileName( stem + ".static", SFX::CInstanceBatchFile::FileExtension, "asset.static" );
    for ( g = groups.begin(); g != groups.end(); ++g )
    {
        CGroup& group = (*g).second;
        const CORE::CString index = CORE::UInt32ToString( (UInt32) file.batches.size() );
        group.batch.name = stem + "/static" + index;
        SFX::CInstanceBatchFile::ComputeOriginAndBounds( group.batch );
        file.batches.push_back( group.batch );
        references.push_back( group.batch.mesh );
        for ( size_t n=0; n<group.nodes.size(); ++n )
            dotScene.SetDrawnInBatch( group.nodes[ n ] );
        dotScene.AddBatchNode( group.root, group.batch.name, fileName, (UInt32) file.batches.size() - 1 );
    }
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( bytes );
    if ( !file.Save( access ) || !addFile( context, fileName, bytes, references ) )
    {
        m_report.AddError( SourceName, fileName, "the instance batches of the objects that stand still cannot be written" );
        return false;
    }
    m_file = fileName;
    m_report.AddInfo( SourceName, stem, CORE::UInt32ToString( objects ) + " object(s) that stand still and repeat a mesh are drawn as " + CORE::UInt32ToString( (UInt32) file.batches.size() ) + " instance batch(es)" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
