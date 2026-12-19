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

#ifndef ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#define ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The skin weights of a model shown on it and changed while it is shown (the engine half of weight painting): a stand in for the
 *  skinned model that has four influences per vertex, a heat coordinate with the weight of the shown bones, and a colour of the
 *  strongest bone per vertex. Vertices are numbered through the display; bones are the bone handles of the skeleton of the model.
 *  BindScene() ties the vertices to those of a mesh of an asset scene (numbered through its submeshes, as CWeightPaintSurface
 *  numbers them) and the joints of its skin to the bones by name; SetSceneVertex() and SyncFromScene() then work with the scene.
 *
 *  Changes are written to the engine by Flush(). Once attached, SetInfluences(), SetSceneVertex(), the highlight functions and
 *  Flush() allocate nothing. Made by CIStageModel::GetWeightDisplay(), used on the render thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageSkinWeightDisplay
{
    public:

    virtual ~CIStageSkinWeightDisplay();

    enum { Influences = 4 };
    /**
     *  The texture coordinate set of the heat coordinate: above those the converter writes (four), and below 6, whose
     *  vertex attribute the render systems share with the tangents
     */
    enum { HeatTextureSet = 5 };

    /** Takes the stand in away and shows the model again */
    virtual void Detach( void ) = 0;

    virtual bool IsAttached( void ) const = 0;

    virtual UInt32 GetVertexCount( void ) const = 0;

    /** The influences of a vertex: Influences bone handles and weights */
    virtual void SetInfluences( UInt32 vertex, const UInt16* bones, const Float32* weights ) = 0;
    virtual const UInt16* GetBones( UInt32 vertex ) const = 0;
    virtual const Float32* GetWeights( UInt32 vertex ) const = 0;

    /** The weight of the shown bones at a vertex (their sum): what the heat map shows */
    virtual Float32 GetShownWeight( UInt32 vertex ) const = 0;

    /** What the heat coordinate of a vertex holds: its highlight (1 or 0) while highlights are shown, else GetShownWeight() */
    virtual Float32 GetHeat( UInt32 vertex ) const = 0;

    /** Marks a vertex, for the heat coordinate while highlights are shown */
    virtual void SetHighlighted( UInt32 vertex, bool highlighted ) = 0;
    virtual bool IsHighlighted( UInt32 vertex ) const = 0;

    /** Marks the vertices of the display that stand for a vertex of the bound scene mesh */
    virtual void SetSceneVertexHighlighted( UInt32 sceneVertex, bool highlighted ) = 0;

    /** Unmarks every vertex */
    virtual void ClearHighlights( void ) = 0;

    /** The number of vertices of the display that are marked */
    virtual UInt32 GetHighlightedCount( void ) const = 0;

    /** Whether the heat coordinate shows the highlights instead of the weight of the shown bones */
    virtual void SetHighlightsShown( bool shown ) = 0;
    virtual bool AreHighlightsShown( void ) const = 0;

    /** The vertex nearest to a point in the space of the mesh (every vertex is looked at); false while nothing is shown */
    virtual bool FindNearestVertex( Float32 x, Float32 y, Float32 z, UInt32& vertex ) const = 0;

    /** The bones whose weight the heat map shows */
    virtual void SetShownBones( const CORE::CString::StringVector& names ) = 0;
    virtual const CORE::CString::StringVector& GetShownBones( void ) const = 0;

    /**
     *  Ties the display to a mesh of a scene and the joints of a skin of it: the display is of a mesh the cooker built from it.
     *  False with the reason when the vertices do not match
     */
    virtual bool BindScene( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, UInt32 skin, CORE::CString& problem ) = 0;
    virtual bool IsBound( void ) const = 0;

    /** The influences of a vertex of the bound scene mesh: Influences joints of the skin and weights */
    virtual void SetSceneVertex( UInt32 sceneVertex, const UInt16* joints, const Float32* weights ) = 0;

    /** Takes the weights of the bound mesh of the scene; the number of vertices of the display that changed */
    virtual UInt32 SyncFromScene( const ASSETCONVERTER::CAssetScene& scene ) = 0;

    /** Writes what changed into the buffers; the number of vertices written */
    virtual UInt32 Flush( void ) = 0;

    /** The colour of the heat ramp at a weight (without the contour lines): blue, green, yellow, red */
    static void GetHeatColour( Float32 weight, Float32& r, Float32& g, Float32& b );

    /** The colour of the mode "dominant bone": stable per bone handle */
    static void GetBoneColour( UInt32 bone, Float32& r, Float32& g, Float32& b );

    protected:

    CIStageSkinWeightDisplay( void );

    private:

    CIStageSkinWeightDisplay( const CIStageSkinWeightDisplay& src );
    CIStageSkinWeightDisplay& operator=( const CIStageSkinWeightDisplay& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H ? */
