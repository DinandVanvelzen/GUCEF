/*
 *  AssetWorkbenchStageOGRENEXT: the skin weight display of the cook target "ogrenext"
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
#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSKINWEIGHTDISPLAY_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSKINWEIGHTDISPLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H ? */

#ifndef GUCEF_MATH_CTMATRIX4D_H
#include "gucefMATH_CTMatrix4D.h"
#define GUCEF_MATH_CTMATRIX4D_H
#endif /* GUCEF_MATH_CTMATRIX4D_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class Item;
    class SceneNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A stand in for a skinned item of OgreNext whose skin weights can be seen and changed: an item of its own, in the node of the one it
 *  stands for, on a mesh of its own that is made from the geometry and the skin weights of the mesh of that item. Its vertex buffer holds,
 *  per vertex, the position, a colour, four blend indices and four blend weights: the colour is the heat ramp of the weight of the shown
 *  bones (or, while highlights are shown, 1 for a highlighted vertex and 0 for the others), or the colour of the strongest bone. The blend
 *  index of a vertex is the index of its bone in the skeleton definition: the index map of its sub meshes is the identity. The item
 *  draws with the unlit datablock of the vertex colours, which does not skin: the item has no skeleton, and the positions in its vertex
 *  buffer are the bind positions moved by the matrices that the caller gives with SetBoneMatrices() (the weighted sum of the matrix of
 *  every bone that influences the vertex). The mesh that is shown is not changed.
 *
 *  Vertices are numbered through the sub meshes of the mesh, one after another; bones are the bone indices of the skeleton definition.
 *  BindScene() ties the vertices to those of a mesh of an asset scene (numbered through its submeshes, as CWeightPaintSurface numbers
 *  them) and the joints of its skin to the bones by name; SetSceneVertex() and SyncFromScene() then work with the scene.
 *
 *  Changes are written to the buffers by Flush(). After Attach() nothing of SetInfluences(), SetSceneVertex(), the highlight functions
 *  and Flush() allocates. Use it on the thread of the renderer.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextSkinWeightDisplay : public ASSETWORKBENCH::CStageSkinWeightDisplay
{
    public:

    /** The most bones a skeleton can have to be shown: the blend index of a vertex is one byte */
    enum { MaxBones = 256 };

    COgreNextSkinWeightDisplay( void );

    virtual ~COgreNextSkinWeightDisplay() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Stands in for 'source', in 'node'. False with the reason for an item without skin weights, a skeleton of more than MaxBones
     *  bones or a mesh whose geometry cannot be read
     */
    bool Attach( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node, Ogre::Item& source, CORE::CString& problem );

    /** The item of the stand in, NULL while it is not attached */
    Ogre::Item* GetItem( void ) const;

    /**
     *  The matrices that move a vertex from the bind pose to the pose, per bone of the skeleton definition (the bone index of a vertex).
     *  The positions are written to the buffers by the next Flush(). False while not attached. Allocates nothing once the count is known
     */
    bool SetBoneMatrices( const GUCEF::vector< MATH::CTMatrix4D< Float32 > >& matrices );

    /** The number of bones of the skeleton definition of the mesh of the stand in; 0 while not attached */
    UInt32 GetBoneCount( void ) const;

    /** The colours show the colour of the strongest bone of a vertex instead of the heat ramp */
    void SetDominantBoneColours( bool dominant );

    bool AreDominantBoneColoursShown( void ) const;

    /** The colour (red, green, blue, alpha) the vertex buffer holds for a vertex; false for a vertex that does not exist or while not attached */
    bool ReadVertexColour( UInt32 vertex, UInt8* rgba ) const;

    /** The blend indices and weights the vertex buffer holds for a vertex; false for a vertex that does not exist or while not attached */
    bool ReadVertexBlend( UInt32 vertex, UInt8* indices, Float32* weights ) const;

    /** Takes the stand in away; the item it stood for is shown by its owner again */
    virtual void Detach( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsAttached( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 Flush( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextSkinWeightDisplay( const COgreNextSkinWeightDisplay& src );
    COgreNextSkinWeightDisplay& operator=( const COgreNextSkinWeightDisplay& src );

    /** Makes the mesh of the stand in and its item from the data read from the source mesh */
    bool MakeStandIn( Ogre::Item& source, CORE::CString& problem );

    /** Writes the vertex record of a vertex into 'record' (the stride of the vertex buffer) */
    void WriteVertex( UInt32 vertex, UInt8* record ) const;

    void DestroyStandIn( void );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    Ogre::Item* m_item;
    GUCEF::vector< MATH::CTMatrix4D< Float32 > > m_boneMatrices;   /**< per bone: bind pose to pose; empty while the bind pose is shown */
    Ogre::MeshPtr m_mesh;
    GUCEF::vector< Ogre::VertexBufferPacked* > m_setBuffer;        /**< per range of vertices (one per sub mesh) */
    GUCEF::vector< UInt8 > m_upload;                /**< the records of the range that Flush() writes */
    bool m_dominantColours;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSKINWEIGHTDISPLAY_H ? */
