/*
 *  AssetConverterLib: the global systems of the converter library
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

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H
#include "AssetConverterLib_CEnvelopeVisibilitySkinWeightMethod.h"
#define ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H
#endif /* ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H ? */

#ifndef ASSETCONVERTERLIB_CGEODESICSKINWEIGHTMETHOD_H
#include "AssetConverterLib_CGeodesicSkinWeightMethod.h"
#define ASSETCONVERTERLIB_CGEODESICSKINWEIGHTMETHOD_H
#endif /* ASSETCONVERTERLIB_CGEODESICSKINWEIGHTMETHOD_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */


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

class CModule;
class CAssetPluginRegistry;
class CEncodedTextureLedger;
class CPlatformProfileRegistry;
class CPackBuildStepRegistry;
class CPackBuildReferenceCodecRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  The global systems of the converter library, created on first use after the globals of the modules it uses
 *  (gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY), and destroyed when the library unloads. It owns the
 *  plugin registry with the built-in post-processors and validators and the registries of the pack builds (platform
 *  profiles, step executors, reference codecs), and registers the tasks of the asset conversion and of the pack builds
 *  with the task manager. The library is listed for plugin link-back, so importer, cooker and other converter
 *  plugins find it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetConverterGlobal
{
    public:

    /** The global, created on first use; null after the library unloaded */
    static CAssetConverterGlobal* Instance( void );

    static CAssetConverterGlobal* InstanceIfCreated( void );

    CAssetPluginRegistry& GetPluginRegistry( void );

    /** The factory of the methods of CSkinWeightSolver, by type name; holds the built-in "envelopeVisibility" and "geodesic" */
    TSkinWeightMethodFactory& GetSkinWeightMethodFactory( void );

    /** The block compressed texture files that the cooks of this process have written */
    CEncodedTextureLedger& GetEncodedTextureLedger( void );

    /** The platform profiles of the process; the last one loaded with an id is used */
    CPlatformProfileRegistry& GetPlatformProfileRegistry( void );

    /** The executors of the steps of a pack build; holds the built-in ones */
    CPackBuildStepRegistry& GetPackBuildStepRegistry( void );

    /** The codecs that find and replace the references in the index files of a pack; holds the built-in ones */
    CPackBuildReferenceCodecRegistry& GetPackBuildReferenceCodecRegistry( void );

    /** The version of the converter library: raised whenever its output for the same input changes; part of every cache key */
    static UInt32 GetConverterVersion( void );

    private:
    friend class CModule;

    static void Deinstance( void );

    static void AllowCreation( void );

    CAssetConverterGlobal( void );

    ~CAssetConverterGlobal();

    void Initialize( void );

    CAssetConverterGlobal( const CAssetConverterGlobal& src );            /**< not implemented */
    CAssetConverterGlobal& operator=( const CAssetConverterGlobal& src ); /**< not implemented */

    private:

    CAssetPluginRegistry* m_pluginRegistry;
    CEncodedTextureLedger* m_encodedTextureLedger;
    CORE::CTaskManager::TTaskConsumerFactory* m_taskFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_textureEncodeTaskFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_pieceTaskFactory;
    TSkinWeightMethodFactory* m_skinWeightMethodFactory;
    TEnvelopeVisibilitySkinWeightMethodFactory* m_envelopeVisibilityFactory;
    TGeodesicSkinWeightMethodFactory* m_geodesicFactory;
    CPlatformProfileRegistry* m_platformProfileRegistry;
    CPackBuildStepRegistry* m_packBuildStepRegistry;
    CPackBuildReferenceCodecRegistry* m_packBuildReferenceCodecRegistry;
    CORE::CTaskManager::TTaskConsumerFactory* m_packBuildStepTaskFactory;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */
