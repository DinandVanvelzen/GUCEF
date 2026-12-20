/*
 *  pluginglueOGRE: applies the LOD hysteresis of meshes to the mesh LOD changes of Ogre entities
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

#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreException.h"
#include "OgreFrustum.h"
#include "OgreLodListener.h"
#include "OgreMesh.h"
#include "OgreRenderTarget.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H
#include "pluginglueOGRE_COgreShaderGeneratorSceneTracker.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H
#include "pluginglueOGRE_CSceneWarmUp.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The frustum of a camera that everything is inside of */
class COpenFrustum : public Ogre::Frustum
{
    public:

    COpenFrustum( const Ogre::Camera& camera )
        : Ogre::Frustum()
        , m_camera( camera )
    {GUCEF_TRACE;

    }

    virtual ~COpenFrustum() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    using Ogre::Frustum::isVisible;

    virtual bool isVisible( const Ogre::AxisAlignedBox& bound, Ogre::FrustumPlane* ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return !bound.isNull();}
    virtual bool isVisible( const Ogre::Sphere&, Ogre::FrustumPlane* ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return true;}
    virtual bool isVisible( const Ogre::Vector3&, Ogre::FrustumPlane* ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return true;}

    // the camera asks its culling frustum for these
    virtual const Corners& getWorldSpaceCorners( void ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_camera.Ogre::Frustum::getWorldSpaceCorners();}
    virtual const Ogre::Plane& getFrustumPlane( unsigned short plane ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_camera.Ogre::Frustum::getFrustumPlane( plane );}
    virtual bool projectSphere( const Ogre::Sphere& sphere, Ogre::Real* left, Ogre::Real* top, Ogre::Real* right, Ogre::Real* bottom ) const GUCEF_VIRTUAL_OVERRIDE
        {GUCEF_TRACE; return m_camera.Ogre::Frustum::projectSphere( sphere, left, top, right, bottom );}
    virtual float getNearClipDistance( void ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_camera.Ogre::Frustum::getNearClipDistance();}
    virtual float getFarClipDistance( void ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_camera.Ogre::Frustum::getFarClipDistance();}
    virtual const Ogre::Affine3& getViewMatrix( void ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_camera.Ogre::Frustum::getViewMatrix();}

    private:

    COpenFrustum( const COpenFrustum& src );                /**< not implemented */
    COpenFrustum& operator=( const COpenFrustum& src );     /**< not implemented */

    const Ogre::Camera& m_camera;
};

/*-------------------------------------------------------------------------*/

/** A camera whose frustum is open while the object is there */
class COpenCamera
{
    public:

    explicit COpenCamera( Ogre::Camera& camera )
        : m_camera( camera )
        , m_previous( camera.getCullingFrustum() )
        , m_frustum( camera )
    {GUCEF_TRACE;

        m_camera.setCullingFrustum( &m_frustum );
    }

    ~COpenCamera()
    {GUCEF_TRACE;

        m_camera.setCullingFrustum( m_previous );
    }

    const Ogre::Camera* GetCamera( void ) const {GUCEF_TRACE; return &m_camera;}

    private:

    COpenCamera( const COpenCamera& src );                  /**< not implemented */
    COpenCamera& operator=( const COpenCamera& src );       /**< not implemented */

    Ogre::Camera& m_camera;
    Ogre::Frustum* m_previous;
    COpenFrustum m_frustum;
};

/*-------------------------------------------------------------------------*/

/** Opens the cameras of the shadow textures and gives every mesh the level of detail that is drawn */
class CWarmUpListener : public Ogre::ShadowTextureListener ,
                        public Ogre::LodListener
{
    public:

    explicit CWarmUpListener( Ogre::SceneManager& sceneManager )
        : Ogre::ShadowTextureListener()
        , Ogre::LodListener()
        , m_sceneManager( sceneManager )
        , m_level( 0 )
        , m_cameras()
    {GUCEF_TRACE;

        m_sceneManager.addShadowTextureListener( this );
        m_sceneManager.addLodListener( this );
    }

    virtual ~CWarmUpListener() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_sceneManager.removeLodListener( this );
        m_sceneManager.removeShadowTextureListener( this );
        for ( size_t c=0; c<m_cameras.size(); ++c )
            GUCEF_DELETE m_cameras[ c ];
    }

    void SetLevel( UInt32 level ) {GUCEF_TRACE; m_level = level;}

    virtual void shadowTextureCasterPreViewProj( Ogre::Light*, Ogre::Camera* camera, size_t ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        for ( size_t c=0; c<m_cameras.size(); ++c )
            if ( m_cameras[ c ]->GetCamera() == camera )
                return;
        m_cameras.push_back( GUCEF_NEW COpenCamera( *camera ) );
    }

    virtual bool prequeueEntityMeshLodChanged( Ogre::EntityMeshLodChangedEvent& change ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt32 levels = change.entity->getMesh()->getNumLodLevels();
        change.newLodIndex = (Ogre::ushort) std::min( m_level, levels > 0 ? levels - 1 : 0 );
        return false;
    }

    private:

    CWarmUpListener( const CWarmUpListener& src );                  /**< not implemented */
    CWarmUpListener& operator=( const CWarmUpListener& src );       /**< not implemented */

    Ogre::SceneManager& m_sceneManager;
    UInt32 m_level;
    GUCEF::vector< COpenCamera* > m_cameras;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CSceneWarmUp::Show( const Ogre::SceneNode& node, TShownObjectVector& objects, UInt32& levelCount )
{GUCEF_TRACE;

    const Ogre::SceneNode::ObjectMap& attached = node.getAttachedObjects();
    for ( size_t o=0; o<attached.size(); ++o )
    {
        Ogre::MovableObject* object = attached[ o ];
        // a light that shines or not is of the scene
        if ( Ogre::MOT_LIGHT == object->getMovableType() || Ogre::MOT_CAMERA == object->getMovableType() )
            continue;
        CShownObject shown;
        shown.object = object;
        shown.distance = object->getRenderingDistance();
        shown.isVisible = object->getVisible();
        objects.push_back( shown );
        object->setRenderingDistance( 0.0f );
        object->setVisible( true );
        if ( Ogre::MOT_ENTITY == object->getMovableType() )
            levelCount = std::max( levelCount, (UInt32) static_cast< Ogre::Entity* >( object )->getMesh()->getNumLodLevels() );
    }
    const Ogre::Node::ChildNodeMap& children = node.getChildren();
    for ( size_t c=0; c<children.size(); ++c )
        Show( *static_cast< const Ogre::SceneNode* >( children[ c ] ), objects, levelCount );
}

/*-------------------------------------------------------------------------*/

bool
CSceneWarmUp::Draw( Ogre::Viewport& viewport, UInt32& objectCount, CORE::CString& problem )
{GUCEF_TRACE;

    objectCount = 0;
    Ogre::Camera* camera = viewport.getCamera();
    if ( GUCEF_NULL == camera || GUCEF_NULL == camera->getSceneManager() )
    {
        problem = "the viewport has no camera of a scene";
        return false;
    }
    Ogre::SceneManager& sceneManager = *camera->getSceneManager();
    // the shader generator hears of a scene at the start of a frame, which this is not
    COgreShaderGeneratorSceneTracker* tracker = COgreGlobal::Instance()->GetRootSetup().GetShaderGeneratorSceneTracker();
    if ( GUCEF_NULL != tracker )
        tracker->AddNewSceneManagers();

    TShownObjectVector objects;
    UInt32 levelCount = 1;
    Show( *sceneManager.getRootSceneNode(), objects, levelCount );
    objectCount = (UInt32) objects.size();
    levelCount = std::min( levelCount, (UInt32) MaxLevels );
    bool isDrawn = false;
    {
        COpenCamera openCamera( *camera );
        CWarmUpListener listener( sceneManager );
        try
        {
            for ( UInt32 level=0; level<levelCount; ++level )
            {
                listener.SetLevel( level );
                viewport.getTarget()->update( false );
            }
            isDrawn = true;
        }
        catch ( const Ogre::Exception& e )
        {
            problem = e.getFullDescription();
        }
    }
    for ( size_t o=0; o<objects.size(); ++o )
    {
        objects[ o ].object->setRenderingDistance( objects[ o ].distance );
        objects[ o ].object->setVisible( objects[ o ].isVisible );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CSceneWarmUp: " << objectCount << " objects of the scene " << sceneManager.getName() << " were drawn, " << levelCount << " time(s)" );
    return isDrawn;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
