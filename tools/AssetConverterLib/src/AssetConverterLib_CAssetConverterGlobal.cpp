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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H
#include "gucefGEOMETRY_CGeometryGlobal.h"
#define GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H
#endif /* GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERSIONTASKCONSUMER_H
#include "AssetConverterLib_CAssetConversionTaskConsumer.h"
#define ASSETCONVERTERLIB_CASSETCONVERSIONTASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERSIONTASKCONSUMER_H ? */

#ifndef ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H
#include "AssetConverterLib_CEncodedTextureLedger.h"
#define ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H
#endif /* ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODETASKCONSUMER_H
#include "AssetConverterLib_CTextureEncodeTaskConsumer.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODETASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODETASKCONSUMER_H ? */

#ifndef ASSETCONVERTERLIB_CPIECETASKCONSUMER_H
#include "AssetConverterLib_CPieceTaskConsumer.h"
#define ASSETCONVERTERLIB_CPIECETASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CPIECETASKCONSUMER_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#include "AssetConverterLib_CPackBuildStepRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#include "AssetConverterLib_CPackBuildReferenceCodecRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPTASKCONSUMER_H
#include "AssetConverterLib_CPackBuildStepTaskConsumer.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPTASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPTASKCONSUMER_H ? */

#include "AssetConverterLib_CAssetConverterGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static CAssetConverterGlobal* g_instance = GUCEF_NULL;
static bool g_unloaded = false;     /**< set when the library unloaded: the global is not created again until it loads */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetConverterGlobal*
CAssetConverterGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        if ( g_unloaded )
            return GUCEF_NULL;

        // the modules this one depends on first
        CORE::CCoreGlobal::Instance();
        VFS::CVfsGlobal::Instance();
        IMAGE::CImageGlobal::Instance();
        // the codec registry and the plugin manager of the audio codec plugins, before plugins are loaded. Those of the video codec
        // plugins come with the video step of the registry of Initialize()
        AUDIO::CAudioGlobal::Instance();
        MATH::CMathGlobal::Instance();
        GEOMETRY::CGeometryGlobal::Instance();
        ANIMATION::CAnimationGlobal::Instance();

        g_instance = GUCEF_NEW CAssetConverterGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

CAssetConverterGlobal*
CAssetConverterGlobal::InstanceIfCreated( void )
{GUCEF_TRACE;

    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CAssetConverterGlobal::AllowCreation( void )
{GUCEF_TRACE;

    g_unloaded = false;
}

/*-------------------------------------------------------------------------*/

void
CAssetConverterGlobal::Deinstance( void )
{GUCEF_TRACE;

    g_unloaded = true;
    CAssetConverterGlobal* global = g_instance;
    g_instance = GUCEF_NULL;
    GUCEF_DELETE global;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetConverterGlobal::GetConverterVersion( void )
{GUCEF_TRACE;

    // 2: the sidecar holds the normalized relations of the asset ("relations")
    // 3: the cook targets are no part of the cache key, the cache entry lists the cooker versions in "cookedBy"
    // 4: baked textures are named after their contents alone
    // 5: the sky names the ground sphere of the atmosphere
    // 6: mappings and role space clips of skeletons that face -Z have their own forward
    return 6;
}

/*-------------------------------------------------------------------------*/

CAssetConverterGlobal::CAssetConverterGlobal( void )
    : m_pluginRegistry( GUCEF_NULL )
    , m_encodedTextureLedger( GUCEF_NULL )
    , m_taskFactory( GUCEF_NULL )
    , m_textureEncodeTaskFactory( GUCEF_NULL )
    , m_pieceTaskFactory( GUCEF_NULL )
    , m_skinWeightMethodFactory( GUCEF_NULL )
    , m_envelopeVisibilityFactory( GUCEF_NULL )
    , m_geodesicFactory( GUCEF_NULL )
    , m_platformProfileRegistry( GUCEF_NULL )
    , m_packBuildStepRegistry( GUCEF_NULL )
    , m_packBuildReferenceCodecRegistry( GUCEF_NULL )
    , m_packBuildStepTaskFactory( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetConverterGlobal::Initialize( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Initializing AssetConverterLib global systems" );

    m_pluginRegistry = GUCEF_NEW CAssetPluginRegistry();
    m_pluginRegistry->RegisterBuiltIns();
    m_encodedTextureLedger = GUCEF_NEW CEncodedTextureLedger();

    m_skinWeightMethodFactory = GUCEF_NEW TSkinWeightMethodFactory();
    m_envelopeVisibilityFactory = GUCEF_NEW TEnvelopeVisibilitySkinWeightMethodFactory();
    m_skinWeightMethodFactory->RegisterConcreteFactory( CEnvelopeVisibilitySkinWeightMethod::TypeName, m_envelopeVisibilityFactory );
    m_geodesicFactory = GUCEF_NEW TGeodesicSkinWeightMethodFactory();
    m_skinWeightMethodFactory->RegisterConcreteFactory( CGeodesicSkinWeightMethod::TypeName, m_geodesicFactory );

    m_taskFactory = GUCEF_NEW TAssetConversionTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CAssetConversionTaskConsumer::TaskType, m_taskFactory );
    m_textureEncodeTaskFactory = GUCEF_NEW TTextureEncodeTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CTextureEncodeTaskConsumer::TaskType, m_textureEncodeTaskFactory );
    m_pieceTaskFactory = GUCEF_NEW TPieceTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CPieceTaskConsumer::TaskType, m_pieceTaskFactory );

    m_platformProfileRegistry = GUCEF_NEW CPlatformProfileRegistry();
    m_packBuildStepRegistry = GUCEF_NEW CPackBuildStepRegistry();
    m_packBuildStepRegistry->RegisterBuiltIns();
    m_packBuildReferenceCodecRegistry = GUCEF_NEW CPackBuildReferenceCodecRegistry();
    m_packBuildReferenceCodecRegistry->RegisterBuiltIns();
    m_packBuildStepTaskFactory = GUCEF_NEW TPackBuildStepTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CPackBuildStepTaskConsumer::TaskType, m_packBuildStepTaskFactory );

    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "AssetConverterLib" );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetConverterLib global systems initialized" );
}

/*-------------------------------------------------------------------------*/

CAssetConverterGlobal::~CAssetConverterGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Shutting down AssetConverterLib global systems" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "AssetConverterLib" );

    // reverse order of creation
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CPackBuildStepTaskConsumer::TaskType );
    GUCEF_DELETE m_packBuildStepTaskFactory;
    m_packBuildStepTaskFactory = GUCEF_NULL;
    GUCEF_DELETE m_packBuildReferenceCodecRegistry;
    m_packBuildReferenceCodecRegistry = GUCEF_NULL;
    GUCEF_DELETE m_packBuildStepRegistry;
    m_packBuildStepRegistry = GUCEF_NULL;
    GUCEF_DELETE m_platformProfileRegistry;
    m_platformProfileRegistry = GUCEF_NULL;

    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CPieceTaskConsumer::TaskType );
    GUCEF_DELETE m_pieceTaskFactory;
    m_pieceTaskFactory = GUCEF_NULL;
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CTextureEncodeTaskConsumer::TaskType );
    GUCEF_DELETE m_textureEncodeTaskFactory;
    m_textureEncodeTaskFactory = GUCEF_NULL;
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CAssetConversionTaskConsumer::TaskType );
    GUCEF_DELETE m_taskFactory;
    m_taskFactory = GUCEF_NULL;

    m_skinWeightMethodFactory->UnregisterConcreteFactory( CGeodesicSkinWeightMethod::TypeName );
    m_skinWeightMethodFactory->UnregisterConcreteFactory( CEnvelopeVisibilitySkinWeightMethod::TypeName );
    GUCEF_DELETE m_skinWeightMethodFactory;
    m_skinWeightMethodFactory = GUCEF_NULL;
    GUCEF_DELETE m_envelopeVisibilityFactory;
    m_envelopeVisibilityFactory = GUCEF_NULL;
    GUCEF_DELETE m_geodesicFactory;
    m_geodesicFactory = GUCEF_NULL;

    GUCEF_DELETE m_encodedTextureLedger;
    m_encodedTextureLedger = GUCEF_NULL;

    GUCEF_DELETE m_pluginRegistry;
    m_pluginRegistry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAssetPluginRegistry&
CAssetConverterGlobal::GetPluginRegistry( void )
{GUCEF_TRACE;

    return *m_pluginRegistry;
}

/*-------------------------------------------------------------------------*/

CEncodedTextureLedger&
CAssetConverterGlobal::GetEncodedTextureLedger( void )
{GUCEF_TRACE;

    return *m_encodedTextureLedger;
}

/*-------------------------------------------------------------------------*/

TSkinWeightMethodFactory&
CAssetConverterGlobal::GetSkinWeightMethodFactory( void )
{GUCEF_TRACE;

    return *m_skinWeightMethodFactory;
}

/*-------------------------------------------------------------------------*/

CPlatformProfileRegistry&
CAssetConverterGlobal::GetPlatformProfileRegistry( void )
{GUCEF_TRACE;

    return *m_platformProfileRegistry;
}

/*-------------------------------------------------------------------------*/

CPackBuildStepRegistry&
CAssetConverterGlobal::GetPackBuildStepRegistry( void )
{GUCEF_TRACE;

    return *m_packBuildStepRegistry;
}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceCodecRegistry&
CAssetConverterGlobal::GetPackBuildReferenceCodecRegistry( void )
{GUCEF_TRACE;

    return *m_packBuildReferenceCodecRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
