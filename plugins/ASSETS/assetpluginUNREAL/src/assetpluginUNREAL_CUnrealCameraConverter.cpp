/*
 *  assetpluginUNREAL: Converts camera components to cameras of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#include "assetpluginUNREAL_CUnrealCameraConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CUnrealCameraConverter::DefaultNearClip = 10.0f;

/*-------------------------------------------------------------------------*/

bool
CUnrealCameraConverter::IsCameraComponentClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "CameraComponent" == className || "CineCameraComponent" == className;
}

/*-------------------------------------------------------------------------*/

void
CUnrealCameraConverter::GetDefaultFilmback( bool isUe5, Int32 ue4Version, Float64& width, Float64& height )
{GUCEF_TRACE;

    if ( isUe5 || ue4Version >= 518 )
    {
        width = 23.76;      // read from the stored horizontal field of view of cine cameras of packages from 518 on
        height = 13.365;
    }
    else
    if ( ue4Version >= 517 )
    {
        width = 36.0;       // 16:9 DSLR, read the same way from packages of version 517
        height = 20.25;
    }
    else
    {
        width = 24.89;      // Super 35 of the releases before; no package of that age was available to check it
        height = 18.67;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealCameraConverter::AddCamera( const CUnrealObjectProperties& component, const CORE::CString& className, bool isUe5, Int32 ue4Version, UInt32 componentNode, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    static const Float64 degreesToRadians = 0.017453292519943295;

    const bool cine = "CineCameraComponent" == className;
    ASSETCONVERTER::CAssetCamera camera;
    camera.name = scene.m_nodes[ componentNode ].name + ".camera";
    camera.projection = component.GetString( "ProjectionMode", "Perspective" ).HasSubstr( "Orthographic" ) >= 0 ? ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC : ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE;
    camera.nearClip = DefaultNearClip;
    camera.farClip = 0.0f;
    camera.orthoWidth = (Float32) component.GetDouble( "OrthoWidth", 512.0 );
    camera.aspectRatio = (Float32) component.GetDouble( "AspectRatio", 1.777778 );
    camera.constrainAspectRatio = component.GetBool( "bConstrainAspectRatio", cine );

    if ( cine )
    {
        camera.focalLength = (Float32) component.GetDouble( "CurrentFocalLength", 35.0 );
        // the film back that the package does not store is the default of the engine release; the horizontal field of view that the
        // component stores with its focal length states the sensor width of that default
        Float64 defaultWidth = 0.0, defaultHeight = 0.0;
        GetDefaultFilmback( isUe5, ue4Version, defaultWidth, defaultHeight );
        const Float64 storedFov = component.GetDouble( "CurrentHorizontalFOV", 0.0 );
        if ( !component.Has( "Filmback/SensorWidth" ) && component.Has( "CurrentFocalLength" ) && storedFov > 1.0 && storedFov < 179.0 )
        {
            const Float64 statedWidth = 2.0 * camera.focalLength * tan( 0.5 * storedFov * degreesToRadians );
            defaultHeight = component.Has( "AspectRatio" ) && camera.aspectRatio > 0.0f ? statedWidth / camera.aspectRatio : defaultHeight * statedWidth / defaultWidth;
            defaultWidth = statedWidth;
        }
        camera.sensorWidth = (Float32) component.GetDouble( "Filmback/SensorWidth", defaultWidth );
        camera.sensorHeight = (Float32) component.GetDouble( "Filmback/SensorHeight", defaultHeight );
        camera.aperture = (Float32) component.GetDouble( "CurrentAperture", 2.8 );
        const CORE::CString focusMethod = component.GetString( "FocusSettings/FocusMethod", "Manual" );
        if ( focusMethod.HasSubstr( "Manual" ) >= 0 )
            camera.focusDistance = (Float32) component.GetDouble( "FocusSettings/ManualFocusDistance", 100000.0 );
        camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( camera.focalLength, camera.sensorWidth );
        if ( camera.horizontalFov <= 0.0f )
            camera.horizontalFov = (Float32) ( component.GetDouble( "FieldOfView", 90.0 ) * degreesToRadians );
        if ( !component.Has( "AspectRatio" ) && camera.sensorHeight > 0.0f )
            camera.aspectRatio = camera.sensorWidth / camera.sensorHeight;
    }
    else
        camera.horizontalFov = (Float32) ( component.GetDouble( "FieldOfView", 90.0 ) * degreesToRadians );

    scene.m_cameras.push_back( camera );
    const Int32 cameraIndex = (Int32) scene.m_cameras.size() - 1;

    const UInt32 cameraNode = scene.AddNode( camera.name, (Int32) componentNode );
    const Float64 half = 0.70710678118654752440;
    const Float64 noTranslation[ 3 ] = { 0.0, 0.0, 0.0 };
    const Float64 noScale[ 3 ] = { 1.0, 1.0, 1.0 };
    const Float64 quarterTurn[ 4 ] = { 0.0, 0.0, half, half };
    CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ cameraNode ], noTranslation, quarterTurn, noScale );
    scene.m_nodes[ cameraNode ].camera = cameraIndex;
    scene.m_nodes[ cameraNode ].extras.SetAttribute( "unrealClass", CORE::CVariant( className ) );
    return cameraNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
