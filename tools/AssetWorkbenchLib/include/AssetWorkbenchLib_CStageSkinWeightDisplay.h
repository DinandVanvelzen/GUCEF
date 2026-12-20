/*
 *  AssetWorkbenchLib: the skin weights of a model shown on it, and changed while it is shown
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

#ifndef ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#define ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CIStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a skin weight display holds that does not depend on the engine: the bind positions and the strongest influences of its vertices, the
 *  bones that are shown, the highlights, the binding to the mesh of a scene, and the list of vertices that changed. The display of an
 *  engine line derives from it: it adds the vertices when it attaches, and its Flush() writes the ranges that changed.
 *
 *  The vertices are in ranges, one per vertex buffer of the engine. After the last AddVertexRange() only BindScene(), SetShownBones()
 *  and what the engine line does allocate.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageSkinWeightDisplay : public CIStageSkinWeightDisplay
{
    public:

    virtual ~CStageSkinWeightDisplay() GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVertexCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetInfluences( UInt32 vertex, const UInt16* bones, const Float32* weights ) GUCEF_VIRTUAL_OVERRIDE;

    /** NULL: there is no vertex */
    virtual const UInt16* GetBones( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    /** NULL: there is no vertex */
    virtual const Float32* GetWeights( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetShownWeight( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetHeat( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetHighlighted( UInt32 vertex, bool highlighted ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsHighlighted( UInt32 vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetSceneVertexHighlighted( UInt32 sceneVertex, bool highlighted ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ClearHighlights( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetHighlightedCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetHighlightsShown( bool shown ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AreHighlightsShown( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FindNearestVertex( Float32 x, Float32 y, Float32 z, UInt32& vertex ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetShownBones( const CORE::CString::StringVector& names ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString::StringVector& GetShownBones( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindScene( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, UInt32 skin, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBound( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetSceneVertex( UInt32 sceneVertex, const UInt16* joints, const Float32* weights ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 SyncFromScene( const ASSETCONVERTER::CAssetScene& scene ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** What GetDrawnInfluences() gives for a vertex without weights */
    enum { NoBone = 0xFFFF };

    CStageSkinWeightDisplay( void );

    /** Forgets the vertices, the bones, the highlights and the binding; the names of the shown bones stay */
    void ClearVertices( void );

    /** The bones of the skeleton, by bone handle. Before AddInfluence() */
    void SetBoneNames( const CORE::CString::StringVector& names );

    /** Adds the vertices of a buffer of the engine (x, y, z each) without influences; the number of the first one */
    UInt32 AddVertexRange( const Float32* positions, UInt32 count );

    /** Gives a vertex an influence, of which the strongest ones stay, the strongest first */
    void AddInfluence( UInt32 vertex, UInt16 bone, Float32 weight );

    /** The influences as they are drawn: a vertex without weights follows the first bone. The strongest bone, NoBone without weights */
    UInt32 GetDrawnInfluences( UInt32 vertex, UInt16* bones, Float32* weights ) const;

    /** The index of the range that the vertex is in */
    UInt32 GetSetOf( UInt32 vertex ) const;

    void MarkDirty( UInt32 vertex );

    void MarkAllDirty( void );

    /** Sets m_setDirty, m_setDirtyFirst and m_setDirtyLast from the vertices that changed; false when none did */
    bool FindDirtyRanges( void );

    /** Nothing is changed any more; the number of vertices that were */
    UInt32 ClearDirty( void );

    protected:

    GUCEF::vector< UInt32 > m_setFirst;             /**< per range of vertices: its first vertex among those of the display */
    GUCEF::vector< UInt32 > m_setCount;
    GUCEF::vector< UInt32 > m_setDirtyFirst;        /**< per range: the vertices that changed, local to the range */
    GUCEF::vector< UInt32 > m_setDirtyLast;
    GUCEF::vector< UInt8 > m_setDirty;
    GUCEF::vector< Float32 > m_positions;           /**< x, y, z per vertex */
    GUCEF::vector< UInt16 > m_bones;                /**< Influences per vertex: bone handles */
    GUCEF::vector< Float32 > m_weights;
    CORE::CString::StringVector m_boneNames;        /**< per bone handle */
    GUCEF::vector< UInt8 > m_shownBone;             /**< per bone handle */
    GUCEF::vector< UInt8 > m_highlighted;           /**< per vertex */
    bool m_highlightsShown;
    GUCEF::vector< UInt8 > m_dirtyVertex;

    private:

    CStageSkinWeightDisplay( const CStageSkinWeightDisplay& src );              /**< not implemented */
    CStageSkinWeightDisplay& operator=( const CStageSkinWeightDisplay& src );   /**< not implemented */

    static void KeepStrongest( Float32 weight, UInt16 bone, UInt16* bones, Float32* weights );

    static void ReadSceneVertex( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt16* bones, Float32* weights );

    private:

    GUCEF::vector< UInt32 > m_dirtyList;
    UInt32 m_dirtyCount;
    CORE::CString::StringVector m_shownNames;
    UInt32 m_highlightedCount;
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

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H ? */
