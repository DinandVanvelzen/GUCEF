/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#include <limits>

#include "Animation/OgreBone.h"
#include "Animation/OgreSkeletonInstance.h"
#include "OgreCamera.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreVertexArrayObject.h"

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#include "gucefANIMATION_CAnimationResourceLoader.h"
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETER_H
#include "gucefANIMATION_CRetargeter.h"
#define GUCEF_ANIMATION_CRETARGETER_H
#endif /* GUCEF_ANIMATION_CRETARGETER_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include "TestPackEngine.h"
#include "TestPackObject.h"
#include "TestPackStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reaches the pointer to the level values of an item: OgreNext takes them from the mesh and has no function to give an item values of its own */
class CItemLevelValues : public Ogre::MovableObject
{
    public:

    static void Set( Ogre::MovableObject& object, const Ogre::FastArray< Ogre::Real >& values )
    {GUCEF_TRACE;

        object.*( &CItemLevelValues::mLodMesh ) = &values;
    }

    private:

    CItemLevelValues( void );               /**< not implemented: only the access to the member is used */
};

/*-------------------------------------------------------------------------*/

static Float32
ReadNumber( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CString text = CPackProject::ReadText( node, name );
    return text.IsNULLOrEmpty() ? defaultValue : CORE::StringToFloat( text, defaultValue );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackObject::CPackObject( void )
    : m_importer()
    , m_binder()
    , m_player()
    , m_animated()
    , m_node( GUCEF_NULL )
    , m_staticNode( GUCEF_NULL )
    , m_items()
    , m_levelValues()
    , m_level( 0 )
    , m_clipDuration( 0.0f )
    , m_boundTracks( 0 )
    , m_clipTracks( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackObject::~CPackObject()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CPackObject::Clear( void )
{GUCEF_TRACE;

    m_animated.SetPlayer( GUCEF_NULL );
    m_animated.Unbind();
    m_player.Unbind();
    m_binder.Clear();
    m_items.clear();
}

/*-------------------------------------------------------------------------*/

void
CPackObject::FindItems( Ogre::SceneNode& node )
{GUCEF_TRACE;

    for ( size_t o=0; o<node.numAttachedObjects(); ++o )
    {
        Ogre::Item* item = dynamic_cast< Ogre::Item* >( node.getAttachedObject( o ) );
        if ( GUCEF_NULL != item )
            m_items.push_back( item );
    }
    for ( size_t c=0; c<node.numChildren(); ++c )
        FindItems( *static_cast< Ogre::SceneNode* >( node.getChild( c ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackObject::Create( CPackStage& stage, const CORE::CDataNode& description, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    const CORE::CString scene = CPackProject::ReadText( description, "scene" );
    Ogre::SceneManager& sceneManager = stage.GetSceneManager();
    const Ogre::Vector3 position( ReadNumber( description, "x", 0.0f ), ReadNumber( description, "y", 0.0f ), ReadNumber( description, "z", 0.0f ) );
    const Ogre::Quaternion turn( Ogre::Degree( ReadNumber( description, "yaw", 0.0f ) ), Ogre::Vector3::UNIT_Y );
    const Float32 scale = ReadNumber( description, "scale", 1.0f );
    m_node = sceneManager.getRootSceneNode()->createChildSceneNode();
    m_staticNode = sceneManager.getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
    Ogre::SceneNode* const nodes[] = { m_node, m_staticNode };
    for ( UInt32 n=0; n<2; ++n )
    {
        nodes[ n ]->setPosition( position );
        nodes[ n ]->setOrientation( turn );
        nodes[ n ]->setScale( scale, scale, scale );
    }
    CORE::CString problem;
    const bool imported = CPackEngine::LoadMaterials( scene ) && m_binder.Load( scene, CPackEngine::GroupName, CPackEngine::GroupName ) && m_binder.GetExtras().ImportMeshes() &&
                          m_importer.ImportScene( scene, CPackEngine::GroupName, sceneManager, *m_node, *m_staticNode, problem );
    if ( imported )
        m_binder.Apply( sceneManager, *m_node, m_staticNode, &m_importer );
    const CORE::CString::StringVector& found = m_binder.GetProblems();
    problems.insert( problems.end(), found.begin(), found.end() );
    if ( !imported )
    {
        problems.push_back( scene + " cannot be loaded " + problem );
        return false;
    }
    FindItems( *m_node );
    FindItems( *m_staticNode );
    if ( m_items.empty() )
    {
        problems.push_back( scene + " has no items" );
        return false;
    }
    const Int32 level = (Int32) ReadNumber( description, "level", -1.0f );
    if ( level >= 0 )
        ForceLevel( (UInt32) level );
    return CPackProject::ReadText( description, "clip" ).IsNULLOrEmpty() || Pose( description, problems );
}

/*-------------------------------------------------------------------------*/

void
CPackObject::ForceLevel( UInt32 level )
{GUCEF_TRACE;

    // OgreNext draws the last level whose value is below that of the view: every view is past the forced level and none reaches the next one
    m_level = level;
    const size_t count = CountLevels();
    for ( size_t l=0; l<count; ++l )
        m_levelValues.push_back( l <= level ? -std::numeric_limits< Ogre::Real >::max() : std::numeric_limits< Ogre::Real >::max() );
    for ( size_t i=0; i<m_items.size(); ++i )
        CItemLevelValues::Set( *m_items[ i ], m_levelValues );
}

/*-------------------------------------------------------------------------*/

bool
CPackObject::Pose( const CORE::CDataNode& description, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    ANIMATION::CAnimationResourceLoader loader;
    ANIMATION::TSkeletonDefinitionPtr skeleton;
    ANIMATION::TAnimationClipPtr clip;
    CORE::CString reason;
    if ( !loader.LoadSkeleton( CPackProject::ReadText( description, "skeleton" ), skeleton, &reason ) || !loader.LoadClip( CPackProject::ReadText( description, "clip" ), clip, &reason ) )
    {
        problems.push_back( reason );
        return false;
    }
    // a clip of a rig with a profile holds roles: the mapping of the rig, also in the pack, says which bones they are
    ANIMATION::TRetargetBindingPtr retarget;
    const CORE::CString mappingPath = CPackProject::ReadText( description, "mapping" );
    if ( !mappingPath.IsNULLOrEmpty() )
    {
        ANIMATION::CRigProfileRegistry profiles( false );
        ANIMATION::CRigMapping mapping;
        VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( mappingPath, "rb", false );
        CORE::IOAccessPtr access = resource.IsNULL() ? CORE::IOAccessPtr() : resource->GetAccess();
        if ( profiles.LoadFromVfsPath( "gucefANIMATION/rigprofiles", &problems ) && !access.IsNULL() && ANIMATION::CAnimationJsonCodec().ReadRigMapping( *access.GetPointerAlways(), mapping ) )
            retarget = ANIMATION::CRetargeter( profiles ).Bind( clip->GetInfo().profileId, *skeleton, mapping );
        if ( retarget.IsNULL() )
        {
            problems.push_back( mappingPath + " does not map the skeleton" );
            return false;
        }
    }
    ANIMATION::CClipBinding* binding = GUCEF_NEW ANIMATION::CClipBinding();
    const CORE::CTSharedPtr< ANIMATION::CClipBinding, MT::CMutex > owner( binding );
    const ANIMATION::TClipBindingPtr shared( owner );
    if ( !binding->Bind( clip, skeleton, retarget ) || !m_player.Bind( shared ) )
    {
        problems.push_back( "The clip does not fit the skeleton" );
        return false;
    }
    m_boundTracks = binding->GetBoundTrackCount();
    m_clipTracks = (UInt32) binding->GetTrackTargets().size();
    m_clipDuration = clip->GetInfo().duration;
    m_player.SetLoopMode( ANIMATION::ANIMATIONLOOPMODE_LOOP );
    m_player.SetTime( ReadNumber( description, "time", 0.0f ) );
    for ( size_t i=0; i<m_items.size(); ++i )
    {
        if ( GUCEF_NULL == m_items[ i ]->getSkeletonInstance() || !m_animated.Bind( m_items[ i ], skeleton ) )
            continue;
        m_animated.SetPlayer( &m_player );
        if ( m_animated.Update( 0.0f ) )
            return true;
    }
    problems.push_back( "No item takes the pose of the clip" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackObject::Update( CPackStage& stage )
{GUCEF_TRACE;

    m_binder.Update( m_levelValues.empty() ? &stage.GetCamera() : GUCEF_NULL, 0.0f );
}

/*-------------------------------------------------------------------------*/

Ogre::AxisAlignedBox
CPackObject::GetBounds( void ) const
{GUCEF_TRACE;

    Ogre::AxisAlignedBox box;
    for ( size_t i=0; i<m_items.size(); ++i )
    {
        const Ogre::Aabb world = m_items[ i ]->getWorldAabbUpdated();
        box.merge( Ogre::AxisAlignedBox( world.getMinimum(), world.getMaximum() ) );
    }
    return box;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackObject::CountLevels( void ) const
{GUCEF_TRACE;

    size_t count = 0;
    for ( size_t i=0; i<m_items.size(); ++i )
        for ( unsigned s=0; s<m_items[ i ]->getMesh()->getNumSubMeshes(); ++s )
        {
            const size_t levels = m_items[ i ]->getMesh()->getSubMesh( s )->mVao[ Ogre::VpNormal ].size();
            count = levels > count ? levels : count;
        }
    return (UInt32) count;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackObject::CountTriangles( UInt32 level ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_items.size(); ++i )
        for ( unsigned s=0; s<m_items[ i ]->getMesh()->getNumSubMeshes(); ++s )
        {
            const Ogre::VertexArrayObjectArray& vaos = m_items[ i ]->getMesh()->getSubMesh( s )->mVao[ Ogre::VpNormal ];
            if ( !vaos.empty() )
                count += (UInt32) vaos[ level < vaos.size() ? level : vaos.size() - 1 ]->getPrimitiveCount() / 3;
        }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackObject::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return CountTriangles( m_level );
}

/*-------------------------------------------------------------------------*/

void
CPackObject::Describe( CORE::CDataNode& result ) const
{GUCEF_TRACE;

    CORE::CString levels;
    for ( UInt32 l=0; l<CountLevels(); ++l )
        levels += ( 0 == l ? "" : " " ) + CORE::ToString( CountTriangles( l ) );
    UInt32 subMeshes = 0, vertices = 0, bones = 0;
    for ( size_t i=0; i<m_items.size(); ++i )
    {
        subMeshes += (UInt32) m_items[ i ]->getNumSubItems();
        if ( GUCEF_NULL != m_items[ i ]->getSkeletonInstance() )
            bones += (UInt32) m_items[ i ]->getSkeletonInstance()->getNumBones();
        for ( unsigned s=0; s<m_items[ i ]->getMesh()->getNumSubMeshes(); ++s )
            vertices += (UInt32) m_items[ i ]->getMesh()->getSubMesh( s )->mVao[ Ogre::VpNormal ][ 0 ]->getBaseVertexBuffer()->getNumElements();
    }
    result.SetAttribute( "trianglesPerLevel", levels );
    result.SetAttribute( "level", m_level );
    result.SetAttribute( "items", (UInt32) m_items.size() );
    result.SetAttribute( "subMeshes", subMeshes );
    result.SetAttribute( "vertices", vertices );
    result.SetAttribute( "bones", bones );
    if ( m_player.IsBound() )
    {
        result.SetAttribute( "clipSeconds", m_clipDuration );
        result.SetAttribute( "clipTracks", m_clipTracks );
        result.SetAttribute( "boundTracks", m_boundTracks );
    }
}

/*-------------------------------------------------------------------------*/
