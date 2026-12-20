/*
 *  assetcookerOGRECOMMON: which levels of detail the meshes of an asset get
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H
#include "assetcookerOGRECOMMON_CLodSettingsFacts.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H ? */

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
 *  Decides for the meshes of an asset where their levels of detail come from: the authored levels of the LOD groups of the
 *  source, or levels that the mesh LOD generator of the engine makes. The input is the LOD policy of the pack:
 *
 *  - "source": the authored levels;
 *  - "generate": the authored levels, and the reduction table of the pack (or that of the LOD settings of the asset) for a
 *    mesh without them;
 *  - "auto": the authored levels; the levels that the source generates itself; a chain of levels for a mesh with continuous
 *    detail in the source or with more triangles than the pack setting "autoLodMinTriangles" (2000);
 *  - "none": the first level only.
 *
 *  The MinLod of the LOD settings of the asset leaves out the levels in front of it: the level at the MinLod is the first then.
 *  The nodes of the other levels are not shown on their own.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CAssetLodPlan
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    enum EGeneration
    {
        GENERATION_NONE = 0,
        GENERATION_TABLE,       /**< the levels of a reduction table with a reduction method */
        GENERATION_SETTINGS     /**< the levels that the settings of the source describe (CLodReductionPlan) */
    };
    typedef enum EGeneration TGeneration;

    /** All of them must outlive the plan. 'reportSource' is the name of the cooker in the report */
    CAssetLodPlan( const ASSETCONVERTER::CCookSettings& settings    ,
                   const CORE::CString& reportSource                ,
                   ASSETCONVERTER::CConversionReport& report        );

    ~CAssetLodPlan();

    /**
     *  Puts the levels of the LOD groups of 'scene' in the space of the node of their first level, which is the one that shows them: the
     *  vertices of a level mesh whose node stands elsewhere are moved, turned and scaled, and its node gets the place of the first. A mesh
     *  that something else uses as well is copied for the level. A skinned level stays, as its bones place it. Call it before Build()
     */
    static void BakeLevelTransforms( ASSETCONVERTER::CAssetScene& scene );

    /** Reads the LOD groups of the scene and of the sidecar */
    void Build( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar );

    /** Whether the policy is "none" */
    bool IsDisabled( void ) const;

    /** Whether the node is a level of a LOD group that is not shown on its own */
    bool IsSecondaryNode( UInt32 node ) const;

    /** Whether the mesh is a level behind the first of a LOD group: it keeps the levels of the source */
    bool IsSecondaryMesh( UInt32 mesh ) const;

    /** The nodes of the authored levels behind a node that is a first level, from near to far; empty for others */
    const TUInt32Vector& GetLevelNodes( UInt32 node ) const;

    /** The heights and hystereses of GetLevelNodes(), one for each */
    const CLodTable::TLevelVector& GetLevels( UInt32 node ) const;

    /** The number of source levels in front of the node that the MinLod of the LOD settings left out */
    UInt32 GetDroppedLevels( UInt32 node ) const;

    /**
     *  Whether the cooker can leave out the first levels of a mesh whose levels are generated (the default is false). When it can, the
     *  levels in front of the MinLod are generated as well, and GetGeneratedStartLevel() says how many of them the cooker takes away
     */
    void SetCanDropGeneratedLevels( bool canDrop );

    /** The number of levels that a mesh with generated levels loses in front, its full detail included */
    UInt32 GetGeneratedStartLevel( void ) const;

    /**
     *  The levels to generate for a mesh.
     *  @param meshName the name of the mesh in the report
     *  @param hasAuthoredLevels whether the mesh has authored levels: nothing is generated then
     *  @param vertices the number of vertices of the mesh
     *  @param triangles the number of triangles of the mesh
     *  @param levels the reduction table, for GENERATION_TABLE
     *  @param method the reduction method of the table
     *  @param generated the levels as the source describes them, for GENERATION_SETTINGS
     */
    TGeneration GetGeneration( UInt32 mesh                                                      ,
                               const CORE::CString& meshName                                    ,
                               bool hasAuthoredLevels                                           ,
                               UInt32 vertices                                                  ,
                               UInt32 triangles                                                 ,
                               CLodTable::TLevelVector& levels                                  ,
                               CORE::CString& method                                            ,
                               ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated      ) const;

    private:

    typedef GUCEF::vector< ASSETCONVERTER::CAssetLodGroup > TLodGroupVector;

    /** The LOD groups of the scene with the generated levels and settings of the sidecar added to the groups that have none */
    static void MergeLodGroups( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar, TLodGroupVector& groups );

    void ReportFade( const ASSETCONVERTER::CAssetLodGroup& group );

    void AddAuthoredLevels( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetLodGroup& group );

    CAssetLodPlan( const CAssetLodPlan& src );              /**< not implemented */
    CAssetLodPlan& operator=( const CAssetLodPlan& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CCookSettings& m_settings;
    bool m_canDropGenerated;
    CORE::CString m_reportSource;
    ASSETCONVERTER::CConversionReport& m_report;
    CLodSettingsFacts m_facts;
    bool m_auto;                                                            /**< the policy is "auto" */
    GUCEF::map< UInt32, TUInt32Vector > m_levelNodes;                       /**< per first level node */
    GUCEF::map< UInt32, CLodTable::TLevelVector > m_levels;                 /**< per first level node */
    GUCEF::map< UInt32, UInt32 > m_droppedLevels;                           /**< per first level node */
    GUCEF::set< UInt32 > m_secondaryNodes;
    GUCEF::set< UInt32 > m_secondaryMeshes;
    GUCEF::map< UInt32, ASSETCONVERTER::CAssetLodGroup > m_generatingGroups; /**< per first level mesh the LOD group that holds generated levels or settings of the source (policy "auto") */
    TUInt32Vector m_noNodes;                                                /**< always empty */
    CLodTable::TLevelVector m_noLevels;                                     /**< always empty */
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H ? */
