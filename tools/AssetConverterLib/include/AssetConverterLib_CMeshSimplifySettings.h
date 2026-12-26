/*
 *  AssetConverterLib: how a mesh is reduced to fewer triangles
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How CMeshSimplifier reduces a mesh. As settings ("SimplifyMeshes" in the rules, the presets and the overrides of a pack):
 *
 *      "SimplifyMeshes": { "ratio": 0.25, "maxDeviation": 0.01, "foliage": "auto" }
 *
 *  What ends the reduction, of which one has to be given for a reduction; the first that is met counts:
 *  - triangles: the triangles that the whole asset may have; every mesh gets its share.
 *  - ratio: the part of the triangles of every mesh that stays, above 0 and below 1.
 *  - maxDeviation: how far the surface may move, as a part of the largest side of the mesh; normals and texture count too. For the cards of foliage it is how
 *    far the outline of a card may move.
 *
 *  The levels of detail after the first:
 *  - levels: the triangles that the whole asset has in each of them, fewer in every next one ("levels": [ 5500, 2400 ]). The cooker makes them from the
 *    reduced mesh and computes the screen sizes at which they take over; they are not in the intermediate as meshes. A mesh that has levels of its own keeps those.
 *  - screenSizes: the screen size at which each of the levels takes over, falling: the diameter of the sphere around the mesh as a part of the height of the
 *    picture ("screenSizes": [ 0.1, 0.04 ]). At a distance d and a vertical field of view f it is diameter / ( 2 d tan( f / 2 ) ). Without it the cooker computes them.
 *  - pixelError: how many pixels, at 1080 lines, the surface of a level may be off where it takes over, from 0.1 to 100, 8 by default. The cooker computes the
 *    screen sizes from it and from the measured deviation, so it does not count for screenSizes. A smaller one lets the levels take over further away.
 *  - levelWeights: weights for the reduction of these levels only ("levelWeights": { "normalWeight": 1, "uvWeight": 1 }), with the names of those below. What is
 *    not given is as the rules of the cooker have it ("lod": { "generator": { "simplifier": ... } }), whose defaults are the ones here. The mesh itself
 *    may need others: when its surface is transferred to a new texture the shape counts more, while the levels show that texture and need their normals.
 *
 *  What it takes care of:
 *  - minTriangles: a mesh with fewer triangles stays as it is.
 *  - normalWeight, uvWeight, colourWeight, skinWeight, morphWeight: what a change of the shading, of the place of the texture, of the
 *    vertex colours, of the influences of the joints and of the shape of the morph targets costs in proportion to one of the surface.
 *  - lockBorders: the vertices of open edges stay where they are: for the parts of something that has to fit together.
 *  - removeParts: small loose parts may go.
 *  - crossSeams: hard edges and seams of the texture may go when the target is not met or costs much more otherwise. The triangles over a
 *    seam get texture coordinates of one side of it (CLevelTextureFitter).
 *  - foliage: "auto" reduces submeshes of many small loose cards with a masked, blended or double sided material as leaves, "on" all submeshes
 *    of loose cards, "off" none. Every leaf stays at its place and with its size and gets fewer triangles inside its outline, so the target is missed
 *    when all have their fewest; levels with fewer triangles come from the step "FoliageLevels". For fences and signs of loose cards "off" is right.
 *
 *  "maxCardScale" of older settings is accepted and has no effect.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMeshSimplifySettings
{
    public:

    enum EFoliage
    {
        FOLIAGE_AUTO = 0,
        FOLIAGE_ON,
        FOLIAGE_OFF
    };
    typedef enum EFoliage TFoliage;

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    UInt32 m_triangles;           /**< 0: not given */
    Float32 m_ratio;              /**< 0: not given */
    Float32 m_maxDeviation;       /**< 0: not given */
    TUInt32Vector m_levels;       /**< empty: the cooker decides */
    TFloat32Vector m_screenSizes; /**< empty: the cooker computes them; else one for each of the levels */
    Float32 m_pixelError;         /**< for the screen sizes that the cooker computes */
    CMeshSimplifyWeights m_levelWeights;  /**< for the levels, not for the mesh itself */
    UInt32 m_minTriangles;
    Float32 m_normalWeight;
    Float32 m_uvWeight;
    Float32 m_colourWeight;
    Float32 m_skinWeight;
    Float32 m_morphWeight;
    bool m_lockBorders;
    bool m_removeParts;
    bool m_crossSeams;
    TFoliage m_foliage;

    static const Float32 DefaultPixelError;

    CMeshSimplifySettings( void );

    ~CMeshSimplifySettings();

    /** Whether something ends the reduction: without it there is none */
    bool HasTarget( void ) const;

    /** The triangles that stay of a mesh with 'meshTriangles' of the 'assetTriangles' of its asset; 0 when only the deviation ends the reduction */
    UInt32 GetTargetTriangles( UInt32 meshTriangles, UInt32 assetTriangles ) const;

    void Serialize( CORE::CDataNode& node ) const;

    /** Reads what the node has over the values there are; false, with the problem, for a value that is not allowed. The values are the allowed ones then */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    static CORE::CString FoliageToString( TFoliage foliage );
    static bool StringToFoliage( const CORE::CString& text, TFoliage& foliage );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */
