/*
 *  assetcookerOGRECOMMON: the LOD settings of the source asset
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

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
 *  The LOD settings of the source asset as the sidecar keeps them: the rig fact "lodSettings" (the Unreal
 *  SkeletalMeshLODSettings of the mesh). The position of a LOD group in the settings is the LOD index.
 *
 *  - MinLod: the first LOD that is used. "minLod" holds a "default" and a "platforms" object with a value per platform
 *    name; the platform of a cook profile is its "platform" setting, or its name when that is empty (names compare
 *    without case).
 *  - Screen size and hysteresis per LOD group; the hysteresis holds the switch to the LOD back when the object gets
 *    smaller than the screen size of the LOD, by that part of the screen height.
 *  - Reduction: per LOD group the reduction the editor applies to generate the LOD. "terminationCriterion" selects
 *    how the percentage or maximum is read: the number of triangles or vertices as a percentage that stays
 *    (SMTC_NumOfTriangles, SMTC_NumOfVerts, SMTC_TriangleOrVert; the least reduction of the two for the last), or as
 *    a maximum (the SMTC_Abs... forms). The reduction of the cooker is the part of the vertices removed; triangles are
 *    read as vertices, the other reduction members (importances, thresholds, method) are not used, and both are
 *    reported as notes.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLodSettingsFacts
{
    public:

    CLodSettingsFacts( void );

    ~CLodSettingsFacts();

    /** Takes the LOD settings of a sidecar; false, with nothing held, when the sidecar has none */
    bool Read( const CORE::CDataNode& sidecar );

    bool IsPresent( void ) const;

    /** The number of LOD groups in the settings */
    UInt32 GetGroupCount( void ) const;

    /** The first LOD to use for the platform of the profile: the platform value, else the default, else the "minLod" of the profile */
    UInt32 GetMinLod( const ASSETCONVERTER::CCookProfile& profile ) const;

    /** The screen relative height of a LOD for the platform of the profile; 0 when the settings have none */
    Float32 GetScreenSize( UInt32 lod, const ASSETCONVERTER::CCookProfile& profile ) const;

    /** The hysteresis of a LOD; 0 when the settings have none */
    Float32 GetHysteresis( UInt32 lod ) const;

    /**
     *  The reduction table of the LOD groups from 'firstLod' (at least 1) on (the generated levels of a mesh that has no
     *  levels of its own): a level for every group that has a screen size and a reduction that removes vertices.
     *  @param baseVertices the number of vertices of the mesh, for the maximum forms of the termination criterion
     *  @param baseTriangles the number of triangles of the mesh
     *  @return the number of levels
     */
    UInt32 BuildReductionTable( const ASSETCONVERTER::CCookProfile& profile, UInt32 firstLod, UInt32 baseVertices, UInt32 baseTriangles, CLodTable::TLevelVector& levels, CORE::CString::StringVector& notes ) const;

    private:

    const CORE::CDataNode* FindGroup( UInt32 lod ) const;

    static bool FindPlatformValue( const CORE::CDataNode& valueNode, const ASSETCONVERTER::CCookProfile& profile, CORE::CVariant& value );

    private:

    CORE::CDataNode m_settings;
    bool m_present;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H ? */
