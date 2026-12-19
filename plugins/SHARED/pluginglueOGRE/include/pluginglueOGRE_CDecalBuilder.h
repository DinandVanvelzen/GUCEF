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
class TerrainGroup;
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
 *  Makes the decals of a scene: for every node below a root with the user data "decalMaterial" (the decal nodes of the
 *  cooked scene) it finds the receivers whose world bounds meet the oriented box of the decal (entities through a scene
 *  query, the instances of the instance batches of an instance builder by their transforms, the tiles of the terrain
 *  groups of AddTerrainGroup() by their height grid with the triangles Ogre draws), clips their triangles to the box with
 *  CDecalClipper and attaches one CDecalObject per decal to the decal node, in RENDER_QUEUE_MAIN + 1 with the rank of
 *  its sort order among the decals as the render queue priority. Receivers that are left out: entities whose node has
 *  the user data "receivesDecals" false or "skyMesh" true, submeshes with a transparent material unless the decal has
 *  "decalAffectsTransparency", and decals. Entities and instances give the triangles of their mesh as loaded by
 *  CMeshTriangleCache: skeletal receivers give their bind pose.
 *
 *  The user data of a decal node (4.7 of the WS21 brief): "decalMaterial" the material name; "decalSize" "x y z" the
 *  full size along the right (+X of the node, texture u), up (+Y, texture v) and projection (-Z) axes, times the scale
 *  of the node (1 1 1 when absent); "decalOffset" "x y z" the centre of the box along those axes; "decalUv" "su sv ou ov";
 *  "decalSortOrder"; "decalOpacity"; "decalFade" "screenSize startDelay duration drawDistance fadeScale" (CDecalObject::
 *  SetFadeParameters); "decalAngleFade" "start end" degrees; "decalAffects" (bits: 1 base colour, 2 normal, 4 roughness,
 *  8 metallic, 16 occlusion, 32 emissive); "decalAffectsTransparency". Decals that only change the normal or the
 *  roughness need a clone of the receiver material and are not made; they are logged.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CDecalBuilder
{
    public:

    CDecalBuilder( void );

    ~CDecalBuilder();

    /** A terrain group whose terrains receive decals in the next BuildFromSceneNodes(); NULL is ignored */
    void AddTerrainGroup( Ogre::TerrainGroup* terrainGroup );

    /**
     *  Builds the decals below 'root'; 'instanceBuilder' may be NULL when the scene has no instance batches. False with
     *  the first failure in 'problem' when a decal could not be made; the others are made.
     */
    bool BuildFromSceneNodes( Ogre::SceneManager* sceneManager, Ogre::SceneNode* root, const CORE::CString& resourceGroup,
                              CInstanceBatchBuilder* instanceBuilder, CORE::CString& problem );

    /** Destroys the decal objects that were built and forgets the terrain groups */
    void Clear( void );

    UInt32 GetDecalObjectCount( void ) const;

    CDecalObject* GetDecalObject( UInt32 index ) const;

    private:

    CDecalBuilder( const CDecalBuilder& src );                  /**< not implemented */
    CDecalBuilder& operator=( const CDecalBuilder& src );       /**< not implemented */

    typedef GUCEF::vector< CDecalObject* > TDecalObjectVector;
    typedef GUCEF::vector< Ogre::TerrainGroup* > TTerrainGroupVector;

    /** Clips the receivers of the scene to 'box' (world space) into 'vertices' and 'indices' (world space) */
    bool CollectTriangles( const CDecalClipper::SDecalBox& box, const Ogre::AxisAlignedBox& bounds, bool affectsTransparency,
                           CInstanceBatchBuilder* instanceBuilder, CDecalClipper::TVertexVector& vertices,
                           CDecalClipper::TIndexVector& indices, CORE::CString& problem );

    Ogre::SceneManager* m_sceneManager;
    CMeshTriangleCache m_meshCache;
    TDecalObjectVector m_decalObjects;
    TTerrainGroupVector m_terrainGroups;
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
