/*
 *  assetcookerOGRECOMMON: how the mesh LOD generators of the engines reduce a mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How the levels of detail of a mesh are generated, the "generator" node of the "lod" rules:
 *
 *      "lod": { "generator": { "method": "auto", "simplifier": { "uvWeight": 1 }, "minimumSaving": 0.2,
 *               "preventHoles": "auto", "preventBreakingLines": false, "outsideWeight": 0, "outsideWalkAngle": 0 } }
 *
 *  - method: "simplifier" makes them with the simplifier of the asset converter (CSimplifiedLevels), "engine" with the mesh LOD generator of
 *    the engine. "auto" (the default) takes the simplifier, unless one of the options that only the generator of the engine has is given:
 *    preventHoles, preventBreakingLines, outsideWeight or outsideWalkAngle. The reduction methods "constant" and "collapseCost" of a
 *    table are of the engine too.
 *  - simplifier: the weights and switches of ASSETCONVERTER::CMeshSimplifySettings. Its triangles and ratio do not count here,
 *    and neither do its pixelError and levelWeights, which are for "SimplifyMeshes"; the levelWeights of that go over the weights given here.
 *  - preventHoles: no edge is collapsed that takes triangles away without closing the gap. "auto" (the default) does so for a mesh
 *    with a material that is masked or drawn from both sides: leaves, fences, cloth, whose thin parts get holes otherwise. true
 *    and false hold for every mesh.
 *  - preventBreakingLines: the same for the lines of a mesh. The generator of OgreNext has neither of these two: they hold for Ogre 1.x.
 *  - outsideWeight: above 0, what is seen from outside costs more to reduce, so that inner faces go first. 0 (the default) leaves it out:
 *    the generator takes the convex hull of the mesh for the outside and the parts of a concave mesh that are not near it for the
 *    inside, and it takes much longer. outsideWalkAngle is the cosine of the angle by which it goes on from the hull.
 *  - minimumSaving: a level of a reduction table that does not leave out this part of the triangles of the level before it is not
 *    made: it costs its index buffer and its switch and saves next to nothing. 0 keeps every level.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLodGeneratorSettings
{
    public:

    CLodGeneratorSettings( void );

    /** The settings of the "lod" rules for a mesh of the scene */
    CLodGeneratorSettings( const CORE::CDataNode& lodSettings, const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& mesh );

    ~CLodGeneratorSettings();

    /** Whether the mesh has a material that is masked or drawn from both sides */
    static bool HasThinParts( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& mesh );

    /**
     *  Whether the generator of the engine makes the levels instead of the simplifier (CSimplifiedLevels): asked for with the "method" "engine",
     *  or without a method by an option that only the generator of the engine has (all but minimumSaving and simplifier)
     */
    bool UsesEngineGenerator( void ) const;

    /** The settings of the simplifier, the "simplifier" of the generator: how it weighs what; the targets are those of the levels */
    const ASSETCONVERTER::CMeshSimplifySettings& GetSimplifySettings( void ) const;

    /** What is wrong with the settings, empty when nothing is */
    const CORE::CString& GetProblem( void ) const;

    bool PreventsHoles( void ) const;
    bool PreventsBreakingLines( void ) const;
    Float32 GetOutsideWeight( void ) const;
    Float32 GetOutsideWalkAngle( void ) const;
    Float32 GetMinimumSaving( void ) const;

    /** Gives the generator options of an engine the weight of the outside, which both lines have (Ogre::LodConfig::Advanced) */
    template< class TAdvanced >
    void ApplyTo( TAdvanced& advanced ) const
    {GUCEF_TRACE;

        advanced.outsideWeight = m_outsideWeight;
        advanced.outsideWalkAngle = m_outsideWalkAngle;
    }

    /**
     *  The levels of a table that are worth it: 'levels' in the order of the mesh, 'triangles' the triangles of the mesh and of each of these
     *  levels. A level stays when it leaves out the minimum saving of the triangles of the last level that stays
     */
    void SelectLevels( const CLodTable::TLevelVector& levels, const CLodTable::TUInt32Vector& triangles, CLodTable::TLevelVector& kept ) const;

    private:

    bool m_usesEngineGenerator;
    ASSETCONVERTER::CMeshSimplifySettings m_simplifySettings;
    CORE::CString m_problem;
    bool m_preventsHoles;
    bool m_preventsBreakingLines;
    Float32 m_outsideWeight;
    Float32 m_outsideWalkAngle;
    Float32 m_minimumSaving;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H ? */
