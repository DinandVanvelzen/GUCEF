/*
 *  assetcookerOGRECOMMON: the generated levels of detail that a source describes, as reductions of a mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#include "AssetConverterLib_CAssetLodGroup.h"
#define ASSETCONVERTERLIB_CASSETLODGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H
#include "assetcookerOGRECOMMON_CIReducibleMesh.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONLEVEL_H
#include "assetcookerOGRECOMMON_CLodReductionLevel.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONLEVEL_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONLEVEL_H ? */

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
 *  The levels of detail that a source generates itself (CAssetLodGroup::generated), as reductions for the mesh LOD
 *  generator of an engine. A level keeps the share of the triangles (criterion "triangles"), of the vertices ("vertices")
 *  or the larger of both shares ("any") of its base level that its settings give. The generator is asked for a share of
 *  the vertices, so the reduction is found by measuring, which Apply() does with a mesh of the engine:
 *
 *  1. Build() plans the levels.
 *  2. The engine generates the levels with GetStrategyValue() and GetReduction(), gives the values of the levels of the
 *     mesh to MatchLevels() and the counts of every level that was made to CorrectReduction(), and generates again while a
 *     reduction changes, MaxPasses times at most.
 *  3. UpdateHeights() takes the measured deviations for the heights that the source does not state; when it changes one
 *     the levels are generated a last time.
 *  4. ReportLevel() tells of every level what is not as the source states it.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLodReductionPlan
{
    public:

    typedef GUCEF::vector< CLodReductionLevel > TReductionLevelVector;

    /** The most times the levels are generated to find the reductions */
    static const UInt32 MaxPasses;

    CLodReductionPlan( void );

    ~CLodReductionPlan();

    /**
     *  Plans the levels. A level whose settings give no share (a maximum deviation only) or whose base level is not made is
     *  refused by name in the report.
     *  @param reportSource the name of the cooker in the report
     *  @param subject the name of the mesh in the report
     *  @return whether there is a level to generate
     */
    bool Build( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, Float32 lodBias,
                const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Generates the levels of the plan on the mesh: finds the reductions and the heights, and reports what a level misses of
     *  its settings.
     *  @param unitsToCentimetres the number of centimetres in one unit of the mesh
     *  @param radius the radius of the bounding sphere of the mesh in its own units
     *  @return false when the mesh has no triangles or the generator refuses the levels
     */
    bool Apply( CIReducibleMesh& mesh, Float32 unitsToCentimetres, Float32 radius,
                const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report );

    /** The levels, from near to far */
    const TReductionLevelVector& GetLevels( void ) const;

    /** The value of the screen ratio pixel count strategy at which a level starts */
    Float32 GetStrategyValue( UInt32 level ) const;

    /** The part of the vertices that the generator is asked to remove for a level */
    Float32 GetReduction( UInt32 level ) const;

    /** Takes the strategy values of the levels that the mesh has, from its level 1, to know which planned level each is */
    void MatchLevels( const CLodTable::TFloatVector& strategyValues );

    /** Corrects the reduction of a level from the counts of the mesh and of its level; false when it is as wanted */
    bool CorrectReduction( UInt32 level, UInt32 baseVertices, UInt32 baseTriangles, UInt32 vertices, UInt32 triangles );

    /** Whether the height of a level follows from its deviation */
    bool NeedsDeviation( UInt32 level ) const;

    /**
     *  Sets the heights that the source does not state, CLodTable::UnrealAutoScreenSize of the deviation, and keeps every height
     *  below the one before.
     *  @param deviations per level the deviation from the mesh in centimetres, below 0 when it cannot be measured; used for the
     *         levels that need one
     *  @param radius the radius of the bounding sphere of the mesh in centimetres
     *  @return whether a height changed
     */
    bool UpdateHeights( const CLodTable::TFloatVector& deviations, Float32 radius, const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report );

    /** Reports what a level that was made misses of its settings; 'deviation' in centimetres is used when the level has a limit */
    void ReportLevel( UInt32 level, UInt32 baseVertices, UInt32 baseTriangles, UInt32 vertices, UInt32 triangles, Float32 deviation,
                      const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report ) const;

    /** The table of the levels: the heights and the reductions that were applied */
    void GetTable( CLodTable::TLevelVector& levels ) const;

    private:

    static Float32 GetMeasuredPart( const CLodReductionLevel& level, UInt32 baseVertices, UInt32 baseTriangles, UInt32 vertices, UInt32 triangles );

    private:

    TReductionLevelVector m_levels;
    Float32 m_lodBias;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H ? */
