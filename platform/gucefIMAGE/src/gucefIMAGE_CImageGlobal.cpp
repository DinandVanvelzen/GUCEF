/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CGUIIMAGECODEC_H
#include "gucefIMAGE_CGUIImageCodec.h"
#define GUCEF_IMAGE_CGUIIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUIIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#include "gucefIMAGE_CGupImgImageCodec.h"
#define GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUPIMGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CDDSIMAGECODEC_H
#include "gucefIMAGE_CDdsImageCodec.h"
#define GUCEF_IMAGE_CDDSIMAGECODEC_H
#endif /* GUCEF_IMAGE_CDDSIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CKTX2IMAGECODEC_H
#include "gucefIMAGE_CKtx2ImageCodec.h"
#define GUCEF_IMAGE_CKTX2IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX2IMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CKTX1IMAGECODEC_H
#include "gucefIMAGE_CKtx1ImageCodec.h"
#define GUCEF_IMAGE_CKTX1IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX1IMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#include "gucefIMAGE_CImageCodecRegistry.h"
#define GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECODECREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECPLUGINMANAGER_H
#include "gucefIMAGE_CImageCodecPluginManager.h"
#define GUCEF_IMAGE_CIMAGECODECPLUGINMANAGER_H
#endif /* GUCEF_IMAGE_CIMAGECODECPLUGINMANAGER_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#include "gucefIMAGE_CImageGlobal.h"

#ifndef GUCEF_IMAGE_CIMAGEUPSCALERREGISTRY_H
#include "gucefIMAGE_CImageUpscalerRegistry.h"
#define GUCEF_IMAGE_CIMAGEUPSCALERREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGEUPSCALERREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CMMPXIMAGEUPSCALER_H
#include "gucefIMAGE_CMmpxImageUpscaler.h"
#define GUCEF_IMAGE_CMMPXIMAGEUPSCALER_H
#endif /* GUCEF_IMAGE_CMMPXIMAGEUPSCALER_H ? */

#ifndef GUCEF_IMAGE_CASYNCIMAGEUPSCALE_H
#include "gucefIMAGE_CAsyncImageUpscale.h"
#define GUCEF_IMAGE_CASYNCIMAGEUPSCALE_H
#endif /* GUCEF_IMAGE_CASYNCIMAGEUPSCALE_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageGlobal* CImageGlobal::g_instance = GUCEF_NULL;

TAsyncImageUpscaleTaskFactory g_asyncImageUpscaleTaskFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageGlobal*
CImageGlobal::Instance()
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        g_instance = new CImageGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CImageGlobal::Deinstance( void )
{GUCEF_TRACE;

    delete g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CImageGlobal::Initialize( void )
{GUCEF_TRACE;

    // Ensure the Core systems are initialzed first since this module depends on Core
    CORE::CCoreGlobal::Instance();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Initializing gucefIMAGE Global systems" );

    CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
    CORE::CCodecRegistry::TCodecFamilyRegistryPtr registry; 
        
    if ( !codecRegistry.IsRegistered( "ImageCodec" ) )
    {
        registry = CORE::CCodecRegistry::TCodecFamilyRegistryTypedPtr( new CORE::CCodecRegistry::TCodecFamilyRegistry() );
        codecRegistry.Register( "ImageCodec", registry );
    }
    else
    {
        registry = codecRegistry.Lookup( "ImageCodec" );
    }

    // Register the dummy codec for our native format
    registry->Register( "gui", CORE::CCodecRegistry::TICodecTypedPtr( new CGUIImageCodec() ) );

    // The built-in PNG encoder, with the priority of portable software so a "png" codec of an image plugin takes its place
    // while that plugin is loaded. It is not put in the image codec registry, where it would keep plugins from registering "png"
    m_pngCodec = CORE::CCodecRegistry::TICodecTypedPtr( GUCEF_NEW CPngImageCodec() );
    codecRegistry.RegisterCodec( m_pngCodec, CORE::CCodecRegistry::SoftwareCodecPriority );

    // The built-in texture containers, registered the same way for the same reason
    m_ddsCodec = CORE::CCodecRegistry::TICodecTypedPtr( GUCEF_NEW CDdsImageCodec() );
    codecRegistry.RegisterCodec( m_ddsCodec, CORE::CCodecRegistry::SoftwareCodecPriority );
    m_ktx2Codec = CORE::CCodecRegistry::TICodecTypedPtr( GUCEF_NEW CKtx2ImageCodec() );
    codecRegistry.RegisterCodec( m_ktx2Codec, CORE::CCodecRegistry::SoftwareCodecPriority );
    m_ktx1Codec = CORE::CCodecRegistry::TICodecTypedPtr( GUCEF_NEW CKtx1ImageCodec() );
    codecRegistry.RegisterCodec( m_ktx1Codec, CORE::CCodecRegistry::SoftwareCodecPriority );

    m_imageCodecRegistry = new CImageCodecRegistry();

    // The native image format of the framework
    CORE::CTSharedPtr< CGupImgImageCodec, MT::CMutex > gupImgCodec( GUCEF_NEW CGupImgImageCodec() );
    m_imageCodecRegistry->Register( CGupImgImageCodec::CodecTypeName, gupImgCodec );
    m_imageUpscalerRegistry = new CImageUpscalerRegistry();
    m_imageCompressorRegistry = new CImageCompressorRegistry();
    m_mmpxUpscaler = new CMmpxImageUpscaler();
    m_imageUpscalerRegistry->Register( m_mmpxUpscaler );
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CAsyncImageUpscale::TaskType, &g_asyncImageUpscaleTaskFactory );
    m_imageCodecPluginManager = new CImageCodecPluginManager();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefIMAGE Global systems initialized" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefIMAGE" );
}

/*-------------------------------------------------------------------------*/

CImageGlobal::CImageGlobal( void )
    : m_imageCodecPluginManager( GUCEF_NULL ) ,
      m_imageCodecRegistry( GUCEF_NULL )      ,
      m_imageUpscalerRegistry( GUCEF_NULL )   ,
      m_imageCompressorRegistry( GUCEF_NULL ) ,
      m_mmpxUpscaler( GUCEF_NULL )            ,
      m_pngCodec()                            ,
      m_ddsCodec()                            ,
      m_ktx2Codec()                           ,
      m_ktx1Codec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImageGlobal::~CImageGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Shutting down gucefIMAGE global systems" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefIMAGE" );

    CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
    CORE::CCodecRegistry::TCodecFamilyRegistryPtr registry;
    
    if ( codecRegistry.IsRegistered( "ImageCodec" ) )
    {
        registry = codecRegistry.Lookup( "ImageCodec" );
        
        // unregister the dummy codec for our native format
        registry->Unregister( "gui" );
    }
    if ( !m_pngCodec.IsNULL() )
    {
        codecRegistry.UnregisterCodec( m_pngCodec );
        m_pngCodec.Unlink();
    }
    if ( !m_ddsCodec.IsNULL() )
    {
        codecRegistry.UnregisterCodec( m_ddsCodec );
        m_ddsCodec.Unlink();
    }
    if ( !m_ktx2Codec.IsNULL() )
    {
        codecRegistry.UnregisterCodec( m_ktx2Codec );
        m_ktx2Codec.Unlink();
    }
    if ( !m_ktx1Codec.IsNULL() )
    {
        codecRegistry.UnregisterCodec( m_ktx1Codec );
        m_ktx1Codec.Unlink();
    }

    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CAsyncImageUpscale::TaskType );

    delete m_imageCodecPluginManager;
    m_imageCodecPluginManager = GUCEF_NULL;
    if ( GUCEF_NULL != m_imageCodecRegistry )
        m_imageCodecRegistry->Unregister( CGupImgImageCodec::CodecTypeName );
    delete m_imageCodecRegistry;
    m_imageCodecRegistry = GUCEF_NULL;
    delete m_imageUpscalerRegistry;
    m_imageUpscalerRegistry = GUCEF_NULL;
    delete m_imageCompressorRegistry;
    m_imageCompressorRegistry = GUCEF_NULL;
    delete m_mmpxUpscaler;
    m_mmpxUpscaler = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CImageCodecPluginManager&
CImageGlobal::GetImageCodecPluginManager( void )
{GUCEF_TRACE;

    return *m_imageCodecPluginManager;
}

/*-------------------------------------------------------------------------*/

CImageCodecRegistry&
CImageGlobal::GetImageCodecRegistry( void )
{GUCEF_TRACE;

    return *m_imageCodecRegistry;
}

/*-------------------------------------------------------------------------*/

CImageUpscalerRegistry&
CImageGlobal::GetImageUpscalerRegistry( void )
{GUCEF_TRACE;

    return *m_imageUpscalerRegistry;
}

/*-------------------------------------------------------------------------*/

CImageCompressorRegistry&
CImageGlobal::GetImageCompressorRegistry( void )
{GUCEF_TRACE;

    return *m_imageCompressorRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
