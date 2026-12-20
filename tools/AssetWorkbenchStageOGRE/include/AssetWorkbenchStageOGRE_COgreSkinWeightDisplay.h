/*
 *  AssetWorkbenchStageOGRE: the skin weights of a model shown on it, and changed while it is shown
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESKINWEIGHTDISPLAY_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESKINWEIGHTDISPLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreHardwareVertexBuffer.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A stand in for a skinned entity of Ogre whose skin weights can be seen and changed: an entity of its own that shares the
 *  skeleton instance of the one it stands for (which is hidden while it is there), on a copy of the mesh with
 *    - four influences per vertex in a blend stream of its own, which SetInfluences() writes into,
 *    - a texture coordinate (set HeatTextureSet) with the weight of the shown bones, for the heat ramp with its contour lines,
 *      or, while highlights are shown, 1 for a highlighted vertex and 0 for the others,
 *    - a colour stream with the colour of the strongest bone of the vertex.
 *  The other streams, the index buffers and the materials are those of the mesh it copies, so it looks like it with its own
 *  materials too. Animations and posed bones drive both. The mesh that is shown is not changed.
 *
 *  Vertices are numbered through the vertex data of the display; bones are the bone handles of the skeleton. BindScene() ties the
 *  vertices to those of a mesh of an asset scene (numbered through its submeshes, as CWeightPaintSurface numbers them) and the
 *  joints of its skin to the bones by name; SetSceneVertex() and SyncFromScene() then work with the scene.
 *
 *  Changes are written to the buffers by Flush(). After Attach() nothing of SetInfluences(), SetSceneVertex(), the highlight
 *  functions and Flush() allocates.
 *  Use it on the thread of the renderer.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreSkinWeightDisplay : public ASSETWORKBENCH::CStageSkinWeightDisplay
{
    public:

    COgreSkinWeightDisplay( void );
    virtual ~COgreSkinWeightDisplay() GUCEF_VIRTUAL_OVERRIDE;

    /** Stands in for 'source', in the node it is in; false with the reason for an entity without skin weights */
    bool Attach( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node, Ogre::Entity& source, CORE::CString& problem );

    Ogre::Entity* GetEntity( void ) const;

    /** Takes the stand in away and shows the source again */
    virtual void Detach( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsAttached( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Writes what changed into the buffers; the number of vertices written */
    virtual UInt32 Flush( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The vertex data of the display that stands for vertex data of the mesh, of a submesh or the shared one: the buffers of a range of vertices */
    struct SVertexSet
    {
        UInt32 start;                                   /**< vertexStart of the data */
        Int32 subMesh;                                  /**< -1: the shared data */
        Ogre::HardwareVertexBufferSharedPtr blend;
        Ogre::HardwareVertexBufferSharedPtr colour;
        GUCEF::vector< UInt16 > boneToBlend;            /**< per bone handle: its blend index plus one, 0 for none */
    };
    typedef GUCEF::vector< SVertexSet > TVertexSetVector;

    bool AddVertexSet( const Ogre::VertexData& source, const Ogre::Mesh::VertexBoneAssignmentList& assignments, Int32 subMesh, Ogre::VertexData*& target, CORE::CString& problem );
    Ogre::Mesh::IndexMap& GetIndexMap( const SVertexSet& set );
    UInt8 GetBlendIndex( SVertexSet& set, UInt16 bone );

    COgreSkinWeightDisplay( const COgreSkinWeightDisplay& src );
    COgreSkinWeightDisplay& operator=( const COgreSkinWeightDisplay& src );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::Entity* m_source;
    Ogre::Entity* m_entity;
    Ogre::MeshPtr m_mesh;
    TVertexSetVector m_sets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESKINWEIGHTDISPLAY_H ? */
