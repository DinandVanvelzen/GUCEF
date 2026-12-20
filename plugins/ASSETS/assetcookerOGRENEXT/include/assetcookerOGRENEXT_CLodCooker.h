/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLODCOOKER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CLODCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#include "AssetConverterLib_CAssetLodGroup.h"
#define ASSETCONVERTERLIB_CASSETLODGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#include "assetcookerOGRECOMMON_CLodGeneratorSettings.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Generates levels of detail on a v1 mesh with the MeshLodGenerator of OgreNext, with the values of the screen ratio pixel count
 *  strategy (OGRECOMMON::CLodTable). The import to a v2 mesh takes the levels along: they share the vertices of the mesh.
 *
 *  The mesh has its bounds. Called under the line lock (COgreNextLineLockScope) inside a CLodStrategyScope.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CLodCooker
{
    public:

    /**
     *  Generates the levels of a reduction table.
     *  @param method "proportional", "constant" or "collapseCost"
     *  @return the number of levels made: those that would not have fewer vertices than the level before, and those
     *          that save less than the settings ask for, are left out
     */
    static UInt32 GenerateLevels( Ogre::v1::MeshPtr& mesh                               ,
                                  const OGRECOMMON::CLodTable::TLevelVector& levels     ,
                                  const CORE::CString& method                           ,
                                  const OGRECOMMON::CLodGeneratorSettings& settings     ,
                                  Float32 lodBias                                       ,
                                  ASSETCONVERTER::CConversionReport& report             );

    /** Generates the levels that a source describes (OGRECOMMON::CLodReductionPlan); the number of levels made */
    static UInt32 GenerateFromSettings( Ogre::v1::MeshPtr& mesh                                                 ,
                                        const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated       ,
                                        const OGRECOMMON::CLodGeneratorSettings& settings                       ,
                                        Float32 unitsToCentimetres                                              ,
                                        Float32 lodBias                                                         ,
                                        ASSETCONVERTER::CConversionReport& report                               );

    /**
     *  Orders the triangles of the generated levels of a submesh for the vertex cache (ASSETCONVERTER::CIndexOrderOptimiser); the vertices keep the
     *  order of the first level
     */
    static void OrderLevels( Ogre::v1::Mesh& mesh, UInt32 subMeshIndex );

    /** The triangles of a submesh at a level (0 is the mesh itself); empty when it has none there */
    static void ReadLevelIndices( const Ogre::v1::Mesh& mesh, UInt32 subMeshIndex, UInt32 level, GUCEF::vector< UInt32 >& indices );

    /**
     *  The surface of a level of the mesh (0 is the mesh itself): the positions that its triangles use, renumbered in the order of
     *  first use, and its triangles. False when it has none
     */
    static bool CollectLevel( const Ogre::v1::Mesh& mesh, UInt32 level, GUCEF::vector< Float32 >& positions, GUCEF::vector< UInt32 >& indices );

    private:

    CLodCooker( void );     /**< not implemented */
    ~CLodCooker();          /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLODCOOKER_H ? */
