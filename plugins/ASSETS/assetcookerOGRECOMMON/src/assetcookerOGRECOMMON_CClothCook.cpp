/*
 *  assetcookerOGRECOMMON: Cooks the cloth of a scene of an asset of the intermediate into .gupcloth.<codec> files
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H
#include "assetcookerOGRECOMMON_CSceneNodeFinder.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#include "AssetConverterLib_CClothConverter.h"
#define ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#endif /* ASSETCONVERTERLIB_CCLOTHCONVERTER_H ? */

#include "assetcookerOGRECOMMON_CClothCook.h"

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

const char* const CClothCook::NodePropertyName = "gucefCloth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClothCook::CClothCook( const ASSETCONVERTER::CAssetScene& scene     ,
                        OGRECOMMON::COutputNames& names                          ,
                        ASSETCONVERTER::CConversionReport& report    ,
                        const CORE::CString& sourceName           )
    : m_scene( scene )
    , m_names( names )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_sidecar( GUCEF_NULL )
    , m_files()
    , m_codec( CDataObjectCook::DefaultCodec )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CClothCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;
    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CClothCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;
    m_codec = codec.Lowercase();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CClothCook::GetFiles( void ) const
{GUCEF_TRACE;
    return m_files;
}

/*-------------------------------------------------------------------------*/

bool
CClothCook::Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    if ( m_scene.m_cloths.empty() )
        return true;
    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting +
                           " is not registered: " + CORE::UInt32ToString( (UInt32) m_scene.m_cloths.size() ) + " cloth(s) not written" );
        return false;
    }

    // the facts of the sidecar with the arrays of the scene, else the cloths of the scene as they are
    ASSETCONVERTER::CAssetCloth::TClothVector cloths( m_scene.m_cloths );
    ASSETCONVERTER::CAssetCloth::TClothVector facts;
    if ( GUCEF_NULL != m_sidecar && ASSETCONVERTER::CConversionSidecar::ReadCloths( *m_sidecar, facts ) && facts.size() == cloths.size() )
        for ( size_t c=0; c<cloths.size(); ++c )
        {
            if ( facts[ c ].TakeArrays( cloths[ c ] ) )
                cloths[ c ] = facts[ c ];
            else
                m_report.AddWarning( m_sourceName, sceneStem, "cloth " + CORE::UInt32ToString( (UInt32) c ) + ": the sidecar and the scene hold other counts of weight maps: the cloth is cooked as the scene holds it" );
        }

    GUCEF::map< UInt32, UInt32 > perNode;
    bool ok = true;
    for ( size_t c=0; c<cloths.size(); ++c )
    {
        const ASSETCONVERTER::CAssetCloth& cloth = cloths[ c ];
        ANIMATION::CClothDefinition definition;
        if ( !ASSETCONVERTER::CClothConverter::ToDefinition( cloth, &m_scene, definition, m_report, m_sourceName ) )
            continue;
        const CORE::CString fileName = m_names.MakeFileName( cloth.name.IsNULLOrEmpty() ? "cloth" + CORE::UInt32ToString( (UInt32) c ) : cloth.name, CORE::CString( ASSETCONVERTER::CClothConverter::FileExtension ) + "." + m_codec, "cloth" );
        CORE::CDynamicBuffer bytes( 4096, true );
        if ( !ASSETCONVERTER::CClothConverter::ToFile( definition, bytes, m_report, m_sourceName, fileName ) )
        {
            ok = false;
            continue;
        }
        if ( GUCEF_NULL == addFile || !addFile( context, fileName, bytes, CORE::CString::StringVector() ) )
        {
            ok = false;
            continue;
        }
        m_files.push_back( fileName );

        const Int32 node = CSceneNodeFinder::FindNodeOfMesh( m_scene, cloth.mesh );
        if ( node < 0 )
        {
            m_report.AddWarning( m_sourceName, fileName, "no node of the scene shows the render mesh of the cloth: the node property " + CORE::CString( NodePropertyName ) + " is not set" );
            continue;
        }
        UInt32& seen = perNode[ (UInt32) node ];
        sceneSink.SetNodeProperty( (UInt32) node, "str", seen > 0 ? CORE::CString( NodePropertyName ) + "_" + CORE::UInt32ToString( seen + 1 ) : CORE::CString( NodePropertyName ), fileName );
        ++seen;
    }
    m_report.AddInfo( m_sourceName, sceneStem, "cloth written: " + CORE::UInt32ToString( (UInt32) m_files.size() ) + " file(s) of " + CORE::UInt32ToString( (UInt32) cloths.size() ) + " cloth(s)" );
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
