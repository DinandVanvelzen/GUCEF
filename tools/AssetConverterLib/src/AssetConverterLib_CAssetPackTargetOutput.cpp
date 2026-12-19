/*
 *  AssetConverterLib: the output folder and resource path of one cook target of a pack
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

#include "AssetConverterLib_CAssetPackTargetOutput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetPackTargetOutput::CAssetPackTargetOutput( void )
    : target()
    , output()
    , outputResourcePath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetPackTargetOutput::CAssetPackTargetOutput( const CORE::CString& targetName, const CORE::CString& outputFolder, const CORE::CString& resourcePath )
    : target( targetName )
    , output( outputFolder )
    , outputResourcePath( resourcePath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetPackTargetOutput::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "target", target );
    node.SetAttribute( "output", output );
    if ( !outputResourcePath.IsNULLOrEmpty() )
        node.SetAttribute( "outputResourcePath", outputResourcePath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackTargetOutput::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetPackTargetOutput parsed;
    parsed.target = node.GetAttributeValueOrChildValueByName( "target" ).AsString( CORE::CString::Empty, true );
    parsed.output = node.GetAttributeValueOrChildValueByName( "output" ).AsString( CORE::CString::Empty, true );
    parsed.outputResourcePath = node.GetAttributeValueOrChildValueByName( "outputResourcePath" ).AsString( CORE::CString::Empty, true );
    if ( parsed.target.IsNULLOrEmpty() || parsed.output.IsNULLOrEmpty() )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
