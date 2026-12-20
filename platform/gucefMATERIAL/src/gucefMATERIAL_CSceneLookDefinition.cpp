/*
 *  gucefMATERIAL: the look of a scene as the cooker stores it (.guplook): exposure, tonemapping, fog, sky, clouds and volumes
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

#include <math.h>
#include <stdlib.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_GEOMETRY_SHAPES_H
#include "gucefGEOMETRY_shapes.h"
#define GUCEF_GEOMETRY_SHAPES_H
#endif /* GUCEF_GEOMETRY_SHAPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CSceneLookDefinition::FormatName = "guplook";
const UInt32 CSceneLookDefinition::FormatVersion;
const char* const CSceneLookDefinition::FileExtension = "guplook";

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::SFog::SFog( void )
    : mode( FOGMODE_NONE )
    , density( 0.0f )
    , start( 0.0f )
    , end( 0.0f )
    , height( 0.0f )
    , heightFalloff( 0.0f )
    , maxOpacity( 1.0f )
    , directionalExponent( 4.0f )
    , directionalStart( 100.0f )
    , secondDensity( 0.0f )
    , secondHeightFalloff( 0.0f )
    , secondHeightOffset( 0.0f )
    , cutoffDistance( 0.0f )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 0.5f;
    directionalInscattering[ 0 ] = directionalInscattering[ 1 ] = directionalInscattering[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::SCloudLayer::SCloudLayer( void )
    : kind( CLOUDS_NONE )
    , bottomAltitude( 5000.0f )
    , thickness( 10000.0f )
    , coverage( 0.5f )
    , density( 1.0f )
    , shapeScale( 1.0f )
    , erosion( 0.3f )
    , windSpeed( 0.0f )
    , opacity( 1.0f )
    , castsShadows( true )
{GUCEF_TRACE;

    windDirection[ 0 ] = 1.0f;
    windDirection[ 1 ] = 0.0f;
    albedo[ 0 ] = albedo[ 1 ] = albedo[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::SSky::SSky( void )
    : kind()
    , texture()
    , intensity( 1.0f )
    , groundSphereRadius( 6360000.0f )
    , atmosphereHeight( 60000.0f )
    , rayleighScaleHeight( 8000.0f )
    , mieScaleHeight( 1200.0f )
    , mieAnisotropy( 0.8f )
    , ozoneTipAltitude( 25000.0f )
    , ozoneWidth( 15000.0f )
    , multiScattering( 1.0f )
    , aerialPerspectiveScale( 1.0f )
    , aerialPerspectiveStart( 100.0f )
    , heightFogContribution( 1.0f )
    , groundSphereTopAtOrigin( true )
    , sunDiscAngle( 0.00934992f )
    , sunDiscLuminanceScale( 1.0f )
    , horizonFalloff( 3.0f )
    , coloursFromSun( false )
    , starsBrightness( 0.1f )
    , textureRotation( 0.0f )
    , textureIntensity( 1.0f )
    , sunElevation( 0.785398163f )
    , sunAzimuth( 0.0f )
    , clouds()
    , ambientFromSky( false )
    , lowerHemisphereBlack( false )
    , skyLightCubemap()
    , skyLightCubemapAngle( 0.0f )
    , skyLightIntensity( 1.0f )
    , skyLightRecaptureAngle( 0.0174532925f )
    , skyLightRecaptureInterval( 0.0f )
{GUCEF_TRACE;

    // the atmosphere of the Earth (Hillaire 2020), per metre
    rayleighScattering[ 0 ] = 5.8055e-6f; rayleighScattering[ 1 ] = 1.3558e-5f; rayleighScattering[ 2 ] = 3.31e-5f;
    mieScattering[ 0 ] = mieScattering[ 1 ] = mieScattering[ 2 ] = 3.996e-6f;
    mieAbsorption[ 0 ] = mieAbsorption[ 1 ] = mieAbsorption[ 2 ] = 4.44e-7f;
    ozoneAbsorption[ 0 ] = 6.5e-7f; ozoneAbsorption[ 1 ] = 1.881e-6f; ozoneAbsorption[ 2 ] = 8.5e-8f;
    groundAlbedo[ 0 ] = groundAlbedo[ 1 ] = groundAlbedo[ 2 ] = 0.402f;
    skyLuminanceFactor[ 0 ] = skyLuminanceFactor[ 1 ] = skyLuminanceFactor[ 2 ] = 1.0f;
    zenithColour[ 0 ] = 0.1f; zenithColour[ 1 ] = 0.3f; zenithColour[ 2 ] = 0.9f;
    horizonColour[ 0 ] = 0.5f; horizonColour[ 1 ] = 0.6f; horizonColour[ 2 ] = 0.7f;
    groundColour[ 0 ] = groundColour[ 1 ] = groundColour[ 2 ] = 0.2f;
    unityProcedural[ 0 ] = 0.04f; unityProcedural[ 1 ] = 5.0f; unityProcedural[ 2 ] = 1.0f;
    unityProcedural[ 3 ] = 1.3f; unityProcedural[ 4 ] = 2.0f; unityProcedural[ 5 ] = 0.0f;
    unitySkyTint[ 0 ] = unitySkyTint[ 1 ] = unitySkyTint[ 2 ] = 0.5f;
    unityGroundColour[ 0 ] = 0.369f; unityGroundColour[ 1 ] = 0.349f; unityGroundColour[ 2 ] = 0.341f;
    lowerHemisphereColour[ 0 ] = lowerHemisphereColour[ 1 ] = lowerHemisphereColour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::SAmbient::SAmbient( void )
    : hasAmbient( false )
    , fromSky( false )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::SVolume::SVolume( void )
    : node()
    , shape( SHAPE_BOX )
    , blendDistance( 0.0f )
    , falloff( FALLOFF_LINEAR )
    , priority( 0.0f )
    , weight( 1.0f )
    , look()
{GUCEF_TRACE;

    extents[ 0 ] = extents[ 1 ] = extents[ 2 ] = 1.0f;
    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    orientation[ 0 ] = orientation[ 1 ] = orientation[ 2 ] = 0.0f;
    orientation[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::CSceneLookDefinition( void )
    : CORE::CIDataNodeSerializable()
    , lightingUnits()
    , sunNode()
    , look()
    , fog()
    , sky()
    , ambient()
    , screenSpace()
    , volumetricFog()
    , indirectLighting( INDIRECTLIGHTING_AUTOMATIC )
    , volumes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::CSceneLookDefinition( const CSceneLookDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , lightingUnits( src.lightingUnits )
    , sunNode( src.sunNode )
    , look( src.look )
    , fog( src.fog )
    , sky( src.sky )
    , ambient( src.ambient )
    , screenSpace( src.screenSpace )
    , volumetricFog( src.volumetricFog )
    , indirectLighting( src.indirectLighting )
    , volumes( src.volumes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition::~CSceneLookDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneLookDefinition&
CSceneLookDefinition::operator=( const CSceneLookDefinition& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        lightingUnits = src.lightingUnits;
        sunNode = src.sunNode;
        look = src.look;
        fog = src.fog;
        sky = src.sky;
        ambient = src.ambient;
        screenSpace = src.screenSpace;
        volumetricFog = src.volumetricFog;
        indirectLighting = src.indirectLighting;
        volumes = src.volumes;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::IsPhysical( void ) const
{GUCEF_TRACE;

    return "physical" == lightingUnits;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::IsEmpty( void ) const
{GUCEF_TRACE;

    return lightingUnits.IsNULLOrEmpty() && sunNode.IsNULLOrEmpty() && look.IsEmpty() && FOGMODE_NONE == fog.mode &&
           sky.kind.IsNULLOrEmpty() && !ambient.hasAmbient && !ambient.fromSky && screenSpace.IsEmpty() && volumetricFog.IsEmpty() &&
           INDIRECTLIGHTING_AUTOMATIC == indirectLighting && volumes.empty();
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const FogModeNames[] = { "none", "exp", "exp2", "linear" };
const char* const IndirectLightingNames[] = { "automatic", "baked", "voxel", "field", "none" };
const char* const CloudKindNames[] = { "none", "volumetric", "layer2d" };
const char* const VolumeShapeNames[] = { "box", "sphere" };
const char* const VolumeFalloffNames[] = { "linear", "quadratic", "quadraticHalvedDistance" };
const char* const SkyKinds[] = { "", "atmosphere", "cubemap", "sphere", "gradient", "equirect", "unityProcedural", "mesh" };

inline bool
IsFinite( Float32 value )
{
    return value == value && value - value == 0.0f;
}

bool
AreFinite( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( !IsFinite( values[ i ] ) )
            return false;
    return true;
}

bool
IsKnownSkyKind( const CORE::CString& kind )
{GUCEF_TRACE;

    if ( kind.IsNULLOrEmpty() )
        return true;
    for ( UInt32 i=1; i<(UInt32) ( sizeof( SkyKinds ) / sizeof( SkyKinds[ 0 ] ) ); ++i )
        if ( kind == SkyKinds[ i ] )
            return true;
    return false;
}

bool
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( GUCEF_NULL == array->AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    return true;
}

/** Reads 'count' values from the children of an array node or from a text with blanks, commas or semicolons between the values; values that are not there keep what 'values' holds */
void
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL != array && array->HasChildren() )
    {
        UInt32 index = 0;
        for ( const CORE::CDataNode* child = array->GetFirstChild(); GUCEF_NULL != child && index < count; child = child->GetNext(), ++index )
            values[ index ] = child->GetValue().AsFloat32( values[ index ] );
        return;
    }

    const CORE::CString text = node.GetAttributeValueOrChildValueByName( name ).AsString();
    const char* cursor = text.C_String();
    if ( GUCEF_NULL == cursor )
        return;
    UInt32 index = 0;
    while ( '\0' != *cursor && index < count )
    {
        while ( ' ' == *cursor || ',' == *cursor || ';' == *cursor || '\t' == *cursor )
            ++cursor;
        if ( '\0' == *cursor )
            break;
        char* end = GUCEF_NULL;
        const double parsed = ::strtod( cursor, &end );
        if ( end == cursor )
            break;
        values[ index++ ] = (Float32) parsed;
        cursor = end;
    }
}

UInt32
ReadEnum( const CORE::CDataNode& node, const char* name, const char* const* names, UInt32 count, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& variant = node.GetAttributeValueOrChildValueByName( name );
    const CORE::CString text = variant.AsString();
    if ( text.IsNULLOrEmpty() )
        return defaultValue;
    for ( UInt32 i=0; i<count; ++i )
        if ( text.Equals( names[ i ], false ) )
            return i;
    const UInt32 number = variant.AsUInt32( count );
    return number < count ? number : defaultValue;
}

bool
SetString( CORE::CDataNode& node, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    return node.SetAttribute( name, CORE::CVariant( value ) );
}

/** The distance from a point to the outside of a volume; zero inside */
Float64
DistanceToVolume( const CSceneLookDefinition::SVolume& volume, const Float32 cameraPosition[ 3 ] )
{GUCEF_TRACE;

    // the point in the frame of the volume: the inverse of its position and orientation
    const MATH::TFloat64Quaternion orientation = MATH::TFloat64Quaternion::FromXYZW( volume.orientation[ 0 ], volume.orientation[ 1 ], volume.orientation[ 2 ], volume.orientation[ 3 ] ).Normalized();
    const MATH::TFloat64Vector3D offset( (Float64) cameraPosition[ 0 ] - volume.position[ 0 ], (Float64) cameraPosition[ 1 ] - volume.position[ 1 ], (Float64) cameraPosition[ 2 ] - volume.position[ 2 ] );
    const MATH::TFloat64Vector3D local = orientation.Conjugate().Rotate( offset );

    if ( CSceneLookDefinition::SVolume::SHAPE_SPHERE == volume.shape )
    {
        const Float64 radius = (Float64) volume.extents[ 0 ] * 0.5;
        const Float64 distance = local.GetLength() - radius;
        return distance > 0.0 ? distance : 0.0;
    }
    const MATH::TFloat64Vector3D halfExtents( (Float64) volume.extents[ 0 ] * 0.5, (Float64) volume.extents[ 1 ] * 0.5, (Float64) volume.extents[ 2 ] * 0.5 );
    const GEOMETRY::TFloat64AxisAlignedBox3D bounds( MATH::TFloat64Point3D( -halfExtents.x, -halfExtents.y, -halfExtents.z ), MATH::TFloat64Point3D( halfExtents.x, halfExtents.y, halfExtents.z ) );
    return bounds.GetDistance( MATH::TFloat64Point3D( local.x, local.y, local.z ) );
}

/**
 *  The factor in [0, 1] that a volume weighs with at a distance 'distance' outside its bounds (zero: inside), 0 when it
 *  has no influence there. The rules are those of the engines: Unreal has no falloff for a blend radius below 1 cm
 *  (0.01 m), Unity none for a blend distance of 0.
 */
Float64
VolumeFalloffFactor( CSceneLookDefinition::SVolume::EFalloff falloff, Float64 distance, Float64 blendDistance )
{GUCEF_TRACE;

    switch ( falloff )
    {
        case CSceneLookDefinition::SVolume::FALLOFF_QUADRATIC:
        case CSceneLookDefinition::SVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE:
        {
            const Float64 effective = CSceneLookDefinition::SVolume::FALLOFF_QUADRATIC == falloff ? distance : distance * 0.5;
            const Float64 distanceSqr = effective * effective;
            const Float64 blendSqr = blendDistance * blendDistance;
            if ( distanceSqr > blendSqr )
                return 0.0;
            return blendSqr > 0.0 ? 1.0 - distanceSqr / blendSqr : 1.0;
        }
        case CSceneLookDefinition::SVolume::FALLOFF_LINEAR:
        default:
        {
            if ( distance > blendDistance )
                return 0.0;
            return blendDistance >= 0.01 ? 1.0 - distance / blendDistance : 1.0;
        }
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !lightingUnits.IsNULLOrEmpty() && lightingUnits != "relative" && lightingUnits != "physical" )
    {
        problem = "the lighting units are \"" + lightingUnits + "\", which is neither \"physical\" nor \"relative\"";
        return false;
    }
    if ( !look.Validate( problem ) )
    {
        problem = "look: " + problem;
        return false;
    }

    if ( (UInt32) indirectLighting > (UInt32) INDIRECTLIGHTING_NONE )
    {
        problem = "the kind of the indirect lighting is unknown";
        return false;
    }

    // fog
    if ( (UInt32) fog.mode > (UInt32) FOGMODE_LINEAR )
    {
        problem = "the fog mode is unknown";
        return false;
    }
    const Float32 fogScalars[] = { fog.density, fog.start, fog.end, fog.height, fog.heightFalloff, fog.maxOpacity, fog.directionalExponent,
                                   fog.directionalStart, fog.secondDensity, fog.secondHeightFalloff, fog.secondHeightOffset, fog.cutoffDistance };
    if ( !AreFinite( fogScalars, (UInt32) ( sizeof( fogScalars ) / sizeof( fogScalars[ 0 ] ) ) ) || !AreFinite( fog.colour, 3 ) || !AreFinite( fog.directionalInscattering, 3 ) )
    {
        problem = "a fog value is not a finite number";
        return false;
    }
    if ( fog.density < 0.0f || fog.secondDensity < 0.0f || fog.start < 0.0f || fog.cutoffDistance < 0.0f )
    {
        problem = "the fog densities, the fog start and the fog cutoff distance cannot be negative";
        return false;
    }
    if ( fog.maxOpacity < 0.0f || fog.maxOpacity > 1.0f )
    {
        problem = "the fog maximum opacity must be between 0 and 1";
        return false;
    }

    // sky
    if ( !IsKnownSkyKind( sky.kind ) )
    {
        problem = "the sky kind \"" + sky.kind + "\" is unknown";
        return false;
    }
    if ( !( sky.groundSphereRadius > 0.0f ) || !( sky.atmosphereHeight > 0.0f ) || !( sky.rayleighScaleHeight > 0.0f ) || !( sky.mieScaleHeight > 0.0f ) || !( sky.ozoneWidth > 0.0f ) )
    {
        problem = "the ground sphere radius, the atmosphere height, the scale heights and the ozone width must be positive";
        return false;
    }
    const Float32 skyScalars[] = { sky.intensity, sky.groundSphereRadius, sky.atmosphereHeight, sky.rayleighScaleHeight, sky.mieScaleHeight, sky.mieAnisotropy,
                                   sky.ozoneTipAltitude, sky.ozoneWidth, sky.multiScattering, sky.aerialPerspectiveScale, sky.aerialPerspectiveStart,
                                   sky.heightFogContribution, sky.sunDiscAngle, sky.sunDiscLuminanceScale, sky.horizonFalloff, sky.starsBrightness,
                                   sky.textureRotation, sky.textureIntensity, sky.sunElevation, sky.sunAzimuth, sky.skyLightCubemapAngle,
                                   sky.skyLightIntensity, sky.skyLightRecaptureAngle, sky.skyLightRecaptureInterval };
    if ( !AreFinite( skyScalars, (UInt32) ( sizeof( skyScalars ) / sizeof( skyScalars[ 0 ] ) ) ) ||
         !AreFinite( sky.rayleighScattering, 3 ) || !AreFinite( sky.mieScattering, 3 ) || !AreFinite( sky.mieAbsorption, 3 ) ||
         !AreFinite( sky.ozoneAbsorption, 3 ) || !AreFinite( sky.groundAlbedo, 3 ) || !AreFinite( sky.skyLuminanceFactor, 3 ) ||
         !AreFinite( sky.zenithColour, 3 ) || !AreFinite( sky.horizonColour, 3 ) || !AreFinite( sky.groundColour, 3 ) ||
         !AreFinite( sky.unityProcedural, 6 ) || !AreFinite( sky.unitySkyTint, 3 ) || !AreFinite( sky.unityGroundColour, 3 ) ||
         !AreFinite( sky.lowerHemisphereColour, 3 ) )
    {
        problem = "a sky value is not a finite number";
        return false;
    }
    if ( sky.skyLightIntensity < 0.0f || sky.skyLightRecaptureAngle < 0.0f || sky.skyLightRecaptureInterval < 0.0f )
    {
        problem = "the sky light intensity, recapture angle and recapture interval must not be negative";
        return false;
    }
    if ( sky.mieAnisotropy <= -1.0f || sky.mieAnisotropy >= 1.0f )
    {
        problem = "the Mie anisotropy must be between -1 and 1";
        return false;
    }
    const SCloudLayer& clouds = sky.clouds;
    if ( (UInt32) clouds.kind > (UInt32) CLOUDS_LAYER2D )
    {
        problem = "the cloud kind is unknown";
        return false;
    }
    const Float32 cloudScalars[] = { clouds.bottomAltitude, clouds.thickness, clouds.coverage, clouds.density, clouds.shapeScale, clouds.erosion,
                                     clouds.windSpeed, clouds.opacity, clouds.windDirection[ 0 ], clouds.windDirection[ 1 ] };
    if ( !AreFinite( cloudScalars, (UInt32) ( sizeof( cloudScalars ) / sizeof( cloudScalars[ 0 ] ) ) ) || !AreFinite( clouds.albedo, 3 ) )
    {
        problem = "a cloud value is not a finite number";
        return false;
    }
    if ( CLOUDS_NONE != clouds.kind && !( clouds.thickness > 0.0f ) )
    {
        problem = "the thickness of the cloud layer must be positive";
        return false;
    }

    // ambient
    if ( !AreFinite( ambient.colour, 3 ) )
    {
        problem = "the ambient colour is not a finite number";
        return false;
    }

    // screen space effects and volumetric fog
    {
        CORE::CString effectProblem;
        if ( !screenSpace.Validate( effectProblem ) )
        {
            problem = "the screen space effects: " + effectProblem;
            return false;
        }
        if ( !volumetricFog.Validate( effectProblem ) )
        {
            problem = "the volumetric fog: " + effectProblem;
            return false;
        }
    }

    // volumes
    for ( size_t i=0; i<volumes.size(); ++i )
    {
        const SVolume& volume = volumes[ i ];
        const CORE::CString where = "volume " + CORE::UInt32ToString( (UInt32) i ) + " (" + volume.node + ")";
        if ( volume.shape != SVolume::SHAPE_BOX && volume.shape != SVolume::SHAPE_SPHERE )
        {
            problem = where + " has an unknown shape";
            return false;
        }
        if ( (UInt32) volume.falloff > (UInt32) SVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE )
        {
            problem = where + " has an unknown falloff";
            return false;
        }
        if ( !AreFinite( volume.extents, 3 ) || !AreFinite( volume.position, 3 ) || !AreFinite( volume.orientation, 4 ) ||
             !IsFinite( volume.blendDistance ) || !IsFinite( volume.priority ) || !IsFinite( volume.weight ) )
        {
            problem = where + " has a value that is not a finite number";
            return false;
        }
        const UInt32 axes = SVolume::SHAPE_SPHERE == volume.shape ? 1 : 3;
        for ( UInt32 a=0; a<axes; ++a )
        {
            if ( !( volume.extents[ a ] > 0.0f ) )
            {
                problem = where + " has an extent that is not positive";
                return false;
            }
        }
        if ( volume.blendDistance < 0.0f )
        {
            problem = where + " has a negative blend distance";
            return false;
        }
        if ( volume.weight < 0.0f || volume.weight > 1.0f )
        {
            problem = where + " has a weight outside 0 to 1";
            return false;
        }
        if ( 0.0f == volume.orientation[ 0 ] && 0.0f == volume.orientation[ 1 ] && 0.0f == volume.orientation[ 2 ] && 0.0f == volume.orientation[ 3 ] )
        {
            problem = where + " has an orientation of zero";
            return false;
        }
        CORE::CString lookProblem;
        if ( !volume.look.Validate( lookProblem ) )
        {
            problem = where + ": " + lookProblem;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::SetVolumeTransform( UInt32 index, const Float32 position[ 3 ], const Float32 orientation[ 4 ] )
{GUCEF_TRACE;

    if ( index >= volumes.size() )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        volumes[ index ].position[ i ] = position[ i ];
    for ( UInt32 i=0; i<4; ++i )
        volumes[ index ].orientation[ i ] = orientation[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::Blend( const Float32 cameraPosition[ 3 ], CLookSettings& out, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !AreFinite( cameraPosition, 3 ) )
    {
        problem = "the camera position is not a finite number";
        return false;
    }

    CLookSettings result( look );

    // the volumes in order of priority, the ones of equal priority in the order of the list; the higher priority is applied later
    GUCEF::vector< size_t > order;
    for ( size_t i=0; i<volumes.size(); ++i )
    {
        size_t at = order.size();
        while ( at > 0 && volumes[ order[ at - 1 ] ].priority > volumes[ i ].priority )
            --at;
        order.insert( order.begin() + at, i );
    }

    for ( size_t o=0; o<order.size(); ++o )
    {
        const SVolume& volume = volumes[ order[ o ] ];
        if ( volume.look.IsEmpty() )
            continue;
        Float64 weight = volume.weight < 0.0f ? 0.0 : ( volume.weight > 1.0f ? 1.0 : volume.weight );
        weight *= VolumeFalloffFactor( volume.falloff, DistanceToVolume( volume, cameraPosition ), volume.blendDistance );
        if ( !( weight > 0.0 ) )
            continue;
        if ( !result.Blend( volume.look, (Float32) weight, problem ) )
            return false;
    }
    out = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                                 const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: Cannot write an invalid scene look: " << problem );
        return false;
    }

    bool ok = SetString( domRootNode, "format", CORE::CString( FormatName ) ) && domRootNode.SetAttribute( "version", FormatVersion );
    if ( !lightingUnits.IsNULLOrEmpty() )
        ok = ok && SetString( domRootNode, "lightingUnits", lightingUnits );
    if ( !sunNode.IsNULLOrEmpty() )
        ok = ok && SetString( domRootNode, "sun", sunNode );
    if ( INDIRECTLIGHTING_AUTOMATIC != indirectLighting )
        ok = ok && SetString( domRootNode, "indirectLighting", IndirectLightingNames[ indirectLighting ] );

    if ( !look.IsEmpty() )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "look", GUCEF_DATATYPE_OBJECT );
        ok = ok && GUCEF_NULL != node && look.Serialize( *node );
    }

    const SFog defaultFog;
    if ( FOGMODE_NONE != fog.mode )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "fog", GUCEF_DATATYPE_OBJECT );
        ok = ok && GUCEF_NULL != node;
        if ( GUCEF_NULL != node )
        {
            ok = ok && SetString( *node, "mode", FogModeNames[ fog.mode ] );
            ok = ok && WriteFloats( *node, "colour", fog.colour, 3 );
            ok = ok && node->SetAttribute( "density", fog.density ) && node->SetAttribute( "start", fog.start ) && node->SetAttribute( "end", fog.end );
            ok = ok && node->SetAttribute( "height", fog.height ) && node->SetAttribute( "heightFalloff", fog.heightFalloff ) && node->SetAttribute( "maxOpacity", fog.maxOpacity );
            ok = ok && WriteFloats( *node, "directionalInscattering", fog.directionalInscattering, 3 );
            ok = ok && node->SetAttribute( "directionalExponent", fog.directionalExponent ) && node->SetAttribute( "directionalStart", fog.directionalStart );
            ok = ok && node->SetAttribute( "secondDensity", fog.secondDensity ) && node->SetAttribute( "secondHeightFalloff", fog.secondHeightFalloff );
            ok = ok && node->SetAttribute( "secondHeightOffset", fog.secondHeightOffset );
            if ( defaultFog.cutoffDistance != fog.cutoffDistance )
                ok = ok && node->SetAttribute( "cutoffDistance", fog.cutoffDistance );
        }
    }

    if ( !sky.kind.IsNULLOrEmpty() || !sky.skyLightCubemap.IsNULLOrEmpty() )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "sky", GUCEF_DATATYPE_OBJECT );
        ok = ok && GUCEF_NULL != node;
        if ( GUCEF_NULL != node )
        {
            ok = ok && SetString( *node, "kind", sky.kind );
            if ( !sky.texture.IsNULLOrEmpty() )
                ok = ok && SetString( *node, "texture", sky.texture );
            #define GUCEF_SKY_WRITE_SCALAR( member ) ok = ok && node->SetAttribute( #member, sky.member );
            GUCEF_SKY_WRITE_SCALAR( intensity )
            GUCEF_SKY_WRITE_SCALAR( groundSphereRadius )
            GUCEF_SKY_WRITE_SCALAR( atmosphereHeight )
            GUCEF_SKY_WRITE_SCALAR( rayleighScaleHeight )
            GUCEF_SKY_WRITE_SCALAR( mieScaleHeight )
            GUCEF_SKY_WRITE_SCALAR( mieAnisotropy )
            GUCEF_SKY_WRITE_SCALAR( ozoneTipAltitude )
            GUCEF_SKY_WRITE_SCALAR( ozoneWidth )
            GUCEF_SKY_WRITE_SCALAR( multiScattering )
            GUCEF_SKY_WRITE_SCALAR( aerialPerspectiveScale )
            GUCEF_SKY_WRITE_SCALAR( aerialPerspectiveStart )
            GUCEF_SKY_WRITE_SCALAR( heightFogContribution )
            GUCEF_SKY_WRITE_SCALAR( sunDiscAngle )
            GUCEF_SKY_WRITE_SCALAR( sunDiscLuminanceScale )
            GUCEF_SKY_WRITE_SCALAR( horizonFalloff )
            GUCEF_SKY_WRITE_SCALAR( starsBrightness )
            GUCEF_SKY_WRITE_SCALAR( textureRotation )
            GUCEF_SKY_WRITE_SCALAR( textureIntensity )
            GUCEF_SKY_WRITE_SCALAR( sunElevation )
            GUCEF_SKY_WRITE_SCALAR( sunAzimuth )
            GUCEF_SKY_WRITE_SCALAR( skyLightCubemapAngle )
            GUCEF_SKY_WRITE_SCALAR( skyLightIntensity )
            GUCEF_SKY_WRITE_SCALAR( skyLightRecaptureAngle )
            GUCEF_SKY_WRITE_SCALAR( skyLightRecaptureInterval )
            #undef GUCEF_SKY_WRITE_SCALAR
            if ( !sky.skyLightCubemap.IsNULLOrEmpty() )
                ok = ok && SetString( *node, "skyLightCubemap", sky.skyLightCubemap );
            ok = ok && node->SetAttribute( "groundSphereTopAtOrigin", sky.groundSphereTopAtOrigin ) && node->SetAttribute( "coloursFromSun", sky.coloursFromSun );
            ok = ok && node->SetAttribute( "ambientFromSky", sky.ambientFromSky ) && node->SetAttribute( "lowerHemisphereBlack", sky.lowerHemisphereBlack );
            #define GUCEF_SKY_WRITE_ARRAY( member, count ) ok = ok && WriteFloats( *node, #member, sky.member, count );
            GUCEF_SKY_WRITE_ARRAY( rayleighScattering, 3 )
            GUCEF_SKY_WRITE_ARRAY( mieScattering, 3 )
            GUCEF_SKY_WRITE_ARRAY( mieAbsorption, 3 )
            GUCEF_SKY_WRITE_ARRAY( ozoneAbsorption, 3 )
            GUCEF_SKY_WRITE_ARRAY( groundAlbedo, 3 )
            GUCEF_SKY_WRITE_ARRAY( skyLuminanceFactor, 3 )
            GUCEF_SKY_WRITE_ARRAY( zenithColour, 3 )
            GUCEF_SKY_WRITE_ARRAY( horizonColour, 3 )
            GUCEF_SKY_WRITE_ARRAY( groundColour, 3 )
            GUCEF_SKY_WRITE_ARRAY( unityProcedural, 6 )
            GUCEF_SKY_WRITE_ARRAY( unitySkyTint, 3 )
            GUCEF_SKY_WRITE_ARRAY( unityGroundColour, 3 )
            GUCEF_SKY_WRITE_ARRAY( lowerHemisphereColour, 3 )
            #undef GUCEF_SKY_WRITE_ARRAY

            if ( CLOUDS_NONE != sky.clouds.kind )
            {
                const SCloudLayer& clouds = sky.clouds;
                CORE::CDataNode* cloudNode = node->AddChild( "clouds", GUCEF_DATATYPE_OBJECT );
                ok = ok && GUCEF_NULL != cloudNode;
                if ( GUCEF_NULL != cloudNode )
                {
                    ok = ok && SetString( *cloudNode, "kind", CloudKindNames[ clouds.kind ] );
                    ok = ok && cloudNode->SetAttribute( "bottomAltitude", clouds.bottomAltitude ) && cloudNode->SetAttribute( "thickness", clouds.thickness );
                    ok = ok && cloudNode->SetAttribute( "coverage", clouds.coverage ) && cloudNode->SetAttribute( "density", clouds.density );
                    ok = ok && cloudNode->SetAttribute( "shapeScale", clouds.shapeScale ) && cloudNode->SetAttribute( "erosion", clouds.erosion );
                    ok = ok && WriteFloats( *cloudNode, "windDirection", clouds.windDirection, 2 ) && cloudNode->SetAttribute( "windSpeed", clouds.windSpeed );
                    ok = ok && WriteFloats( *cloudNode, "albedo", clouds.albedo, 3 ) && cloudNode->SetAttribute( "opacity", clouds.opacity );
                    ok = ok && cloudNode->SetAttribute( "castsShadows", clouds.castsShadows );
                }
            }
        }
    }

    if ( ambient.hasAmbient || ambient.fromSky )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "ambient", GUCEF_DATATYPE_OBJECT );
        ok = ok && GUCEF_NULL != node;
        if ( GUCEF_NULL != node )
        {
            if ( ambient.hasAmbient )
                ok = ok && WriteFloats( *node, "colour", ambient.colour, 3 );
            ok = ok && node->SetAttribute( "fromSky", ambient.fromSky );
        }
    }

    if ( !screenSpace.IsEmpty() )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "screenSpace", GUCEF_DATATYPE_OBJECT );
        ok = ok && GUCEF_NULL != node && screenSpace.Serialize( *node );
    }
    if ( !volumetricFog.IsEmpty() )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "volumetricFog", GUCEF_DATATYPE_OBJECT );
        ok = ok && GUCEF_NULL != node && volumetricFog.Serialize( *node );
    }

    if ( !volumes.empty() )
    {
        CORE::CDataNode* list = domRootNode.AddChild( "volumes", GUCEF_DATATYPE_ARRAY );
        ok = ok && GUCEF_NULL != list;
        for ( size_t i=0; ok && i<volumes.size(); ++i )
        {
            const SVolume& volume = volumes[ i ];
            CORE::CDataNode* node = list->AddChild( "volume", GUCEF_DATATYPE_OBJECT );
            ok = ok && GUCEF_NULL != node;
            if ( GUCEF_NULL == node )
                break;
            ok = ok && SetString( *node, "node", volume.node ) && SetString( *node, "shape", VolumeShapeNames[ volume.shape ] );
            ok = ok && WriteFloats( *node, "extents", volume.extents, 3 );
            ok = ok && node->SetAttribute( "blend", volume.blendDistance ) && SetString( *node, "falloff", VolumeFalloffNames[ volume.falloff ] ) && node->SetAttribute( "priority", volume.priority ) && node->SetAttribute( "weight", volume.weight );
            CORE::CDataNode* volumeLook = node->AddChild( "look", GUCEF_DATATYPE_OBJECT );
            ok = ok && GUCEF_NULL != volumeLook && volume.look.Serialize( *volumeLook );
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                   const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    const CORE::CString format = domRootNode.GetAttributeValueOrChildValueByName( "format" ).AsString();
    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 );
    if ( format != CORE::CString( FormatName ) || version < 1 || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: Not a document of format \"" << FormatName << "\" up to version "
                                                << FormatVersion << ": format \"" << format << "\" version " << version );
        return false;
    }

    CSceneLookDefinition parsed;
    CORE::CString problem;
    parsed.lightingUnits = domRootNode.GetAttributeValueOrChildValueByName( "lightingUnits" ).AsString();
    CORE::CString sun = domRootNode.GetAttributeValueOrChildValueByName( "sun" ).AsString();
    if ( sun.IsNULLOrEmpty() )
        sun = domRootNode.GetAttributeValueOrChildValueByName( "sunNode" ).AsString();
    parsed.sunNode = sun;
    parsed.indirectLighting = (EIndirectLighting) ReadEnum( domRootNode, "indirectLighting", IndirectLightingNames, 5, (UInt32) INDIRECTLIGHTING_AUTOMATIC );

    const CORE::CDataNode* lookNode = domRootNode.FindChild( "look" );
    if ( GUCEF_NULL != lookNode && !parsed.look.Deserialize( *lookNode, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: The look is not valid: " << problem );
        return false;
    }

    const CORE::CDataNode* fogNode = domRootNode.FindChild( "fog" );
    if ( GUCEF_NULL != fogNode )
    {
        SFog& fog = parsed.fog;
        fog.mode = (EFogMode) ReadEnum( *fogNode, "mode", FogModeNames, 4, (UInt32) FOGMODE_EXP );
        ReadFloats( *fogNode, "colour", fog.colour, 3 );
        fog.density = fogNode->GetAttributeValueOrChildValueByName( "density" ).AsFloat32( fog.density );
        fog.start = fogNode->GetAttributeValueOrChildValueByName( "start" ).AsFloat32( fog.start );
        fog.end = fogNode->GetAttributeValueOrChildValueByName( "end" ).AsFloat32( fog.end );
        fog.height = fogNode->GetAttributeValueOrChildValueByName( "height" ).AsFloat32( fog.height );
        fog.heightFalloff = fogNode->GetAttributeValueOrChildValueByName( "heightFalloff" ).AsFloat32( fog.heightFalloff );
        fog.maxOpacity = fogNode->GetAttributeValueOrChildValueByName( "maxOpacity" ).AsFloat32( fog.maxOpacity );
        ReadFloats( *fogNode, "directionalInscattering", fog.directionalInscattering, 3 );
        fog.directionalExponent = fogNode->GetAttributeValueOrChildValueByName( "directionalExponent" ).AsFloat32( fog.directionalExponent );
        fog.directionalStart = fogNode->GetAttributeValueOrChildValueByName( "directionalStart" ).AsFloat32( fog.directionalStart );
        fog.secondDensity = fogNode->GetAttributeValueOrChildValueByName( "secondDensity" ).AsFloat32( fog.secondDensity );
        fog.secondHeightFalloff = fogNode->GetAttributeValueOrChildValueByName( "secondHeightFalloff" ).AsFloat32( fog.secondHeightFalloff );
        fog.secondHeightOffset = fogNode->GetAttributeValueOrChildValueByName( "secondHeightOffset" ).AsFloat32( fog.secondHeightOffset );
        fog.cutoffDistance = fogNode->GetAttributeValueOrChildValueByName( "cutoffDistance" ).AsFloat32( fog.cutoffDistance );
    }

    const CORE::CDataNode* skyNode = domRootNode.FindChild( "sky" );
    if ( GUCEF_NULL != skyNode )
    {
        SSky& sky = parsed.sky;
        sky.kind = skyNode->GetAttributeValueOrChildValueByName( "kind" ).AsString();
        sky.texture = skyNode->GetAttributeValueOrChildValueByName( "texture" ).AsString();
        #define GUCEF_SKY_READ_SCALAR( member ) sky.member = skyNode->GetAttributeValueOrChildValueByName( #member ).AsFloat32( sky.member );
        GUCEF_SKY_READ_SCALAR( intensity )
        GUCEF_SKY_READ_SCALAR( groundSphereRadius )
        GUCEF_SKY_READ_SCALAR( atmosphereHeight )
        GUCEF_SKY_READ_SCALAR( rayleighScaleHeight )
        GUCEF_SKY_READ_SCALAR( mieScaleHeight )
        GUCEF_SKY_READ_SCALAR( mieAnisotropy )
        GUCEF_SKY_READ_SCALAR( ozoneTipAltitude )
        GUCEF_SKY_READ_SCALAR( ozoneWidth )
        GUCEF_SKY_READ_SCALAR( multiScattering )
        GUCEF_SKY_READ_SCALAR( aerialPerspectiveScale )
        GUCEF_SKY_READ_SCALAR( aerialPerspectiveStart )
        GUCEF_SKY_READ_SCALAR( heightFogContribution )
        GUCEF_SKY_READ_SCALAR( sunDiscAngle )
        GUCEF_SKY_READ_SCALAR( sunDiscLuminanceScale )
        GUCEF_SKY_READ_SCALAR( horizonFalloff )
        GUCEF_SKY_READ_SCALAR( starsBrightness )
        GUCEF_SKY_READ_SCALAR( textureRotation )
        GUCEF_SKY_READ_SCALAR( textureIntensity )
        GUCEF_SKY_READ_SCALAR( sunElevation )
        GUCEF_SKY_READ_SCALAR( sunAzimuth )
        GUCEF_SKY_READ_SCALAR( skyLightCubemapAngle )
        GUCEF_SKY_READ_SCALAR( skyLightIntensity )
        GUCEF_SKY_READ_SCALAR( skyLightRecaptureAngle )
        GUCEF_SKY_READ_SCALAR( skyLightRecaptureInterval )
        #undef GUCEF_SKY_READ_SCALAR
        sky.skyLightCubemap = skyNode->GetAttributeValueOrChildValueByName( "skyLightCubemap" ).AsString();
        sky.groundSphereTopAtOrigin = skyNode->GetAttributeValueOrChildValueByName( "groundSphereTopAtOrigin" ).AsBool( sky.groundSphereTopAtOrigin );
        sky.coloursFromSun = skyNode->GetAttributeValueOrChildValueByName( "coloursFromSun" ).AsBool( sky.coloursFromSun );
        sky.ambientFromSky = skyNode->GetAttributeValueOrChildValueByName( "ambientFromSky" ).AsBool( sky.ambientFromSky );
        sky.lowerHemisphereBlack = skyNode->GetAttributeValueOrChildValueByName( "lowerHemisphereBlack" ).AsBool( sky.lowerHemisphereBlack );
        #define GUCEF_SKY_READ_ARRAY( member, count ) ReadFloats( *skyNode, #member, sky.member, count );
        GUCEF_SKY_READ_ARRAY( rayleighScattering, 3 )
        GUCEF_SKY_READ_ARRAY( mieScattering, 3 )
        GUCEF_SKY_READ_ARRAY( mieAbsorption, 3 )
        GUCEF_SKY_READ_ARRAY( ozoneAbsorption, 3 )
        GUCEF_SKY_READ_ARRAY( groundAlbedo, 3 )
        GUCEF_SKY_READ_ARRAY( skyLuminanceFactor, 3 )
        GUCEF_SKY_READ_ARRAY( zenithColour, 3 )
        GUCEF_SKY_READ_ARRAY( horizonColour, 3 )
        GUCEF_SKY_READ_ARRAY( groundColour, 3 )
        GUCEF_SKY_READ_ARRAY( unityProcedural, 6 )
        GUCEF_SKY_READ_ARRAY( unitySkyTint, 3 )
        GUCEF_SKY_READ_ARRAY( unityGroundColour, 3 )
        GUCEF_SKY_READ_ARRAY( lowerHemisphereColour, 3 )
        #undef GUCEF_SKY_READ_ARRAY

        const CORE::CDataNode* cloudNode = skyNode->FindChild( "clouds" );
        if ( GUCEF_NULL != cloudNode )
        {
            SCloudLayer& clouds = sky.clouds;
            clouds.kind = (ECloudKind) ReadEnum( *cloudNode, "kind", CloudKindNames, 3, (UInt32) CLOUDS_VOLUMETRIC );
            clouds.bottomAltitude = cloudNode->GetAttributeValueOrChildValueByName( "bottomAltitude" ).AsFloat32( clouds.bottomAltitude );
            clouds.thickness = cloudNode->GetAttributeValueOrChildValueByName( "thickness" ).AsFloat32( clouds.thickness );
            clouds.coverage = cloudNode->GetAttributeValueOrChildValueByName( "coverage" ).AsFloat32( clouds.coverage );
            clouds.density = cloudNode->GetAttributeValueOrChildValueByName( "density" ).AsFloat32( clouds.density );
            clouds.shapeScale = cloudNode->GetAttributeValueOrChildValueByName( "shapeScale" ).AsFloat32( clouds.shapeScale );
            clouds.erosion = cloudNode->GetAttributeValueOrChildValueByName( "erosion" ).AsFloat32( clouds.erosion );
            ReadFloats( *cloudNode, "windDirection", clouds.windDirection, 2 );
            clouds.windSpeed = cloudNode->GetAttributeValueOrChildValueByName( "windSpeed" ).AsFloat32( clouds.windSpeed );
            ReadFloats( *cloudNode, "albedo", clouds.albedo, 3 );
            clouds.opacity = cloudNode->GetAttributeValueOrChildValueByName( "opacity" ).AsFloat32( clouds.opacity );
            clouds.castsShadows = cloudNode->GetAttributeValueOrChildValueByName( "castsShadows" ).AsBool( clouds.castsShadows );
        }
    }

    const CORE::CDataNode* ambientNode = domRootNode.FindChild( "ambient" );
    if ( GUCEF_NULL != ambientNode )
    {
        parsed.ambient.hasAmbient = GUCEF_NULL != ambientNode->FindChild( "colour" ) || !ambientNode->GetAttributeValueOrChildValueByName( "colour" ).AsString().IsNULLOrEmpty();
        ReadFloats( *ambientNode, "colour", parsed.ambient.colour, 3 );
        parsed.ambient.fromSky = ambientNode->GetAttributeValueOrChildValueByName( "fromSky" ).AsBool( false );
    }

    const CORE::CDataNode* screenSpaceNode = domRootNode.FindChild( "screenSpace" );
    if ( GUCEF_NULL != screenSpaceNode && !parsed.screenSpace.Deserialize( *screenSpaceNode, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: The screen space effects are not valid: " << problem );
        return false;
    }
    const CORE::CDataNode* volumetricFogNode = domRootNode.FindChild( "volumetricFog" );
    if ( GUCEF_NULL != volumetricFogNode && !parsed.volumetricFog.Deserialize( *volumetricFogNode, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: The volumetric fog is not valid: " << problem );
        return false;
    }

    const CORE::CDataNode* list = domRootNode.FindChild( "volumes" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* node = list->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            SVolume volume;
            volume.node = node->GetAttributeValueOrChildValueByName( "node" ).AsString();
            volume.shape = (SVolume::EShape) ReadEnum( *node, "shape", VolumeShapeNames, 2, (UInt32) SVolume::SHAPE_BOX );
            ReadFloats( *node, "extents", volume.extents, 3 );
            const CORE::CVariant& blend = node->GetAttributeValueOrChildValueByName( "blend" );
            volume.blendDistance = blend.AsFloat32( node->GetAttributeValueOrChildValueByName( "blendDistance" ).AsFloat32( volume.blendDistance ) );
            volume.falloff = (SVolume::EFalloff) ReadEnum( *node, "falloff", VolumeFalloffNames, 3, (UInt32) SVolume::FALLOFF_LINEAR );
            volume.priority = node->GetAttributeValueOrChildValueByName( "priority" ).AsFloat32( volume.priority );
            volume.weight = node->GetAttributeValueOrChildValueByName( "weight" ).AsFloat32( volume.weight );
            const CORE::CDataNode* volumeLook = node->FindChild( "look" );
            if ( GUCEF_NULL != volumeLook && !volume.look.Deserialize( *volumeLook, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: The look of volume " << volume.node << " is not valid: " << problem );
                return false;
            }
            parsed.volumes.push_back( volume );
        }
    }

    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookDefinition: The document is no valid scene look: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CSceneLookDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CSceneLookDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLookDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MATERIAL::CSceneLookDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::Load( const CORE::CString& vfsPath, CSceneLookDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    // the data store codec is the last extension of the path
    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath ) )
    {
        problem = "the file " + vfsPath + " cannot be read with the data store codec of its last extension";
        return false;
    }
    CSceneLookDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the file " + vfsPath + " is no valid scene look";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookDefinition::Save( const CORE::CString& vfsPath, const CSceneLookDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !definition.Validate( problem ) )
        return false;
    CORE::CDataNode tree( "guplook", GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( tree, settings ) )
    {
        problem = "the scene look cannot be serialized";
        return false;
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, tree, CORE::CString::Empty, true ) )
    {
        problem = "the file " + vfsPath + " cannot be written with the data store codec of its last extension";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
