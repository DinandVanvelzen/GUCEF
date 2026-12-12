/*
 *  AssetConverterLib: a subsurface scattering profile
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

#include "AssetConverterLib_CAssetSubsurfaceProfile.h"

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

CAssetSubsurfaceProfile::CAssetSubsurfaceProfile( void )
    : name()
    , source()
    , model( "burley" )
    , ior( 1.4f )
    , roughness0( 0.75f )
    , roughness1( 1.3f )
    , lobeMix( 0.85f )
    , extinctionScale( 1.0f )
    , normalScale( 1.0f )
    , scatteringDistribution( 0.0f )
    , transmissionMode( "regular" )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        surfaceAlbedo[ i ] = 1.0f;
        meanFreePath[ i ] = 0.001f;
        tint[ i ] = 1.0f;
        transmissionTint[ i ] = 1.0f;
        boundaryColorBleed[ i ] = 1.0f;
    }
    thicknessRemap[ 0 ] = 0.0f;
    thicknessRemap[ 1 ] = 0.005f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubsurfaceProfile::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( "burley" != model )
    {
        problem = "the model '" + model + "' is not known";
        return false;
    }
    if ( "regular" != transmissionMode && "thin" != transmissionMode )
    {
        problem = "the transmission mode '" + transmissionMode + "' is not known";
        return false;
    }
    for ( UInt32 i=0; i<3; ++i )
        if ( !( meanFreePath[ i ] >= 0.0f ) )
        {
            problem = "the mean free path is negative";
            return false;
        }
    if ( !( thicknessRemap[ 0 ] >= 0.0f ) || !( thicknessRemap[ 1 ] >= thicknessRemap[ 0 ] ) )
    {
        problem = "the thickness range is not ordered or negative";
        return false;
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubsurfaceProfile::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "format", "gupsss" );
    node.SetAttribute( "version", (UInt32) 1 );
    node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    node.SetAttribute( "model", model );
    C::WriteFloatList( node, "surfaceAlbedo", surfaceAlbedo, 3 );
    C::WriteFloatList( node, "meanFreePath", meanFreePath, 3 );
    C::WriteFloatList( node, "tint", tint, 3 );
    C::WriteFloatList( node, "transmissionTint", transmissionTint, 3 );
    C::WriteFloatList( node, "thicknessRemap", thicknessRemap, 2 );
    node.SetAttribute( "ior", ior );
    node.SetAttribute( "roughness0", roughness0 );
    node.SetAttribute( "roughness1", roughness1 );
    node.SetAttribute( "lobeMix", lobeMix );
    node.SetAttribute( "extinctionScale", extinctionScale );
    node.SetAttribute( "normalScale", normalScale );
    node.SetAttribute( "scatteringDistribution", scatteringDistribution );
    C::WriteFloatList( node, "boundaryColorBleed", boundaryColorBleed, 3 );
    node.SetAttribute( "transmissionMode", transmissionMode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubsurfaceProfile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetSubsurfaceProfile d;
    typedef CAssetValueCodec C;
    *this = d;
    name = C::ReadString( node, "name", d.name );
    source = C::ReadString( node, "source", d.source );
    model = C::ReadString( node, "model", d.model );
    C::ReadFloats( node, "surfaceAlbedo", surfaceAlbedo, d.surfaceAlbedo, 3 );
    C::ReadFloats( node, "meanFreePath", meanFreePath, d.meanFreePath, 3 );
    C::ReadFloats( node, "tint", tint, d.tint, 3 );
    C::ReadFloats( node, "transmissionTint", transmissionTint, d.transmissionTint, 3 );
    C::ReadFloats( node, "thicknessRemap", thicknessRemap, d.thicknessRemap, 2 );
    ior = C::ReadFloat( node, "ior", d.ior );
    roughness0 = C::ReadFloat( node, "roughness0", d.roughness0 );
    roughness1 = C::ReadFloat( node, "roughness1", d.roughness1 );
    lobeMix = C::ReadFloat( node, "lobeMix", d.lobeMix );
    extinctionScale = C::ReadFloat( node, "extinctionScale", d.extinctionScale );
    normalScale = C::ReadFloat( node, "normalScale", d.normalScale );
    scatteringDistribution = C::ReadFloat( node, "scatteringDistribution", d.scatteringDistribution );
    C::ReadFloats( node, "boundaryColorBleed", boundaryColorBleed, d.boundaryColorBleed, 3 );
    transmissionMode = C::ReadString( node, "transmissionMode", d.transmissionMode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubsurfaceProfile::HasSameValues( const CAssetSubsurfaceProfile& other ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        if ( surfaceAlbedo[ i ] != other.surfaceAlbedo[ i ] || meanFreePath[ i ] != other.meanFreePath[ i ] || tint[ i ] != other.tint[ i ] ||
             transmissionTint[ i ] != other.transmissionTint[ i ] || boundaryColorBleed[ i ] != other.boundaryColorBleed[ i ] )
            return false;
    return model == other.model && transmissionMode == other.transmissionMode && thicknessRemap[ 0 ] == other.thicknessRemap[ 0 ] &&
           thicknessRemap[ 1 ] == other.thicknessRemap[ 1 ] && ior == other.ior && roughness0 == other.roughness0 && roughness1 == other.roughness1 &&
           lobeMix == other.lobeMix && extinctionScale == other.extinctionScale && normalScale == other.normalScale &&
           scatteringDistribution == other.scatteringDistribution;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
