/*
 *  assetcookerOGRECOMMON: Cooks the light profiles of a scene of an asset of the intermediate into .gupies files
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H
#include "assetcookerOGRECOMMON_CLightProfileCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H ? */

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The extension of a cooked light profile before the codec */
static const char* const FileExtension = "gupies";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLightProfileCook::CLightProfileCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                      OGRECOMMON::COutputNames& names                          ,
                                      ASSETCONVERTER::CConversionReport& report    ,
                                      const CORE::CString& sourceName           )
    : m_scene( scene )
    , m_names( names )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_sidecar( GUCEF_NULL )
    , m_files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLightProfileCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CLightProfileCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CLightProfileCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileCook::Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();

    // the profiles: those of the scene, else those of the sidecar
    GUCEF::vector< ASSETCONVERTER::CAssetLightProfile > profiles( m_scene.m_lightProfiles );
    if ( profiles.empty() && GUCEF_NULL != m_sidecar && !ASSETCONVERTER::CConversionSidecar::ReadLightProfiles( *m_sidecar, profiles ) )
        m_report.AddWarning( m_sourceName, sceneStem, "a light profile of the sidecar cannot be read" );
    if ( profiles.empty() )
        return true;

    // the lights as the scene file is written from them
    GUCEF::vector< ASSETCONVERTER::CAssetLight > lights( m_scene.m_lights );
    GUCEF::vector< ASSETCONVERTER::CAssetLight > sidecarLights;
    if ( GUCEF_NULL != m_sidecar && ASSETCONVERTER::CConversionSidecar::ReadLights( *m_sidecar, sidecarLights ) && sidecarLights.size() == lights.size() )
        lights = sidecarLights;

    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the light profiles are not written" );
        return false;
    }

    bool ok = true;
    CORE::CString::StringVector resourceNames( profiles.size() );
    for ( size_t p=0; p<profiles.size(); ++p )
    {
        const ASSETCONVERTER::CAssetLightProfile& profile = profiles[ p ];
        const CORE::CString label = profile.name.IsNULLOrEmpty() ? "light profile " + CORE::UInt32ToString( (UInt32) p ) : "light profile " + profile.name;
        CORE::CString problem;
        if ( !profile.IsValid( problem ) )
        {
            m_report.AddWarning( m_sourceName, sceneStem, label + ": " + problem + ": the profile is left out" );
            continue;
        }

        const CORE::CString fileName = m_names.MakeFileName( profile.name.IsNULLOrEmpty() ? "lightProfile" + CORE::UInt32ToString( (UInt32) p ) : profile.name,
                                                             CORE::CString( FileExtension ) + "." + m_codec, "lightProfile" );
        CORE::CDataNode tree( FileExtension, GUCEF_DATATYPE_OBJECT );
        CORE::CDynamicBuffer bytes( 4096, true );
        if ( !profile.Serialize( tree ) || !ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, fileName, bytes ) )
        {
            m_report.AddError( m_sourceName, fileName, label + " cannot be written with the codec \"" + m_codec + "\"" );
            ok = false;
            continue;
        }
        if ( GUCEF_NULL == addFile || !addFile( context, fileName, bytes, CORE::CString::StringVector() ) )
        {
            ok = false;
            continue;
        }
        resourceNames[ p ] = fileName;
        m_files.push_back( fileName );
    }

    UInt32 lightCount = 0;
    for ( size_t l=0; l<lights.size(); ++l )
    {
        const Int32 index = lights[ l ].lightProfile;
        if ( index < 0 )
            continue;
        if ( (size_t) index >= resourceNames.size() )
        {
            m_report.AddWarning( m_sourceName, lights[ l ].name, "the light profile index " + CORE::Int32ToString( index ) + " of the light is no profile of the scene: the light has no profile" );
            continue;
        }
        if ( resourceNames[ index ].IsNULLOrEmpty() )
            continue;
        sceneSink.SetLightProfile( (UInt32) l, resourceNames[ index ] );
        ++lightCount;
    }

    m_report.AddInfo( m_sourceName, sceneStem, "light profiles written: " + CORE::UInt32ToString( (UInt32) m_files.size() ) + " file(s), " + CORE::UInt32ToString( lightCount ) + " light(s) with a profile" );
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
