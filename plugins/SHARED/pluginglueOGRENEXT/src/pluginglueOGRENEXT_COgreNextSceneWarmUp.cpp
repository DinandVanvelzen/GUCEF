/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreException.h"
#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreSceneManager.h"
#include "OgreMovableObject.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H
#include "pluginglueOGRENEXT_COgreNextSceneWarmUp.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
COgreNextSceneWarmUp::Show( Ogre::SceneManager& sceneManager, TShownObjectVector& objects )
{GUCEF_TRACE;

    for ( UInt32 t=0; t<Ogre::NUM_SCENE_MEMORY_MANAGER_TYPES; ++t )
    {
        Ogre::ObjectMemoryManager& memory = sceneManager._getEntityMemoryManager( static_cast< Ogre::SceneMemoryMgrTypes >( t ) );
        const size_t queueCount = memory.getNumRenderQueues();
        for ( size_t q=0; q<queueCount; ++q )
        {
            Ogre::ObjectData data;
            const size_t count = memory.getFirstObjectData( data, q );
            for ( size_t i=0; i<count; i+=ARRAY_PACKED_REALS )
            {
                for ( size_t p=0; p<ARRAY_PACKED_REALS; ++p )
                {
                    Ogre::MovableObject* object = data.mOwner[ p ];
                    // the free places have an object without a manager
                    if ( GUCEF_NULL == object || object->_getManager() != &sceneManager || !object->isAttached() )
                        continue;
                    CShownObject shown;
                    shown.object = object;
                    shown.box = object->getLocalAabb();
                    shown.isVisible = object->getVisible();
                    objects.push_back( shown );
                }
                data.advancePack();
            }
        }
    }
    for ( size_t o=0; o<objects.size(); ++o )
    {
        Ogre::MovableObject* object = objects[ o ].object;
        object->setLocalAabb( Ogre::Aabb::BOX_INFINITE );
        object->setVisible( true );
        if ( object->isStatic() )
            sceneManager.notifyStaticAabbDirty( object );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneWarmUp::Restore( Ogre::SceneManager& sceneManager, const TShownObjectVector& objects )
{GUCEF_TRACE;

    for ( size_t o=0; o<objects.size(); ++o )
    {
        Ogre::MovableObject* object = objects[ o ].object;
        // an object that set its box while it was drawn keeps that
        if ( object->getLocalAabb() == Ogre::Aabb::BOX_INFINITE )
            object->setLocalAabb( objects[ o ].box );
        object->setVisible( objects[ o ].isVisible );
        if ( object->isStatic() )
            sceneManager.notifyStaticAabbDirty( object );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneWarmUp::Draw( Ogre::SceneManager& sceneManager, Ogre::CompositorWorkspace& workspace, UInt32& objectCount, CORE::CString& problem )
{GUCEF_TRACE;

    TShownObjectVector objects;
    Show( sceneManager, objects );
    objectCount = (UInt32) objects.size();
    bool isDrawn = false;
    try
    {
        Ogre::Root& root = Ogre::Root::getSingleton();
        Ogre::RenderSystem* renderSystem = root.getRenderSystem();
        sceneManager.updateSceneGraph();
        workspace._validateFinalTarget();
        renderSystem->_beginFrameOnce();
        workspace._beginUpdate( true );
        workspace._update();
        workspace._endUpdate( true );
        renderSystem->endRenderPassDescriptor();
        renderSystem->_update();
        renderSystem->_endFrameOnce();
        isDrawn = true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    Restore( sceneManager, objects );
    sceneManager.clearFrameData();
    Ogre::Root::getSingleton()._renderingFrameEnded();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneWarmUp: " << objectCount << " objects of the scene " << sceneManager.getName() << " were drawn" );
    return isDrawn;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
