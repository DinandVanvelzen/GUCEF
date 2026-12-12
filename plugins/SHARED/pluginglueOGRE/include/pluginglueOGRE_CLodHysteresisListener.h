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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#define GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgreLodListener.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An Ogre::LodListener, registered with Ogre::SceneManager::addLodListener, that rewrites 'newLodIndex' of an entity
 *  mesh LOD change (prequeueEntityMeshLodChanged) so that a change of LOD level only happens when the LOD value passed the
 *  boundary of the level by the hysteresis of the mesh: the fraction of the screen size that the LOD value has to exceed
 *  the boundary by before the level changes. The hysteresis per mesh comes from the LOD data of the mesh (user value or a
 *  cooked side file). A mesh without a value changes level at the boundary, as Ogre does.
 *
 *  STUB: filled in by the sub work package WS17m. Until then the listener changes no event.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLodHysteresisListener : public Ogre::LodListener
{
    public:

    CLodHysteresisListener( void );

    virtual ~CLodHysteresisListener();

    /** Sets the hysteresis (a fraction of the LOD value, 0 for none) of the entities of the mesh 'meshName' */
    void SetMeshHysteresis( const CORE::CString& meshName, Float32 hysteresis );

    /** Removes the hysteresis of a mesh; false when it had none */
    bool RemoveMeshHysteresis( const CORE::CString& meshName );

    /** The hysteresis of a mesh, 0 when it has none */
    Float32 GetMeshHysteresis( const CORE::CString& meshName ) const;

    virtual bool prequeueEntityMeshLodChanged( Ogre::EntityMeshLodChangedEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CLodHysteresisListener( const CLodHysteresisListener& src );                /**< not implemented */
    CLodHysteresisListener& operator=( const CLodHysteresisListener& src );     /**< not implemented */

    typedef GUCEF::map< CORE::CString, Float32 > TMeshHysteresisMap;

    TMeshHysteresisMap m_meshHysteresis;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H ? */
