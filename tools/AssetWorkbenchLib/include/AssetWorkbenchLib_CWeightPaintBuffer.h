/*
 *  AssetWorkbenchLib: the skin weights the weight paint brush changes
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

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTBUFFER_H
#define ASSETWORKBENCHLIB_CWEIGHTPAINTBUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#include "AssetConverterLib_CRigEditWeightSet.h"
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#include "AssetWorkbenchLib_CWeightPaintSurface.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H ? */

#ifndef ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#include "AssetWorkbenchLib_SWeightBrushSettings.h"
#define ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  The skin weights of the mesh of a CWeightPaintSurface while they are painted: Influences strongest joints and weights per
 *  global vertex, as the scene has them (Load()). A stroke is BeginStroke(), any number of Dab() over the area of the last
 *  CWeightPaintSurface::Query(), and EndStroke() or CancelStroke(); MakeWeightSets() then gives the absolute weights of the
 *  vertices the stroke changed, one weight set per submesh, for the paintWeights operations of the rig edit document.
 *
 *  - Add, subtract and set work on what the vertex had at the start of the stroke: the strongest dab of the stroke on a vertex
 *    counts, so that the strength is what one stroke does, however slowly the pointer moves. Smooth works dab after dab.
 *  - The other bones of the vertex are renormalised in proportion; a vertex that only has the painted bone gives what it loses to
 *    the fallback joint (the parent of the bone). At most Influences joints are kept (the painted one stays), weights below
 *    MinWeight are dropped, and the weights of a vertex always sum to 1.
 *  - All arrays have the size of the mesh and are made by Load(): a dab allocates nothing.
 *
 *  GetChanged() lists the vertices the last Dab(), CancelStroke() or Reload() changed, for the display.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWeightPaintBuffer
{
    public:

    enum { Influences = 4 };

    /** Smaller weights are dropped */
    static const Float32 MinWeight;

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< ASSETCONVERTER::CRigEditWeightSet > TWeightSetVector;

    CWeightPaintBuffer( void );

    /**
     *  Reads the weights of the mesh of the surface from the scene; 'skin' is the skin that skins it. False with the reason for
     *  a scene that does not have the mesh of the surface or has no skinned submesh in it
     */
    bool Load( const ASSETCONVERTER::CAssetScene& scene, UInt32 skin, const CWeightPaintSurface& surface, CORE::CString& problem );

    /** Reads the weights again (after an undo, a redo or another operation); GetChanged() names the vertices that differ */
    bool Reload( const ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, CORE::CString& problem );

    void Clear( void );

    bool IsLoaded( void ) const;

    UInt32 GetVertexCount( void ) const;
    UInt32 GetSkin( void ) const;
    UInt32 GetJointCount( void ) const;

    /** The joints and weights of a vertex: Influences of each, the unused ones with weight 0 */
    const UInt16* GetJoints( UInt32 vertex ) const;
    const Float32* GetWeights( UInt32 vertex ) const;
    Float32 GetWeight( UInt32 vertex, UInt32 joint ) const;

    /** Starts a stroke of the brush on a joint; 'fallbackJoint' (-1: none) takes what a vertex of only that joint loses */
    void BeginStroke( const SWeightBrushSettings& settings, UInt32 joint, Int32 fallbackJoint );

    /** One dab over the area of the last query of the surface; the number of vertices it changed */
    UInt32 Dab( CWeightPaintSurface& surface, Float32 radius );

    bool IsStroking( void ) const;
    UInt32 GetStrokeJoint( void ) const;
    const SWeightBrushSettings& GetStrokeSettings( void ) const;

    /** Ends the stroke; true when it changed weights: MakeWeightSets() has them */
    bool EndStroke( void );

    /** Ends the stroke and puts back what the vertices had */
    void CancelStroke( void );

    /** The vertices the stroke that ended changed, one weight set per submesh with their positions; false when there are none */
    bool MakeWeightSets( const ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, TWeightSetVector& sets, CORE::CString& problem ) const;

    UInt32 GetChangedCount( void ) const;
    UInt32 GetChanged( UInt32 index ) const;

    /** The number of vertices of the stroke that runs or ran last whose weights differ from those at its start */
    UInt32 GetStrokeChangedCount( void ) const;

    private:

    bool Read( const ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, bool compare, CORE::CString& problem );
    void Touch( UInt32 vertex );
    void MarkChanged( UInt32 vertex );
    void BeginChanges( void );

    /** The mean of the weights of the neighbours of a welded vertex, into m_smoothJoints and m_smoothWeights of it */
    void ComputeNeighbourMean( const CWeightPaintSurface& surface, UInt32 weld, UInt32 slot );

    /** Writes the strongest influences of a list of candidates into a vertex, normalised; 'keep' (-1: none) is not pushed out */
    void Store( UInt32 vertex, UInt16* joints, Float32* weights, UInt32 count, Int32 keep );

    bool IsDifferentFromStart( UInt32 vertex ) const;

    CWeightPaintBuffer( const CWeightPaintBuffer& src );
    CWeightPaintBuffer& operator=( const CWeightPaintBuffer& src );

    private:

    GUCEF::vector< UInt16 > m_joints;           /**< Influences per vertex */
    GUCEF::vector< Float32 > m_weights;
    GUCEF::vector< UInt16 > m_startJoints;      /**< of the vertices the stroke touched */
    GUCEF::vector< Float32 > m_startWeights;
    GUCEF::vector< Float32 > m_alpha;           /**< the strongest dab of the stroke on a vertex */
    GUCEF::vector< UInt32 > m_strokeStamps;
    GUCEF::vector< UInt32 > m_changedStamps;
    TUInt32Vector m_strokeVertices;
    TUInt32Vector m_changed;
    GUCEF::vector< UInt16 > m_smoothJoints;     /**< per welded vertex of a dab */
    GUCEF::vector< Float32 > m_smoothWeights;
    GUCEF::vector< Float32 > m_accumulator;     /**< per joint */
    TUInt32Vector m_accumulated;                /**< the joints with a value in the accumulator */
    SWeightBrushSettings m_settings;
    UInt32 m_strokeCount;
    UInt32 m_changedCount;
    UInt32 m_strokeStamp;
    UInt32 m_changedStamp;
    UInt32 m_strokeJoint;
    Int32 m_fallbackJoint;
    UInt32 m_skin;
    UInt32 m_jointCount;
    bool m_loaded;
    bool m_stroking;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTBUFFER_H ? */
