/*
 *  assetpluginBLEND: Reading of the light and camera objects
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "assetpluginBLEND_CBlendLightCameraReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** Light.type */
static const Int64 LightPoint = 0;
static const Int64 LightSun = 1;
static const Int64 LightSpot = 2;
static const Int64 LightArea = 4;

/** Light.area_shape: the shapes with two sizes */
static const Int64 AreaRectangle = 1;
static const Int64 AreaEllipse = 3;

/** Camera.type */
static const Int64 CameraPerspective = 0;
static const Int64 CameraOrthographic = 1;

/** Camera.sensor_fit */
static const Int64 SensorFitVertical = 2;

static const Float32 WattsToLumens = 683.0f;
static const Float32 Pi = 3.14159265358979f;

}

/*-------------------------------------------------------------------------*/

CBlendLightCameraReader::CBlendLightCameraReader( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, Float32 aspect )
    : m_scene( scene )
    , m_report( report )
    , m_aspect( aspect > 0.0f ? aspect : 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CBlendLightCameraReader::GetAspect( const CBlendStructView& blendScene )
{GUCEF_TRACE;

    const Float64 width = blendScene.GetFloat( "r.xsch", 0.0 );
    const Float64 height = blendScene.GetFloat( "r.ysch", 0.0 );
    return width > 0.0 && height > 0.0 ? (Float32) ( width / height ) : 1.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendLightCameraReader::AddAimedNode( const CORE::CString& name, UInt32 node )
{GUCEF_TRACE;

    // -Z forward and +Y up of Blender to +Y forward and +Z up: a rotation of -90 degrees about X
    const UInt32 child = m_scene.AddNode( name, (Int32) node );
    const Float32 half = 0.70710678118654752f;
    m_scene.m_nodes[ child ].transform.rotation = MATH::TFloat32Quaternion::FromXYZW( -half, 0.0f, 0.0f, half );
    return child;
}

/*-------------------------------------------------------------------------*/

bool
CBlendLightCameraReader::AddLight( const CBlendStructView& data, UInt32 node, const CORE::CString& objectName )
{GUCEF_TRACE;

    if ( !data.IsValid() )
        return false;
    ASSETCONVERTER::CAssetLight light;
    light.name = data.GetIdName();
    const Int64 type = data.GetInt( "type" );
    const Float32 energy = (Float32) ( data.Has( "energy" ) ? data.GetFloat( "energy" ) : data.GetFloat( "energy_new" ) );
    light.colour[ 0 ] = (Float32) data.GetFloat( "r", 1.0 );
    light.colour[ 1 ] = (Float32) data.GetFloat( "g", 1.0 );
    light.colour[ 2 ] = (Float32) data.GetFloat( "b", 1.0 );
    if ( LightSun == type )
    {
        light.type = ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL;
        light.intensity = energy;
    }
    else
    {
        light.intensity = energy * WattsToLumens / ( 4.0f * Pi );
        light.sourceRadius = (Float32) data.GetFloat( "radius" );
        if ( LightSpot == type )
        {
            light.type = ASSETCONVERTER::LIGHTTYPE_SPOT;
            light.outerConeAngle = (Float32) data.GetFloat( "spotsize", Pi / 4.0f ) * 0.5f;
            light.innerConeAngle = light.outerConeAngle * ( 1.0f - (Float32) data.GetFloat( "spotblend" ) );
        }
        else
        if ( LightArea == type )
        {
            light.type = ASSETCONVERTER::LIGHTTYPE_RECT;
            const Int64 shape = data.GetInt( "area_shape" );
            light.sourceWidth = (Float32) data.GetFloat( "area_size" );
            light.sourceHeight = AreaRectangle == shape || AreaEllipse == shape ? (Float32) data.GetFloat( "area_sizey" ) : light.sourceWidth;
            light.sourceRadius = 0.0f;
            if ( 0 != shape && AreaRectangle != shape )
                m_report.AddApproximation( SourceName, objectName, "the area light is not a square or a rectangle: it is exported as a rectangle" );
        }
        else
        {
            light.type = ASSETCONVERTER::LIGHTTYPE_POINT;
            if ( LightPoint != type )
                m_report.AddWarning( SourceName, objectName, "the light has a type that is not known: it is exported as a point light" );
        }
    }

    m_scene.m_lights.push_back( light );
    const UInt32 child = AddAimedNode( objectName + "_light", node );
    m_scene.m_nodes[ child ].light = (Int32) m_scene.m_lights.size() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendLightCameraReader::AddCamera( const CBlendStructView& data, UInt32 node, const CORE::CString& objectName )
{GUCEF_TRACE;

    if ( !data.IsValid() )
        return false;
    ASSETCONVERTER::CAssetCamera camera;
    camera.name = data.GetIdName();
    const Int64 type = data.GetInt( "type" );
    const Float32 lens = (Float32) data.GetFloat( "lens", 50.0 );
    const Float32 sensorX = (Float32) data.GetFloat( "sensor_x", 36.0 );
    const Float32 sensorY = (Float32) data.GetFloat( "sensor_y", 24.0 );
    camera.nearClip = (Float32) data.GetFloat( "clipsta", 0.1 );
    camera.farClip = (Float32) data.GetFloat( "clipend", 1000.0 );
    camera.aspectRatio = m_aspect;
    camera.constrainAspectRatio = true;
    if ( CameraOrthographic == type )
    {
        camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC;
        const Float32 scale = (Float32) data.GetFloat( "ortho_scale", 6.0 );
        camera.orthoWidth = m_aspect >= 1.0f ? scale : scale * m_aspect;
    }
    else
    {
        if ( CameraPerspective != type )
            m_report.AddApproximation( SourceName, objectName, "the camera is a panoramic camera: it is exported as a perspective camera" );
        camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE;
        camera.focalLength = lens;
        camera.sensorWidth = sensorX;
        camera.sensorHeight = sensorY;
        // the sensor fit tells which dimension of the image the sensor width (or height) spans; automatic: the larger one
        const Int64 fit = data.GetInt( "sensor_fit" );
        if ( SensorFitVertical == fit )
            camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetHorizontalFovFromVertical( ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( lens, sensorY ), m_aspect );
        else
        if ( 0 == fit && m_aspect < 1.0f )
            camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetHorizontalFovFromVertical( ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( lens, sensorX ), m_aspect );
        else
            camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( lens, sensorX );
    }
    if ( 0.0f != (Float32) data.GetFloat( "shiftx" ) || 0.0f != (Float32) data.GetFloat( "shifty" ) )
    {
        m_report.AddApproximation( SourceName, objectName, "the camera has a lens shift: the shift is kept in the extras" );
        CORE::CDataNode* shift = camera.extras.AddChild( "lensShift", GUCEF_DATATYPE_OBJECT );
        shift->SetAttribute( "x", (Float32) data.GetFloat( "shiftx" ) );
        shift->SetAttribute( "y", (Float32) data.GetFloat( "shifty" ) );
    }

    m_scene.m_cameras.push_back( camera );
    const UInt32 child = AddAimedNode( objectName + "_camera", node );
    m_scene.m_nodes[ child ].camera = (Int32) m_scene.m_cameras.size() - 1;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
