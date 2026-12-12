/*
 *  a level of detail of a groom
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetGroomLod.h"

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

const char* const CAssetGroomLod::GeometryStrands = "strands";
const char* const CAssetGroomLod::GeometryCards = "cards";
const char* const CAssetGroomLod::GeometryMeshes = "meshes";

/*-------------------------------------------------------------------------*/

CAssetGroomLod::CAssetGroomLod( void )
    : screenSize( 1.0f )
    , curveDecimation( 1.0f )
    , vertexDecimation( 1.0f )
    , angularThreshold( 0.0f )
    , thicknessScale( 1.0f )
    , visible( true )
    , geometryType( GeometryStrands )
    , groupMeshes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomLod::IsKnownGeometryType( void ) const
{GUCEF_TRACE;

    return geometryType == GeometryStrands || geometryType == GeometryCards || geometryType == GeometryMeshes;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomLod::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const CAssetGroomLod d;
    typedef CAssetValueCodec C;
    C::WriteFloat( node, "screenSize", screenSize, d.screenSize );
    C::WriteFloat( node, "curveDecimation", curveDecimation, d.curveDecimation );
    C::WriteFloat( node, "vertexDecimation", vertexDecimation, d.vertexDecimation );
    C::WriteFloat( node, "angularThreshold", angularThreshold, d.angularThreshold );
    C::WriteFloat( node, "thicknessScale", thicknessScale, d.thicknessScale );
    C::WriteBool( node, "visible", visible, d.visible );
    node.SetAttribute( "geometryType", geometryType );
    C::WriteInt32s( node, "groupMeshes", groupMeshes );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomLod::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetGroomLod d;
    typedef CAssetValueCodec C;
    screenSize = C::ReadFloat( node, "screenSize", d.screenSize );
    curveDecimation = C::ReadFloat( node, "curveDecimation", d.curveDecimation );
    vertexDecimation = C::ReadFloat( node, "vertexDecimation", d.vertexDecimation );
    angularThreshold = C::ReadFloat( node, "angularThreshold", d.angularThreshold );
    thicknessScale = C::ReadFloat( node, "thicknessScale", d.thicknessScale );
    visible = C::ReadBool( node, "visible", d.visible );
    geometryType = C::ReadString( node, "geometryType", d.geometryType );
    C::ReadInt32s( node, "groupMeshes", groupMeshes );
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
