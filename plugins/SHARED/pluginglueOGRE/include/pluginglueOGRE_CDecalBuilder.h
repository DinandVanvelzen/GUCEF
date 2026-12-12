/*
 *  pluginglueOGRE: builds the decal geometry of a loaded scene from its decal nodes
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#define GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#include "pluginglueOGRE_CDecalObject.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#include "pluginglueOGRE_CMeshTriangleCache.h"
#define GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
class SceneNode;
}

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CInstanceBatchBuilder;

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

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
 *  Makes the decals of a scene: for every node below a root whose user data says it is a decal (the user data of the
 *  decal nodes of the cooked scene: the decal material, the size, the sort order, the fade and the angle fade), it finds
 *  the receivers whose world bounds meet the oriented box of the decal (entities through a scene query, the instances of the
 *  instance batches of 'instanceBuilder' by their transforms, terrain tiles by their height grid), clips their triangles to
 *  the box with CDecalClipper and attaches one CDecalObject per decal and material to the decal node. Receivers that are
 *  left out: nodes with the user data 'receivesDecals' set to false, transparent materials unless the decal affects
 *  transparency, sky meshes and other decals. Call it after the scene, the instance batches and the terrains exist.
 *
 *  STUB: filled in by the sub work package WS21f. Until then BuildFromSceneNodes() fails with a problem text.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CDecalBuilder
{
    public:

    CDecalBuilder( void );

    ~CDecalBuilder();

    /** Builds the decals below 'root'; 'instanceBuilder' may be NULL when the scene has no instance batches */
    bool BuildFromSceneNodes( Ogre::SceneManager* sceneManager, Ogre::SceneNode* root, const CORE::CString& resourceGroup,
                              CInstanceBatchBuilder* instanceBuilder, CORE::CString& problem );

    /** Destroys the decal objects that were built */
    void Clear( void );

    UInt32 GetDecalObjectCount( void ) const;

    CDecalObject* GetDecalObject( UInt32 index ) const;

    private:

    CDecalBuilder( const CDecalBuilder& src );                  /**< not implemented */
    CDecalBuilder& operator=( const CDecalBuilder& src );       /**< not implemented */

    typedef GUCEF::vector< CDecalObject* > TDecalObjectVector;

    Ogre::SceneManager* m_sceneManager;
    CMeshTriangleCache m_meshCache;
    TDecalObjectVector m_decalObjects;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H ? */
