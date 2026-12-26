/*
 *  assetcookerOGRECOMMON: Writes the wind sources of a scene as user data of their nodes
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "assetcookerOGRECOMMON_CWindSourceCook.h"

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

const char* const CWindSourceCook::UserDataName = "wind";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CWindSourceCook::Apply( const ASSETCONVERTER::CAssetScene& scene, CIScenePropertySink& sceneSink, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourceName )
{GUCEF_TRACE;

    const CORE::CDataNode* sources = scene.m_extras.FindChild( UserDataName );
    if ( GUCEF_NULL == sources )
        return 0;
    UInt32 written = 0;
    for ( const CORE::CDataNode* source = sources->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
    {
        const Int32 node = source->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 );
        if ( node < 0 || (size_t) node >= scene.m_nodes.size() )
        {
            report.AddWarning( sourceName, scene.m_name, "a wind source names a node that is not in the scene: the source is left out" );
            continue;
        }
        const CORE::CString value =
            ASSETCONVERTER::CCanonicalJson::FormatFloat32( source->GetAttributeValueOrChildValueByName( "strength" ).AsFloat32( 1.0f ) ) + " " +
            ASSETCONVERTER::CCanonicalJson::FormatFloat32( source->GetAttributeValueOrChildValueByName( "speed" ).AsFloat32( 1.0f ) ) + " " +
            ASSETCONVERTER::CCanonicalJson::FormatFloat32( source->GetAttributeValueOrChildValueByName( "minGust" ).AsFloat32( 0.0f ) ) + " " +
            ASSETCONVERTER::CCanonicalJson::FormatFloat32( source->GetAttributeValueOrChildValueByName( "maxGust" ).AsFloat32( 0.0f ) ) + " " +
            ASSETCONVERTER::CCanonicalJson::FormatFloat32( source->GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( 0.0f ) ) + " " +
            ( source->GetAttributeValueOrChildValueByName( "pointWind" ).AsBool( false ) ? "1" : "0" );
        sceneSink.SetNodeProperty( (UInt32) node, "str", UserDataName, value );
        ++written;
    }
    return written;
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
