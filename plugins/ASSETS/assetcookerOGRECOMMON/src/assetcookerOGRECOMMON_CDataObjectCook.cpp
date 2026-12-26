/*
 *  assetcookerOGRECOMMON: shared by the asset cookers of the Ogre lines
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

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "assetcookerOGRECOMMON_CDataObjectCook.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CDataObjectCook::CodecSetting = "dataCodec";
const char* const CDataObjectCook::DefaultCodec = "json";

/*-------------------------------------------------------------------------*/

CDataObjectCook::CDataObjectCook( const ASSETCONVERTER::CAssetScene& scene          ,
                                  OGRECOMMON::COutputNames& names                               ,
                                  const ASSETCONVERTER::CCookSettings& settings     ,
                                  const CORE::CString& assetPath                    ,
                                  ASSETCONVERTER::CConversionReport& report         ,
                                  CDataObjectCookStepRegistry& steps                ,
                                  const CORE::CString& sourceName                )
    : m_scene( scene )
    , m_names( names )
    , m_settings( settings )
    , m_assetPath( assetPath )
    , m_report( report )
    , m_steps( steps )
    , m_sourceName( sourceName )
    , m_objects( scene.m_dataObjects )
    , m_files()
    , m_stepCooked( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDataObjectCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    if ( !m_objects.empty() )
        return;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadDataObjects( sidecar, m_objects ) )
        m_report.AddWarning( m_sourceName, m_names.GetAssetStem(), "a data object of the sidecar cannot be read" );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CDataObjectCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

UInt32
CDataObjectCook::GetStepCookedCount( void ) const
{GUCEF_TRACE;

    return m_stepCooked;
}

/*-------------------------------------------------------------------------*/

bool
CDataObjectCook::Cook( CDataObjectCookContext::TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    m_stepCooked = 0;
    for ( size_t o=m_objects.size(); o>0; --o )
        if ( ASSETCONVERTER::CAssetDataObject::IsEditorOnlyKind( m_objects[ o-1 ].m_kind ) )
            m_objects.erase( m_objects.begin() + ( o-1 ) );
    if ( m_objects.empty() )
        return true;

    CORE::CString codec = m_settings.m_settings.GetAttributeValueOrChildValueByName( CodecSetting ).AsString( DefaultCodec );
    codec = codec.Lowercase();
    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + codec ) )
    {
        m_report.AddError( m_sourceName, m_names.GetAssetStem(), "the data node codec \"" + codec + "\" of the setting " + CodecSetting + " is not registered: " +
                           CORE::UInt32ToString( (UInt32) m_objects.size() ) + " data object(s) not written" );
        return false;
    }

    CDataObjectCookContext cookContext( m_names, m_steps, m_settings.m_resourcePath, m_assetPath, codec, m_report, addFile, context, m_sourceName );

    // the names of the files first: objects of the asset refer to each other
    CORE::CString::StringVector fileNames;
    for ( size_t o=0; o<m_objects.size(); ++o )
    {
        const CIDataObjectCookStep* step = m_steps.Find( m_objects[ o ].m_kind );
        const CORE::CString extension = GUCEF_NULL == step ? ASSETCONVERTER::CAssetDataObject::FileExtension : step->GetFileExtension();
        fileNames.push_back( cookContext.MakeFileName( m_objects[ o ].m_name, extension ) );
        cookContext.SetObjectFile( m_objects[ o ].m_name, fileNames.back() );
    }

    bool ok = true;
    CORE::CString::StringVector unresolved;
    for ( size_t o=0; o<m_objects.size(); ++o )
    {
        ASSETCONVERTER::CAssetDataObject object( m_objects[ o ] );
        CORE::CString::StringVector references;
        cookContext.ResolveReferences( object.m_payload, references, unresolved );

        CIDataObjectCookStep* step = m_steps.Find( object.m_kind );
        bool written = false;
        if ( GUCEF_NULL != step )
        {
            written = step->Cook( object, fileNames[ o ], references, cookContext );
            if ( written )
                ++m_stepCooked;
            else
                m_report.AddError( m_sourceName, object.m_name, "the cook step of the data object kind \"" + object.m_kind + "\" failed" );
        }
        else
        {
            CORE::CDataNode document;
            object.BuildDocument( document );
            written = cookContext.WriteDocument( fileNames[ o ], document, references );
            if ( !written )
                m_report.AddError( m_sourceName, object.m_name, "the data object cannot be written" );
        }
        if ( !written )
            ok = false;
    }

    for ( size_t u=0; u<unresolved.size(); ++u )
        m_report.AddInfo( m_sourceName, m_names.GetAssetStem(), "the cooked name of the reference " + unresolved[ u ] + " of a data object cannot be derived: the reference has no \"cooked\"" );

    m_files = cookContext.GetFiles();
    m_report.AddInfo( m_sourceName, m_names.GetAssetStem(), CORE::UInt32ToString( (UInt32) m_objects.size() ) + " data object(s), " + CORE::UInt32ToString( m_stepCooked ) +
                      " by a cook step of their kind, codec " + codec );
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
