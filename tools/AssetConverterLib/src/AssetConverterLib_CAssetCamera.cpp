/*
 *  AssetConverterLib: A camera of a scene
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

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#include "AssetConverterLib_CAssetCamera.h"
#define ASSETCONVERTERLIB_CASSETCAMERA_H
#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */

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

CAssetCamera::CAssetCamera( void )
    : name()
    , projection( PROJECTION_PERSPECTIVE )
    , horizontalFov( 1.57079633f )
    , aspectRatio( 1.777778f )
    , constrainAspectRatio( false )
    , nearClip( 0.1f )
    , farClip( 0.0f )
    , orthoWidth( 1.0f )
    , focalLength( 0.0f )
    , sensorWidth( 0.0f )
    , sensorHeight( 0.0f )
    , aperture( 0.0f )
    , focusDistance( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CAssetCamera::GetVerticalFov( Float32 viewportAspect ) const
{GUCEF_TRACE;

    if ( viewportAspect <= 0.0f )
        return horizontalFov;
    return (Float32) ( 2.0 * MATH::CTNumericTraits< Float64 >::Atan( MATH::CTNumericTraits< Float64 >::Tan( (Float64) horizontalFov * 0.5 ) / (Float64) viewportAspect ) );
}

/*-------------------------------------------------------------------------*/

Float32
CAssetCamera::GetHorizontalFovFromVertical( Float32 verticalFov, Float32 aspect )
{GUCEF_TRACE;

    return (Float32) ( 2.0 * MATH::CTNumericTraits< Float64 >::Atan( MATH::CTNumericTraits< Float64 >::Tan( (Float64) verticalFov * 0.5 ) * (Float64) aspect ) );
}

/*-------------------------------------------------------------------------*/

Float32
CAssetCamera::GetFovFromFocalLength( Float32 focalLength, Float32 extent )
{GUCEF_TRACE;

    if ( focalLength <= 0.0f )
        return 0.0f;
    return (Float32) ( 2.0 * MATH::CTNumericTraits< Float64 >::Atan( (Float64) extent / ( 2.0 * (Float64) focalLength ) ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetCamera::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    nearClip *= scale;
    farClip *= scale;
    orthoWidth *= scale;
    focusDistance *= scale;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCamera::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "projection", CORE::CString( PROJECTION_ORTHOGRAPHIC == projection ? "orthographic" : "perspective" ) );
    node.SetAttribute( "horizontalFov", horizontalFov );
    node.SetAttribute( "aspectRatio", aspectRatio );
    node.SetAttribute( "constrainAspectRatio", constrainAspectRatio );
    node.SetAttribute( "nearClip", nearClip );
    node.SetAttribute( "farClip", farClip );
    node.SetAttribute( "orthoWidth", orthoWidth );
    if ( focalLength != 0.0f )
        node.SetAttribute( "focalLength", focalLength );
    if ( sensorWidth != 0.0f )
        node.SetAttribute( "sensorWidth", sensorWidth );
    if ( sensorHeight != 0.0f )
        node.SetAttribute( "sensorHeight", sensorHeight );
    if ( aperture != 0.0f )
        node.SetAttribute( "aperture", aperture );
    if ( focusDistance != 0.0f )
        node.SetAttribute( "focusDistance", focusDistance );
    if ( extras.GetAttCount() > 0 || extras.HasChildren() )
    {
        CORE::CDataNode* copy = node.AddChild( "extras", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL != copy )
            *copy = extras;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCamera::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetCamera defaults;
    name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    const CORE::CString projectionName = node.GetAttributeValueOrChildValueByName( "projection" ).AsString( "perspective" );
    if ( projectionName.Equals( "orthographic", false ) )
        projection = PROJECTION_ORTHOGRAPHIC;
    else
    if ( projectionName.Equals( "perspective", false ) )
        projection = PROJECTION_PERSPECTIVE;
    else
        return false;
    horizontalFov = node.GetAttributeValueOrChildValueByName( "horizontalFov" ).AsFloat32( defaults.horizontalFov );
    aspectRatio = node.GetAttributeValueOrChildValueByName( "aspectRatio" ).AsFloat32( defaults.aspectRatio );
    constrainAspectRatio = node.GetAttributeValueOrChildValueByName( "constrainAspectRatio" ).AsBool( defaults.constrainAspectRatio );
    nearClip = node.GetAttributeValueOrChildValueByName( "nearClip" ).AsFloat32( defaults.nearClip );
    farClip = node.GetAttributeValueOrChildValueByName( "farClip" ).AsFloat32( defaults.farClip );
    orthoWidth = node.GetAttributeValueOrChildValueByName( "orthoWidth" ).AsFloat32( defaults.orthoWidth );
    focalLength = node.GetAttributeValueOrChildValueByName( "focalLength" ).AsFloat32( 0.0f );
    sensorWidth = node.GetAttributeValueOrChildValueByName( "sensorWidth" ).AsFloat32( 0.0f );
    sensorHeight = node.GetAttributeValueOrChildValueByName( "sensorHeight" ).AsFloat32( 0.0f );
    aperture = node.GetAttributeValueOrChildValueByName( "aperture" ).AsFloat32( 0.0f );
    focusDistance = node.GetAttributeValueOrChildValueByName( "focusDistance" ).AsFloat32( 0.0f );
    const CORE::CDataNode* source = node.FindChild( "extras" );
    if ( GUCEF_NULL != source )
    {
        extras = *source;
        extras.SetName( "extras" );
    }
    else
    {
        extras.ClearAttributes();
        extras.DelSubTree();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
