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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIASSETCOOKER_H
#include "AssetConverterLib_CIAssetCooker.h"
#define ASSETCONVERTERLIB_CIASSETCOOKER_H
#endif /* ASSETCONVERTERLIB_CIASSETCOOKER_H ? */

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
 *  The cooker "ogrenext": the intermediate into the runtime files of OgreNext.
 *
 *  Cook() prepares OgreNext, headless when the process has no OgreNext Root (COgreNextCookEnvironment), and writes the files of
 *  every asset (CAssetCook). A Root that Cook() made is taken down when it is done, so that an application can make its own with
 *  the render system of its windows.
 *
 *  BuildInMemory() builds v2 meshes with the buffers of the render system of the Root (CInMemoryBuilder): "meshApi" of a mesh in
 *  its result is "v2". It is for an application with a Root of its own.
 *
 *  GetVersion() is part of the cache key: raise it whenever the files written for the same intermediate change.
 *  GetMaxBonesPerSubMesh() is 0 (no limit): the intermediate does not depend on the target, and a submesh that uses more
 *  bones than the mesh format of OgreNext addresses is for the cooker to split.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP COgreNextCooker : public ASSETCONVERTER::CIAssetCooker
{
    public:

    static const CORE::CString TargetName;      /**< "ogrenext" */
    static const CORE::CString CookedAreaName;  /**< "gucef-ogrenext": the folder of the asset store that holds the output of this cooker, accepted as an alias of the target name */
    static const UInt32 Version;

    COgreNextCooker( void );

    virtual ~COgreNextCooker() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTargetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetMaxBonesPerSubMesh( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The array textures of layers (CLayerArrayCook::SettingName) */
    virtual bool SupportsRule( const CORE::CString& ruleName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True: the pixel shader of the PBS normalises both */
    virtual bool UsesNormalisedTangentFrame( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Cook( const CORE::CString& intermediateDir                 ,
                       const CORE::CString& outDir                          ,
                       const ASSETCONVERTER::CCookSettings& settings        ,
                       ASSETCONVERTER::CConversionReport& report            ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BuildInMemory( const ASSETCONVERTER::CAssetScene& scene    ,
                                const CORE::CDataNode& options              ,
                                CORE::CDataNode& built                      ,
                                ASSETCONVERTER::CConversionReport& report   ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReleaseInMemory( const CORE::CDataNode& built ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes down what the cooker made of OgreNext, before the plugin unloads */
    void Release( void );

    private:

    COgreNextCookEnvironment m_environment;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */
