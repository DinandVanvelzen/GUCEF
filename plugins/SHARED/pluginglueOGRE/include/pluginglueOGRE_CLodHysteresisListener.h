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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  mesh LOD change (prequeueEntityMeshLodChanged): the switch to a simpler level is held back until the LOD value has
 *  passed the start of the level by the hysteresis of that level. The switch to a more detailed level is made as Ogre
 *  decides. The hysteresis is a fraction of the LOD value: a value of 0.2 holds a switch to a level that starts at the
 *  LOD value V back until the value is V / 1.2 (for strategies where a smaller value is a simpler level, as the pixel
 *  count strategies) or V * 1.2 (for strategies where a larger value is a simpler level, as distance). A mesh without
 *  a hysteresis changes level at the start of the level, as Ogre does.
 *
 *  The data per mesh (by the name of the mesh) comes from SetMeshHysteresis() (one value for every level),
 *  SetMeshLevelHysteresis() or the cooked side document "<mesh>.meshlod.json" through SetMeshLodDocument(), which
 *  also holds the MinLod: the first LOD of the source asset that level 0 of the cooked mesh shows.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLodHysteresisListener : public Ogre::LodListener
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    /** The most levels of a mesh that the listener looks at; a mesh with more levels is left to Ogre */
    static const UInt32 MaxLevels = 32;

    CLodHysteresisListener( void );

    virtual ~CLodHysteresisListener();

    /** Sets the hysteresis (a fraction of the LOD value, 0 for none) of every level of the mesh 'meshName' */
    void SetMeshHysteresis( const CORE::CString& meshName, Float32 hysteresis );

    /** Sets the hysteresis per level of the mesh: entry i holds the hysteresis of the switch to level i (entry 0 is not used). Levels beyond the vector use the value of SetMeshHysteresis() */
    void SetMeshLevelHysteresis( const CORE::CString& meshName, const TFloat32Vector& levelHysteresis );

    /**
     *  Takes the data of the document of a cooked mesh: {"format":"meshlod","version":1,"minLod":N,"levels":[{"lod":L,"hysteresis":H},..]}.
     *  False, with nothing changed, when the document has another format or version.
     */
    bool SetMeshLodDocument( const CORE::CString& meshName, const CORE::CDataNode& document );

    /** Removes the hysteresis and the MinLod of a mesh; false when it had none */
    bool RemoveMeshHysteresis( const CORE::CString& meshName );

    /** The hysteresis of every level of a mesh that has no value of its own, 0 when it has none */
    Float32 GetMeshHysteresis( const CORE::CString& meshName ) const;

    /** The hysteresis of the switch to a level of a mesh; 0 when it has none */
    Float32 GetLevelHysteresis( const CORE::CString& meshName, UInt32 level ) const;

    /** The first LOD of the source asset that level 0 of the mesh shows; 0 when the mesh has no document */
    UInt32 GetMeshMinLod( const CORE::CString& meshName ) const;

    /**
     *  The level of detail after the hysteresis.
     *  @param levelValues the LOD value at which each level starts (Ogre::MeshLodUsage::value); a first value that is smaller than the second one is a strategy where larger values are simpler
     *  @param previousLevel the level the entity shows
     *  @param proposedLevel the level that Ogre selects for the LOD value
     *  @param lodValue the biased LOD value of the entity
     */
    Ogre::ushort ResolveLevel( const CORE::CString& meshName, const Ogre::Real* levelValues, Ogre::ushort levelCount, Ogre::ushort previousLevel, Ogre::ushort proposedLevel, Ogre::Real lodValue ) const;

    virtual bool prequeueEntityMeshLodChanged( Ogre::EntityMeshLodChangedEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CLodHysteresisListener( const CLodHysteresisListener& src );                /**< not implemented */
    CLodHysteresisListener& operator=( const CLodHysteresisListener& src );     /**< not implemented */

    typedef GUCEF::map< CORE::CString, Float32 > TMeshHysteresisMap;
    typedef GUCEF::map< CORE::CString, TFloat32Vector > TMeshLevelHysteresisMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TMeshMinLodMap;

    TMeshHysteresisMap m_meshHysteresis;
    TMeshLevelHysteresisMap m_levelHysteresis;
    TMeshMinLodMap m_minLod;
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
