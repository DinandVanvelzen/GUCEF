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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CINMEMORYBUILDER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CINMEMORYBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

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
 *  Builds the meshes, skeletons and datablocks of a scene in the OgreNext of the process, to draw and not to write
 *  (ASSETCONVERTER::CIAssetCooker::BuildInMemory() gives the options and the result): v2 meshes, with the poses of their morph
 *  targets, whose buffers are of the render system. A mesh has its first level of detail
 *  only, unless the options ask for the levels ("levels"): then the authored levels of a LOD group are in the mesh of its first
 *  level. When they cannot be levels of one mesh it has the first one, which the report says.
 *
 *  A material without a name in the options gets a datablock with its factors, and with its textures when the options have a place
 *  for them ("textureRoot", "textureGroup"): the textures are written as pictures, not block compressed. That needs the HLMS PBS and
 *  Unlit of the application; without them its submeshes keep the name of a datablock that is not there, which OgreNext draws with
 *  its default datablock.
 */
class GUCEF_HIDDEN CInMemoryBuilder
{
    public:

    /** 'environment' is prepared; both must outlive the builder */
    CInMemoryBuilder( const COgreNextCookEnvironment& environment, ASSETCONVERTER::CConversionReport& report );

    ~CInMemoryBuilder();

    /** False when a part cannot be built or there is no mesh; what was built is in 'built' either way */
    bool Build( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built );

    /** Takes what Build() made out of OgreNext. A datablock that a renderable still has stays, with a warning in the log */
    static void Release( const CORE::CDataNode& built );

    private:

    /** Makes the datablocks of the materials that have none of the application, and adds them to 'built' */
    void BuildDatablocks( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, const CORE::CString& prefix, const GUCEF::vector< UInt32 >& materials, bool needsDefault,
                          const CORE::CString::StringVector& materialNames, const CORE::CString& defaultMaterial, CORE::CDataNode& built );

    CInMemoryBuilder( const CInMemoryBuilder& src );              /**< not implemented */
    CInMemoryBuilder& operator=( const CInMemoryBuilder& src );   /**< not implemented */

    private:

    const COgreNextCookEnvironment& m_environment;
    ASSETCONVERTER::CConversionReport& m_report;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CINMEMORYBUILDER_H ? */
