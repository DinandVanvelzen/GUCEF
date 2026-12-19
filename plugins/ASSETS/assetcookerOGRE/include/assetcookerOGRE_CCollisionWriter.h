/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CCOLLISIONWRITER_H
#define GUCEF_ASSETCOOKER_OGRE_CCOLLISIONWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The colliders of an asset as <asset>.collision.json, for a later physics plugin, written with the deterministic
 *  JSON of the converter:
 *
 *      { "asset": "<asset path>", "scene": "<the DotScene of the asset>",
 *        "meshFile": "<the mesh file of the colliders>",
 *        "meshes": [ { "name": "<mesh name>", "offset": <byte offset of the mesh record>, "vertexCount", "indexCount" }, ... ],
 *        "colliders": [ { "node": "<node name in that scene>", "nodePath": "<names of the nodes from the root, '/'>",
 *                         "name", "shape": "box|sphere|capsule|cylinder|convex|trimesh", "trigger",
 *                         "translation": [x, y, z], "rotation": [x, y, z, w], "scale": [x, y, z],
 *                         "halfExtents": [x, y, z] | "radius" | "radius" and "height",
 *                         "mesh": <index in "meshes">, "physicalMaterial": <index in "physicalMaterials"> }, ... ],
 *        "physicalMaterials": [ { "format": "gupphysmat", "version": 1, "name", "source", "staticFriction", "dynamicFriction",
 *                                 "restitution", "density" (kg/m3), "frictionCombine", "restitutionCombine", "surfaceType" }, ... ] }
 *
 *  "physicalMaterials" is present when the scene has physical materials, "physicalMaterial" of a collider when it names one.
 *
 *  Shapes are in the space of their node, placed by their own transform; the mesh of a convex or trimesh shape is in the
 *  space of the shape, its submeshes joined and repeated positions welded to one vertex. "meshFile" and "meshes" are present when a collider has a mesh; a collider
 *  whose source mesh is missing has mesh -1.
 *
 *  Every mesh that colliders use is written once, in the mesh file <asset>.collision.bin, however many colliders share
 *  it. All values are little endian:
 *
 *      header:      char[4] "GCOL", UInt32 version (1), UInt32 mesh count
 *      per mesh:    UInt32 vertex count, UInt32 index count, Float32 x, y, z per vertex, UInt32 per index
 *
 *  Three indices make a triangle; the meshes follow each other in the order of "meshes".
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CCollisionWriter
{
    public:

    typedef GUCEF::map< UInt32, CORE::CString > TNameMap;

    /**
     *  The JSON tree of the colliders of the scene and the bytes of its mesh file; false when it has none.
     *  meshData stays empty when no collider has a mesh; the document then names no mesh file.
     */
    static bool Build( const ASSETCONVERTER::CAssetScene& scene      ,
                       const CORE::CString& assetPath                ,
                       const CORE::CString& sceneName                ,
                       const CORE::CString& meshFileName             ,
                       const TNameMap& nodeNames                     ,
                       CORE::CDataNode& document                     ,
                       CORE::CDynamicBuffer& meshData                );

    /** The number of colliders of the scene */
    static UInt32 CountColliders( const ASSETCONVERTER::CAssetScene& scene );

    private:

    CCollisionWriter( void );
    ~CCollisionWriter();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CCOLLISIONWRITER_H ? */
