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

#ifndef ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CIStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H ? */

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
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreSkinWeightDisplay : public ASSETWORKBENCH::CIStageSkinWeightDisplay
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

    virtual UInt32 GetVertexCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The influences of a vertex: Influences bone handles and weights */
    virtual void SetInfluences( UInt32 vertex, const UInt16* bones, const Float32* weights ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const UInt16* GetBones( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Float32* GetWeights( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The weight of the shown bones at a vertex (their sum): what the heat map shows */
    virtual Float32 GetShownWeight( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    /** What the heat coordinate of a vertex holds: its highlight (1 or 0) while highlights are shown, else GetShownWeight() */
    virtual Float32 GetHeat( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Marks a vertex, for the heat coordinate while highlights are shown */
    virtual void SetHighlighted( UInt32 vertex, bool highlighted ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsHighlighted( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Marks the vertices of the display that stand for a vertex of the bound scene mesh */
    virtual void SetSceneVertexHighlighted( UInt32 sceneVertex, bool highlighted ) GUCEF_VIRTUAL_OVERRIDE;

    /** Unmarks every vertex */
    virtual void ClearHighlights( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The number of vertices of the display that are marked */
    virtual UInt32 GetHighlightedCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the heat coordinate shows the highlights instead of the weight of the shown bones */
    virtual void SetHighlightsShown( bool shown ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool AreHighlightsShown( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The vertex nearest to a point in the space of the mesh (every vertex is looked at); false while nothing is shown */
    virtual bool FindNearestVertex( Float32 x, Float32 y, Float32 z, UInt32& vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The bones whose weight the heat map shows */
    virtual void SetShownBones( const CORE::CString::StringVector& names ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString::StringVector& GetShownBones( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Ties the display to a mesh of a scene and the joints of a skin of it: the display is of a mesh the cooker built from it.
     *  False with the reason when the vertices do not match
     */
    virtual bool BindScene( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, UInt32 skin, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsBound( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The influences of a vertex of the bound scene mesh: Influences joints of the skin and weights */
    virtual void SetSceneVertex( UInt32 sceneVertex, const UInt16* joints, const Float32* weights ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the weights of the bound mesh of the scene; the number of vertices of the display that changed */
    virtual UInt32 SyncFromScene( const ASSETCONVERTER::CAssetScene& scene ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes what changed into the buffers; the number of vertices written */
    virtual UInt32 Flush( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The vertex data of the display that stands for vertex data of the mesh: of a submesh or the shared one */
    struct SVertexSet
    {
        UInt32 first;                                   /**< its first vertex among those of the display */
        UInt32 count;
        UInt32 start;                                   /**< vertexStart of the data */
        Int32 subMesh;                                  /**< -1: the shared data */
        Ogre::HardwareVertexBufferSharedPtr blend;
        Ogre::HardwareVertexBufferSharedPtr colour;
        GUCEF::vector< UInt16 > boneToBlend;            /**< per bone handle: its blend index plus one, 0 for none */
        UInt32 dirtyFirst;
        UInt32 dirtyLast;
        bool dirty;
    };
    typedef GUCEF::vector< SVertexSet > TVertexSetVector;

    bool AddVertexSet( const Ogre::VertexData& source, const Ogre::Mesh::VertexBoneAssignmentList& assignments, Int32 subMesh, Ogre::VertexData*& target, CORE::CString& problem );
    SVertexSet& GetSetOf( UInt32 vertex );
    Ogre::Mesh::IndexMap& GetIndexMap( const SVertexSet& set );
    UInt8 GetBlendIndex( SVertexSet& set, UInt16 bone );
    void MarkDirty( UInt32 vertex );
    void MarkAllDirty( void );
    void ReadSceneVertex( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt16* bones, Float32* weights ) const;

    COgreSkinWeightDisplay( const COgreSkinWeightDisplay& src );
    COgreSkinWeightDisplay& operator=( const COgreSkinWeightDisplay& src );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::Entity* m_source;
    Ogre::Entity* m_entity;
    Ogre::MeshPtr m_mesh;
    TVertexSetVector m_sets;
    GUCEF::vector< Float32 > m_positions;           /**< x, y, z per vertex */
    GUCEF::vector< UInt16 > m_bones;                /**< Influences per vertex: bone handles */
    GUCEF::vector< Float32 > m_weights;
    GUCEF::vector< UInt8 > m_dirtyVertex;
    GUCEF::vector< UInt32 > m_dirtyList;
    UInt32 m_dirtyCount;
    CORE::CString::StringVector m_shownNames;
    GUCEF::vector< UInt8 > m_shownBone;             /**< per bone handle */
    GUCEF::vector< UInt8 > m_highlighted;           /**< per vertex */
    UInt32 m_highlightedCount;
    bool m_highlightsShown;
    UInt32 m_boneCount;
    // the binding to a scene
    bool m_bound;
    UInt32 m_boundMesh;
    GUCEF::vector< UInt16 > m_jointBones;           /**< per joint of the skin: the bone handle */
    GUCEF::vector< UInt32 > m_sceneStart;           /**< per scene vertex: where its display vertices start in m_sceneVertices (count + 1) */
    GUCEF::vector< UInt32 > m_sceneVertices;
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
