/*
 *  assetpluginUNREAL: Puts a Cascade particle system into the scene as a particle system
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

#include <cmath>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_ANGLEFUNCTIONS_H
#include "gucefMATH_AngleFunctions.h"
#define GUCEF_MATH_ANGLEFUNCTIONS_H
#endif /* GUCEF_MATH_ANGLEFUNCTIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#include "assetpluginUNREAL_CUnrealCascadeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#include "assetpluginUNREAL_CUnrealDistribution.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#include "assetpluginUNREAL_CUnrealNiagaraMeshRenderer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#include "AssetConverterLib_CAssetParticleSystem.h"
#define ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H ? */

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "unreal";
static const Float32 DEFAULT_PARTICLE_SIZE = 1.0f;      /**< the size of a particle no Size module sets, in centimetres */
static const Float32 DEFAULT_LIGHT_RADIUS = 100.0f;     /**< the reach of the light of a particle that has no size, in centimetres */
static const Float32 TWO_PI = 6.28318530718f;
static const UInt32 MEAN_SAMPLES = 16;                  /**< samples over time of a curve that is held at its mean */
static const UInt32 MAX_PARTICLES = 20000;
static const Float32 DEFAULT_SPAWN_RATE = 20.0f;        /**< the rate of a spawn module that does not write its rate, per second */
static const Float32 ENDLESS_LIFETIME = 1000.0f;       /**< a particle that has no lifetime lives until the emitter is stopped, in seconds */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ASSETCONVERTER::CAssetParticleCurve TCurve;
typedef ASSETCONVERTER::CAssetParticleSystem TSystem;

/** A linear colour channel in sRGB, as the particle model holds colours; values above 1 (HDR) follow the same curve */
Float32
LinearToSrgb( Float32 value )
{
    if ( value <= 0.0031308f )
        return value * 12.92f;
    return (Float32) ( 1.055 * pow( (double) value, 1.0 / 2.4 ) - 0.055 );
}

/** The mean over time of a curve for the random factor (0: the lower, 1: the upper constant or curve) */
Float32
MeanAt( const TCurve& curve, Float32 random )
{
    Float32 sum = 0.0f;
    for ( UInt32 i=0; i<MEAN_SAMPLES; ++i )
        sum += curve.Evaluate( ( (Float32) i + 0.5f ) / (Float32) MEAN_SAMPLES, random );
    return sum / (Float32) MEAN_SAMPLES;
}

/** The value of a module that acts when a particle is spawned: a curve over the time of the emitter is held at its mean */
TCurve
SpawnValue( const TCurve& curve, bool& collapsed )
{
    if ( curve.IsConstantOverTime() )
        return curve;
    collapsed = true;
    const Float32 low = MeanAt( curve, 0.0f );
    const Float32 high = MeanAt( curve, 1.0f );
    if ( fabs( high - low ) < 1e-6f )
        return TCurve( low );
    return TCurve::RandomBetween( low < high ? low : high, low < high ? high : low );
}

bool
SameValue( const TCurve& a, const TCurve& b )
{
    return fabs( MeanAt( a, 0.0f ) - MeanAt( b, 0.0f ) ) < 1e-5f && fabs( MeanAt( a, 1.0f ) - MeanAt( b, 1.0f ) ) < 1e-5f;
}

/** Whether the class is the module of the kind, also in its seeded form: Color is ParticleModuleColor and ParticleModuleColor_Seeded */
bool
IsModule( const CORE::CString& className, const char* kind )
{
    const CORE::CString name = CORE::CString( "ParticleModule" ) + kind;
    return className == name || className == name + "_Seeded";
}

bool
Contains( const CORE::CString& text, const char* part )
{
    return text.HasSubstr( part ) >= 0;
}

/** The times of the keys of the curves, sorted, each once; 0 and 1 when no curve has keys */
void
KeyTimes( const TCurve* curves, UInt32 count, GUCEF::vector< Float32 >& times )
{
    times.clear();
    for ( UInt32 c=0; c<count; ++c )
    {
        for ( size_t k=0; k<curves[ c ].curveMin.size(); ++k )
            times.push_back( curves[ c ].curveMin[ k ].time );
        for ( size_t k=0; k<curves[ c ].curveMax.size(); ++k )
            times.push_back( curves[ c ].curveMax[ k ].time );
    }
    if ( times.empty() )
    {
        times.push_back( 0.0f );
        times.push_back( 1.0f );
        return;
    }
    for ( size_t i=1; i<times.size(); ++i )
    {
        const Float32 value = times[ i ];
        size_t j = i;
        while ( j > 0 && times[ j - 1 ] > value )
        {
            times[ j ] = times[ j - 1 ];
            --j;
        }
        times[ j ] = value;
    }
    size_t unique = 1;
    for ( size_t i=1; i<times.size(); ++i )
        if ( times[ i ] - times[ unique - 1 ] > 1e-6f )
            times[ unique++ ] = times[ i ];
    times.resize( unique );
}

/*-------------------------------------------------------------------------*/

/** The blend mode of the particles from the blend mode of their material */
void
ApplyBlend( const ASSETCONVERTER::CAssetScene& scene, Int32 material, TSystem& out )
{
    const CORE::CString blend = scene.m_materials[ (size_t) material ].m_source.properties.GetAttributeValue( "blendMode" ).AsString( CORE::CString::Empty, true );
    if ( blend == "BLEND_Additive" )
        out.renderer.blendMode = ASSETCONVERTER::PARTICLEBLEND_ADDITIVE;
    else
    if ( blend == "BLEND_Modulate" )
        out.renderer.blendMode = ASSETCONVERTER::PARTICLEBLEND_MULTIPLY;
    else
        out.renderer.blendMode = ASSETCONVERTER::PARTICLEBLEND_ALPHA;
}

/** The conversion of the modules of one emitter into a particle system */
class CMapper
{
    public:

    CMapper( CUnrealPackage& package, CUnrealExportPropertyCache& cache, CORE::CString::StringVector& notes )
        : m_package( package )
        , m_cache( cache )
        , m_notes( notes )
        , m_collapsedNoted( false )
        , m_haveVelocity( false )
        , m_haveLifetime( false )
        , m_subImages( 1 )
        , m_subImageMethod()
        , m_light( false )
        , m_lightRadiusScale( 1.0f )
        , m_unmapped()
    {GUCEF_TRACE;
    }

    void MapRequired( const CUnrealCascade& cascade, const CUnrealCascade::SEmitter& emitter, const CUnrealObjectProperties& required, TSystem& out );
    void MapSpawn( const CUnrealObjectProperties& spawn, const char* ratePath, const char* scalePath, bool classDefault, TSystem& out );
    void MapModule( const CUnrealCascade::SModule& module, TSystem& out );
    void MapTypeData( const CUnrealCascade::SEmitter& emitter, TSystem& out );
    void Finish( TSystem& out );

    /**
     *  The mesh of a mesh emitter (ParticleModuleTypeDataMesh: Mesh, the pre-rotation Pitch, Yaw and Roll in degrees, the camera
     *  facing and the axis lock, bOverrideMaterial) into 'out'; the materials of a ParticleModuleMeshMaterial come with the mesh
     */
    void MapMeshTypeData( const CUnrealObjectProperties& typeData, const CUnrealCascade::SEmitter& emitter, const CORE::CString& subject, Int32 emitterMaterial,
                          CUnrealParticleMeshCache& meshCache, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene,
                          ASSETCONVERTER::CConversionReport& report, TSystem& out );

    CORE::CString::StringVector m_meshMaterialPaths;    /**< the materials of a ParticleModuleMeshMaterial */

    CORE::CString::StringVector m_unmapped;     /**< the classes of modules that have no counterpart */
    bool m_light;                               /**< a Light module is in the emitter */
    Float32 m_lightRadiusScale;

    private:

    CMapper( const CMapper& src );
    CMapper& operator=( const CMapper& src );

    bool ReadFloat( const CUnrealObjectProperties& owner, const char* path, TCurve& out );
    bool ReadVector( const CUnrealObjectProperties& owner, const char* path, TCurve out[ 3 ] );
    bool ReadSpawnFloat( const CUnrealObjectProperties& owner, const char* path, TCurve& out );
    bool ReadSpawnVector( const CUnrealObjectProperties& owner, const char* path, TCurve out[ 3 ] );
    void NoteCollapsed( bool collapsed );
    void MapVelocity( const CUnrealObjectProperties& properties, TSystem& out );
    void MapSphere( const CUnrealObjectProperties& properties, TSystem& out );
    void MapColor( const CUnrealObjectProperties& properties, TSystem& out );
    void MapColorOverLife( const CUnrealObjectProperties& properties, TSystem& out );
    void MapSizeMultiplyLife( const CUnrealObjectProperties& properties, TSystem& out );
    void MapOrbit( const CUnrealObjectProperties& properties, TSystem& out );

    CUnrealPackage& m_package;
    CUnrealExportPropertyCache& m_cache;
    CORE::CString::StringVector& m_notes;
    bool m_collapsedNoted;
    bool m_haveVelocity;
    bool m_haveLifetime;
    UInt32 m_subImages;
    CORE::CString m_subImageMethod;
};

/*-------------------------------------------------------------------------*/

bool
CMapper::ReadFloat( const CUnrealObjectProperties& owner, const char* path, TCurve& out )
{GUCEF_TRACE;

    CORE::CString note;
    const bool read = CUnrealDistribution::ReadFloat( m_package, m_cache, owner, path, out, note );
    if ( !note.IsNULLOrEmpty() )
        m_notes.push_back( note );
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CMapper::ReadVector( const CUnrealObjectProperties& owner, const char* path, TCurve out[ 3 ] )
{GUCEF_TRACE;

    CORE::CString note;
    const bool read = CUnrealDistribution::ReadVector( m_package, m_cache, owner, path, out, note );
    if ( !note.IsNULLOrEmpty() )
        m_notes.push_back( note );
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CMapper::ReadSpawnFloat( const CUnrealObjectProperties& owner, const char* path, TCurve& out )
{GUCEF_TRACE;

    TCurve curve;
    if ( !ReadFloat( owner, path, curve ) )
        return false;
    bool collapsed = false;
    out = SpawnValue( curve, collapsed );
    NoteCollapsed( collapsed );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMapper::ReadSpawnVector( const CUnrealObjectProperties& owner, const char* path, TCurve out[ 3 ] )
{GUCEF_TRACE;

    TCurve curves[ 3 ];
    if ( !ReadVector( owner, path, curves ) )
        return false;
    bool collapsed = false;
    for ( UInt32 c=0; c<3; ++c )
        out[ c ] = SpawnValue( curves[ c ], collapsed );
    NoteCollapsed( collapsed );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMapper::NoteCollapsed( bool collapsed )
{GUCEF_TRACE;

    if ( collapsed && !m_collapsedNoted )
    {
        m_collapsedNoted = true;
        m_notes.push_back( "a start value of a module that varies over the time of the emitter is held at its mean: a particle takes its start values from the emitter time of its spawn" );
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapRequired( const CUnrealCascade& cascade, const CUnrealCascade::SEmitter& emitter, const CUnrealObjectProperties& required, TSystem& out )
{GUCEF_TRACE;

    out.name = emitter.name;
    out.startSpeed = TCurve( 0.0f );
    out.rateOverTime = TCurve( 0.0f );
    out.startSize = TCurve( DEFAULT_PARTICLE_SIZE );
    out.shape.type = ASSETCONVERTER::PARTICLESHAPE_POINT;
    out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_FIXED;
    out.shape.direction[ 0 ] = 0.0f; out.shape.direction[ 1 ] = 0.0f; out.shape.direction[ 2 ] = 1.0f;
    out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_BILLBOARD;
    out.renderer.useParticleColour = true;
    out.prewarm = (Float32) cascade.warmupTime;
    if ( cascade.hasFixedBounds )
    {
        out.hasBounds = true;
        for ( UInt32 c=0; c<3; ++c )
        {
            out.boundsMin[ c ] = (Float32) cascade.fixedBoundsMin[ c ];
            out.boundsMax[ c ] = (Float32) cascade.fixedBoundsMax[ c ];
        }
    }

    // the life cycle: a duration of 0 or 0 loops plays for ever
    Float32 duration = (Float32) required.GetDouble( "EmitterDuration", 1.0 );
    const Int32 loops = required.GetInt32( "EmitterLoops", 0 );
    out.looping = 0 == loops || duration <= 0.0f;
    if ( duration <= 0.0f )
        duration = 1.0f;
    if ( loops > 1 )
    {
        duration *= (Float32) loops;
        m_notes.push_back( "the emitter plays " + CORE::Int32ToString( loops ) + " loops: they are one cycle of " + CORE::FloatToString( duration ) + " seconds" );
    }
    out.duration = duration;

    // the delay of the emitter after the delay of the system
    const Float32 systemDelay = (Float32) cascade.delay;
    const Float32 delay = (Float32) required.GetDouble( "EmitterDelay", 0.0 );
    if ( required.GetBool( "bEmitterDelayUseRange", false ) )
        out.startDelay = TCurve::RandomBetween( systemDelay + (Float32) required.GetDouble( "EmitterDelayLow", 0.0 ), systemDelay + delay );
    else
        out.startDelay = TCurve( systemDelay + delay );

    out.simulationSpace = required.GetBool( "bUseLocalSpace", false ) ? ASSETCONVERTER::PARTICLESPACE_LOCAL : ASSETCONVERTER::PARTICLESPACE_WORLD;

    // the alignment of the sprites
    const CORE::CString alignment = required.GetString( "ScreenAlignment" );
    if ( Contains( alignment, "PSA_Velocity" ) )
    {
        out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_STRETCHED;
        out.renderer.lengthScale = 1.0f;
    }
    else
    if ( Contains( alignment, "PSA_AwayFromCenter" ) || Contains( alignment, "PSA_FacingCameraDistanceBlend" ) )
        m_notes.push_back( "the screen alignment " + alignment + " is not carried: the sprites face the camera" );

    // the order of drawing
    const CORE::CString sort = required.GetString( "SortMode" );
    if ( Contains( sort, "OldestFirst" ) )
        out.renderer.sortMode = ASSETCONVERTER::PARTICLESORT_OLDESTFIRST;
    else
    if ( Contains( sort, "NewestFirst" ) )
        out.renderer.sortMode = ASSETCONVERTER::PARTICLESORT_YOUNGESTFIRST;
    else
    if ( Contains( sort, "ViewProjDepth" ) || Contains( sort, "DistanceToView" ) )
        out.renderer.sortMode = ASSETCONVERTER::PARTICLESORT_DISTANCE;

    // the sub images of the texture
    const Int32 horizontal = required.GetInt32( "SubImages_Horizontal", 1 );
    const Int32 vertical = required.GetInt32( "SubImages_Vertical", 1 );
    if ( horizontal > 0 && vertical > 0 && horizontal * vertical > 1 )
    {
        m_subImages = (UInt32) ( horizontal * vertical );
        m_subImageMethod = required.GetString( "InterpolationMethod" );
        out.textureSheet.enabled = true;
        out.textureSheet.tilesX = (UInt32) horizontal;
        out.textureSheet.tilesY = (UInt32) vertical;
        out.textureSheet.cycles = 1.0f;
        if ( Contains( m_subImageMethod, "Random" ) )
            out.textureSheet.startFrame = TCurve::RandomBetween( 0.0f, 1.0f );
        if ( Contains( m_subImageMethod, "Blend" ) )
            m_notes.push_back( "the blending between sub images is not carried: a particle shows one sub image at a time" );
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapSpawn( const CUnrealObjectProperties& spawn, const char* ratePath, const char* scalePath, bool classDefault, TSystem& out )
{GUCEF_TRACE;

    if ( spawn.GetBool( "bProcessSpawnRate", true ) )
    {
        // a rate that the module does not write is the default of its class
        TCurve rate;
        bool haveRate = ReadFloat( spawn, ratePath, rate );
        if ( !haveRate && classDefault && !spawn.Has( ratePath ) )
        {
            rate = TCurve( DEFAULT_SPAWN_RATE );
            haveRate = true;
        }
        if ( haveRate )
        {
            TCurve scale;
            if ( ReadFloat( spawn, scalePath, scale ) )
            {
                if ( scale.IsConstant() )
                    rate.Scale( scale.Evaluate( 0.0f, 0.0f ) );
                else
                {
                    rate.Scale( MeanAt( scale, 0.5f ) );
                    m_notes.push_back( "the rate scale varies; its mean multiplies the rate" );
                }
            }
            out.rateOverTime = rate;
        }
    }

    if ( spawn.GetBool( "bProcessBurstList", true ) )
    {
        Float32 burstScale = 1.0f;
        TCurve scale;
        if ( ReadFloat( spawn, "BurstScale", scale ) )
            burstScale = MeanAt( scale, 0.5f );
        const UInt32 count = spawn.GetCount( "BurstList" );
        for ( UInt32 b=0; b<count; ++b )
        {
            const CORE::CString prefix = "BurstList/" + CORE::UInt32ToString( b ) + "/";
            const Int32 high = spawn.GetInt32( prefix + "Count", 0 );
            const Int32 low = spawn.GetInt32( prefix + "CountLow", -1 );
            TSystem::SBurst burst;
            burst.time = (Float32) spawn.GetDouble( prefix + "Time", 0.0 ) * out.duration;
            if ( low >= 0 && low < high )
                burst.count = TCurve::RandomBetween( (Float32) low * burstScale, (Float32) high * burstScale );
            else
                burst.count = TCurve( (Float32) high * burstScale );
            burst.cycles = 1;
            burst.interval = 0.0f;
            burst.probability = 1.0f;
            out.bursts.push_back( burst );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapVelocity( const CUnrealObjectProperties& properties, TSystem& out )
{GUCEF_TRACE;

    TCurve linear[ 3 ];
    const bool haveLinear = ReadVector( properties, "StartVelocity", linear );
    TCurve radial;
    const bool haveRadial = ReadSpawnFloat( properties, "StartVelocityRadial", radial );
    if ( properties.GetBool( "bInWorldSpace", false ) && ASSETCONVERTER::PARTICLESPACE_LOCAL == out.simulationSpace )
        m_notes.push_back( "the start velocity is in world space on a emitter that simulates in local space: it is taken in local space" );

    if ( haveLinear )
    {
        Float32 low[ 3 ], high[ 3 ], mean[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            low[ c ] = MeanAt( linear[ c ], 0.0f );
            high[ c ] = MeanAt( linear[ c ], 1.0f );
            mean[ c ] = 0.5f * ( low[ c ] + high[ c ] );
        }
        Float32 speed = MATH::TFloat32Vector3D( mean[ 0 ], mean[ 1 ], mean[ 2 ] ).GetLength();
        const Float32 span = 0.5f * MATH::TFloat32Vector3D( high[ 0 ] - low[ 0 ], high[ 1 ] - low[ 1 ], high[ 2 ] - low[ 2 ] ).GetLength();
        if ( speed > 1e-4f )
        {
            Float32 added[ 3 ] = { mean[ 0 ], mean[ 1 ], mean[ 2 ] };
            if ( m_haveVelocity && ASSETCONVERTER::PARTICLEDIRECTION_FIXED == out.shape.directionMode )
            {
                // two velocities add up
                const Float32 previous = out.startSpeed.GetAverage();
                for ( UInt32 c=0; c<3; ++c )
                    added[ c ] += out.shape.direction[ c ] * previous;
                speed = MATH::TFloat32Vector3D( added[ 0 ], added[ 1 ], added[ 2 ] ).GetLength();
            }
            if ( speed > 1e-4f )
            {
                out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_FIXED;
                for ( UInt32 c=0; c<3; ++c )
                    out.shape.direction[ c ] = added[ c ] / speed;
                out.startSpeed = TCurve( speed );
                out.shape.spreadAngle = MATH::Atan2( span, speed ).GetDegrees();
                m_haveVelocity = true;
            }
        }
        else
        if ( span > 1e-4f )
        {
            // a velocity that varies around zero is a random direction with a speed up to the extent of the range
            out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_FIXED;
            out.shape.randomDirectionAmount = 1.0f;
            out.startSpeed = TCurve::RandomBetween( 0.0f, span );
            m_haveVelocity = true;
            m_notes.push_back( "the start velocity varies around zero: the particles take a random direction at a speed up to " + CORE::FloatToString( span ) + " cm/s" );
        }
    }
    if ( haveRadial && radial.GetMaximum() != 0.0f )
    {
        if ( m_haveVelocity )
            m_notes.push_back( "the radial start velocity is added to a linear one: only the linear one is carried" );
        else
        {
            out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_OUTWARD;
            out.startSpeed = radial;
            m_haveVelocity = true;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapSphere( const CUnrealObjectProperties& properties, TSystem& out )
{GUCEF_TRACE;

    TCurve radius;
    if ( !ReadSpawnFloat( properties, "StartRadius", radius ) )
        radius = TCurve( 50.0f );
    out.shape.type = ASSETCONVERTER::PARTICLESHAPE_SPHERE;
    out.shape.radius = radius.GetAverage();
    out.shape.radiusThickness = properties.GetBool( "bSurfaceOnly", false ) ? 0.0f : 1.0f;
    if ( radius.GetMaximum() - radius.GetMinimum() > 1e-4f )
        m_notes.push_back( "the radius of the sphere varies: its mean is carried" );

    TCurve centre[ 3 ];
    if ( ReadSpawnVector( properties, "StartLocation", centre ) )
        for ( UInt32 c=0; c<3; ++c )
            out.shape.position[ c ] = centre[ c ].GetAverage();

    if ( !properties.GetBool( "Positive_X", true ) || !properties.GetBool( "Positive_Y", true ) || !properties.GetBool( "Positive_Z", true ) ||
         !properties.GetBool( "Negative_X", true ) || !properties.GetBool( "Negative_Y", true ) || !properties.GetBool( "Negative_Z", true ) )
        m_notes.push_back( "the sphere emits from a part of its volume (a hemisphere or a flat disc): the whole sphere is carried" );

    if ( properties.GetBool( "Velocity", false ) )
    {
        TCurve scale;
        if ( !ReadSpawnFloat( properties, "VelocityScale", scale ) )
            scale = TCurve( 1.0f );
        if ( !m_haveVelocity )
        {
            out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_OUTWARD;
            out.startSpeed = scale;
            m_haveVelocity = true;
        }
        else
            m_notes.push_back( "the sphere adds a velocity away from its centre to a start velocity: only the start velocity is carried" );
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapColor( const CUnrealObjectProperties& properties, TSystem& out )
{GUCEF_TRACE;

    TCurve colour[ 3 ];
    TCurve alpha;
    const bool haveColour = ReadSpawnVector( properties, "StartColor", colour );
    const bool haveAlpha = ReadSpawnFloat( properties, "StartAlpha", alpha );
    if ( !haveColour && !haveAlpha )
        return;
    Float32 low[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    Float32 high[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    if ( haveColour )
        for ( UInt32 c=0; c<3; ++c )
        {
            low[ c ] = LinearToSrgb( MeanAt( colour[ c ], 0.0f ) );
            high[ c ] = LinearToSrgb( MeanAt( colour[ c ], 1.0f ) );
        }
    if ( haveAlpha )
    {
        low[ 3 ] = MeanAt( alpha, 0.0f );
        high[ 3 ] = MeanAt( alpha, 1.0f );
    }
    out.startColour = ASSETCONVERTER::CAssetParticleGradient::RandomBetweenColours( low, high );
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapColorOverLife( const CUnrealObjectProperties& properties, TSystem& out )
{GUCEF_TRACE;

    TCurve colour[ 3 ];
    if ( ReadVector( properties, "ColorOverLife", colour ) )
    {
        GUCEF::vector< Float32 > times;
        KeyTimes( colour, 3, times );
        ASSETCONVERTER::CAssetParticleGradient::SGradient gradient;
        for ( size_t t=0; t<times.size(); ++t )
        {
            const Float32 rgba[ 4 ] = { LinearToSrgb( colour[ 0 ].GetAverageAt( times[ t ] ) ), LinearToSrgb( colour[ 1 ].GetAverageAt( times[ t ] ) ), LinearToSrgb( colour[ 2 ].GetAverageAt( times[ t ] ) ), 1.0f };
            gradient.AddKey( times[ t ], rgba );
        }
        out.colourOverLifetimeEnabled = true;
        out.colourOverLifetime = ASSETCONVERTER::CAssetParticleGradient::Gradient( gradient );
    }
    TCurve alpha;
    if ( ReadFloat( properties, "AlphaOverLife", alpha ) )
    {
        out.alphaOverLifetimeEnabled = true;
        out.alphaOverLifetime = alpha;
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapSizeMultiplyLife( const CUnrealObjectProperties& properties, TSystem& out )
{GUCEF_TRACE;

    TCurve multiplier[ 3 ];
    if ( !ReadVector( properties, "LifeMultiplier", multiplier ) )
        return;
    const bool axes[ 3 ] = { properties.GetBool( "MultiplyX", true ), properties.GetBool( "MultiplyY", true ), properties.GetBool( "MultiplyZ", true ) };
    out.sizeOverLifetimeEnabled = true;
    out.sizeOverLifetime = axes[ 0 ] ? multiplier[ 0 ] : TCurve( 1.0f );
    if ( ( axes[ 1 ] && !SameValue( multiplier[ 0 ], multiplier[ 1 ] ) ) || ( !axes[ 1 ] && axes[ 0 ] && !multiplier[ 0 ].IsConstant() ) )
    {
        out.sizeOverLifetimeSeparate = true;
        out.sizeOverLifetimeY = axes[ 1 ] ? multiplier[ 1 ] : TCurve( 1.0f );
        out.sizeOverLifetimeZ = axes[ 2 ] ? multiplier[ 2 ] : TCurve( 1.0f );
    }
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapOrbit( const CUnrealObjectProperties& properties, TSystem& out )
{GUCEF_TRACE;

    // the rotation rate is in turns per second, the orbit of the intermediate in radians per second
    TCurve rate[ 3 ];
    if ( ReadVector( properties, "RotationRateAmount", rate ) )
    {
        out.orbitalVelocity.enabled = true;
        out.orbitalVelocity.space = ASSETCONVERTER::PARTICLESPACE_LOCAL;
        out.orbitalVelocity.x = rate[ 0 ]; out.orbitalVelocity.x.Scale( TWO_PI );
        out.orbitalVelocity.y = rate[ 1 ]; out.orbitalVelocity.y.Scale( TWO_PI );
        out.orbitalVelocity.z = rate[ 2 ]; out.orbitalVelocity.z.Scale( TWO_PI );
    }
    TCurve offset[ 3 ];
    if ( ReadSpawnVector( properties, "OffsetAmount", offset ) )
        for ( UInt32 c=0; c<3; ++c )
            out.orbitalOffset[ c ] = offset[ c ].GetAverage();
    m_notes.push_back( "the orbit moves the sprite around the particle in Cascade and the particle around the emitter in the particle system: the offset and rate are carried, the start rotation of the orbit is not" );
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapModule( const CUnrealCascade::SModule& module, TSystem& out )
{GUCEF_TRACE;

    const CORE::CString& name = module.className;
    const CORE::CDataNode* root = m_cache.Get( m_package, module.exportIndex );
    if ( GUCEF_NULL == root )
    {
        m_notes.push_back( "the module " + name + " cannot be read: " + m_cache.GetError() );
        return;
    }
    const CUnrealObjectProperties properties( *root );

    if ( IsModule( name, "Lifetime" ) )
    {
        TCurve lifetime;
        if ( ReadSpawnFloat( properties, "Lifetime", lifetime ) )
        {
            if ( m_haveLifetime )
                m_notes.push_back( "a second lifetime module adds to the first: the last one is carried" );
            out.startLifetime = lifetime;
            m_haveLifetime = true;
        }
        return;
    }
    if ( IsModule( name, "Size" ) )
    {
        TCurve size[ 3 ];
        if ( ReadSpawnVector( properties, "StartSize", size ) )
        {
            out.startSize = size[ 0 ];
            if ( !SameValue( size[ 0 ], size[ 1 ] ) )
            {
                out.startSize3D = true;
                out.startSizeY = size[ 1 ];
                out.startSizeZ = size[ 0 ];
            }
        }
        return;
    }
    if ( IsModule( name, "SizeMultiplyLife" ) )
    {
        MapSizeMultiplyLife( properties, out );
        return;
    }
    if ( IsModule( name, "Color" ) || IsModule( name, "ColorByParameter" ) )
    {
        MapColor( properties, out );
        return;
    }
    if ( IsModule( name, "ColorOverLife" ) )
    {
        MapColorOverLife( properties, out );
        return;
    }
    if ( IsModule( name, "Velocity" ) )
    {
        MapVelocity( properties, out );
        return;
    }
    if ( IsModule( name, "Location" ) )
    {
        TCurve location[ 3 ];
        if ( ReadSpawnVector( properties, "StartLocation", location ) )
            for ( UInt32 c=0; c<3; ++c )
                out.shape.position[ c ] = location[ c ].GetAverage();
        return;
    }
    if ( IsModule( name, "LocationPrimitiveSphere" ) )
    {
        MapSphere( properties, out );
        return;
    }
    if ( IsModule( name, "Rotation" ) )
    {
        // Cascade rotates in turns, the particle system in degrees
        TCurve rotation;
        if ( ReadSpawnFloat( properties, "StartRotation", rotation ) )
        {
            out.startRotation = rotation;
            out.startRotation.Scale( 360.0f );
        }
        return;
    }
    if ( IsModule( name, "RotationRate" ) )
    {
        TCurve rate;
        if ( ReadSpawnFloat( properties, "StartRotationRate", rate ) )
        {
            out.angularVelocity = rate;
            out.angularVelocity.Scale( 360.0f );
        }
        return;
    }
    if ( IsModule( name, "MeshRotation" ) )
    {
        // as the rotation module of the sprites: Cascade rotates in turns, the particle system in degrees; the three turns are about the mesh axes
        TCurve turns[ 3 ];
        if ( ReadSpawnVector( properties, "StartRotation", turns ) )
        {
            out.startRotation3D = true;
            turns[ 0 ].Scale( 360.0f ); turns[ 1 ].Scale( 360.0f ); turns[ 2 ].Scale( 360.0f );
            out.startRotationX = turns[ 0 ];
            out.startRotationY = turns[ 1 ];
            out.startRotation = turns[ 2 ];
        }
        return;
    }
    if ( IsModule( name, "MeshRotationRate" ) )
    {
        TCurve rate[ 3 ];
        if ( ReadSpawnVector( properties, "StartRotationRate", rate ) )
        {
            out.angularVelocity3D = true;
            rate[ 0 ].Scale( 360.0f ); rate[ 1 ].Scale( 360.0f ); rate[ 2 ].Scale( 360.0f );
            out.angularVelocityX = rate[ 0 ];
            out.angularVelocityY = rate[ 1 ];
            out.angularVelocity = rate[ 2 ];
        }
        return;
    }
    if ( IsModule( name, "MeshMaterial" ) )
    {
        const UInt32 count = properties.GetCount( "MeshMaterials" );
        for ( UInt32 m=0; m<count; ++m )
            m_meshMaterialPaths.push_back( properties.GetString( "MeshMaterials/" + CORE::UInt32ToString( m ) ) );
        return;
    }
    if ( IsModule( name, "AccelerationConstant" ) )
    {
        out.gravity[ 0 ] += (Float32) properties.GetComponent( "Acceleration", "x" );
        out.gravity[ 1 ] += (Float32) properties.GetComponent( "Acceleration", "y" );
        out.gravity[ 2 ] += (Float32) properties.GetComponent( "Acceleration", "z" );
        return;
    }
    if ( IsModule( name, "Acceleration" ) )
    {
        TCurve acceleration[ 3 ];
        if ( ReadVector( properties, "Acceleration", acceleration ) )
        {
            for ( UInt32 c=0; c<3; ++c )
                out.gravity[ c ] += acceleration[ c ].GetAverage();
            if ( !acceleration[ 0 ].IsConstant() || !acceleration[ 1 ].IsConstant() || !acceleration[ 2 ].IsConstant() )
                m_notes.push_back( "the acceleration varies: its mean is carried as a constant" );
        }
        return;
    }
    if ( IsModule( name, "AccelerationDrag" ) )
    {
        TCurve drag;
        if ( ReadFloat( properties, "DragCoefficientRaw", drag ) )
            out.drag = drag;
        return;
    }
    if ( IsModule( name, "SubUV" ) )
    {
        TCurve index;
        if ( ReadFloat( properties, "SubImageIndex", index ) && m_subImages > 1 )
        {
            // an image index over the life of the particle: 0..N images over the 0..1 of the frames
            out.textureSheet.enabled = true;
            out.textureSheet.frameOverTime = index;
            out.textureSheet.frameOverTime.Scale( 1.0f / (Float32) m_subImages );
            out.textureSheet.startFrame = TCurve( 0.0f );
        }
        else
        if ( m_subImages <= 1 )
            m_notes.push_back( "the SubUV module has no sub images in the required module: it is not carried" );
        return;
    }
    if ( IsModule( name, "SubUVMovie" ) )
    {
        TCurve rate;
        out.textureSheet.enabled = m_subImages > 1;
        if ( ReadFloat( properties, "FrameRate", rate ) )
            out.textureSheet.fps = rate.GetAverage();
        m_notes.push_back( "the SubUV movie plays its frames at a rate in time instead of by the lifetime of the particle" );
        return;
    }
    if ( IsModule( name, "Light" ) )
    {
        m_light = true;
        TCurve scale;
        if ( ReadFloat( properties, "RadiusScale", scale ) )
            m_lightRadiusScale = scale.GetAverage();
        m_notes.push_back( "the lights of the particles are one light at the emitter: the colour scale over life, the brightness and the exponent are not carried" );
        return;
    }
    if ( IsModule( name, "Orbit" ) )
    {
        MapOrbit( properties, out );
        return;
    }
    if ( IsModule( name, "CollisionGPU" ) )
    {
        out.collision.enabled = true;
        out.collision.world = true;
        TCurve resilience;
        if ( ReadFloat( properties, "Resilience", resilience ) )
            out.collision.bounce = resilience.GetAverage();
        out.collision.dampen = (Float32) properties.GetDouble( "Friction", 0.0 );
        return;
    }
    if ( IsModule( name, "Collision" ) )
    {
        out.collision.enabled = true;
        out.collision.world = true;
        TCurve damping[ 3 ];
        if ( ReadVector( properties, "DampingFactor", damping ) )
            out.collision.bounce = damping[ 2 ].GetAverage();
        m_notes.push_back( "the collision of the particles is a collision with the scene: its collision count and the kill on collision are not carried" );
        return;
    }
    if ( IsModule( name, "PivotOffset" ) )
    {
        out.renderer.pivot[ 0 ] = (Float32) properties.GetComponent( "PivotOffset", "x" );
        out.renderer.pivot[ 1 ] = (Float32) properties.GetComponent( "PivotOffset", "y" );
        return;
    }
    m_unmapped.push_back( name );
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapTypeData( const CUnrealCascade::SEmitter& emitter, TSystem& out )
{GUCEF_TRACE;

    const CORE::CString& typeData = emitter.typeDataClass;
    if ( typeData.IsNULLOrEmpty() )
        return;
    if ( Contains( typeData, "Gpu" ) )
        m_notes.push_back( "the emitter simulates on the GPU in Unreal: its particles are simulated as the particles of the CPU" );
    else
    if ( Contains( typeData, "Mesh" ) )
    {
        out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_MESH;
    }
    else
    if ( Contains( typeData, "Ribbon" ) || Contains( typeData, "AnimTrail" ) || Contains( typeData, "Beam" ) )
    {
        out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_RIBBON;
        out.textureSheet.enabled = false;
        m_notes.push_back( "the emitter of the type " + typeData + " is drawn as a ribbon through its particles" );
    }
    else
        m_notes.push_back( "the type data " + typeData + " is not carried: the emitter is a sprite emitter" );
}

/*-------------------------------------------------------------------------*/

void
CMapper::MapMeshTypeData( const CUnrealObjectProperties& typeData, const CUnrealCascade::SEmitter& emitter, const CORE::CString& subject, Int32 emitterMaterial,
                          CUnrealParticleMeshCache& meshCache, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene,
                          ASSETCONVERTER::CConversionReport& report, TSystem& out )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetParticleSystem::SMeshEntry TEntry;
    GUCEF::vector< Int32 > slotMaterials;
    const Int32 mesh = meshCache.GetMesh( m_package, typeData.GetString( "Mesh" ), 0, subject, &slotMaterials );
    out.meshParticles.meshes.clear();
    if ( mesh < 0 )
    {
        m_notes.push_back( "the mesh of the mesh emitter cannot be made: the particles are drawn as billboards" );
        out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_BILLBOARD;
        return;
    }
    TEntry entry;
    entry.mesh = mesh;
    // the pre-rotation of the mesh, in degrees
    CUnrealNiagaraMeshRenderer::RotatorToQuaternion( (Float32) typeData.GetDouble( "Pitch", 0.0 ), (Float32) typeData.GetDouble( "Yaw", 0.0 ), (Float32) typeData.GetDouble( "Roll", 0.0 ), entry.rotation );
    out.meshParticles.meshes.push_back( entry );
    out.renderer.mesh = mesh;

    // the materials: the material of the emitter when it overrides those of the mesh, else a ParticleModuleMeshMaterial, else the mesh's own
    GUCEF::vector< Int32 > materials;
    const size_t subMeshes = scene.m_meshes[ (size_t) mesh ].subMeshes.size();
    if ( typeData.GetBool( "bOverrideMaterial", false ) )
        materials.assign( subMeshes, emitterMaterial );
    else
    if ( !m_meshMaterialPaths.empty() )
    {
        for ( size_t m=0; m<subMeshes; ++m )
        {
            const CORE::CString& path = m_meshMaterialPaths[ m < m_meshMaterialPaths.size() ? m : m_meshMaterialPaths.size() - 1 ];
            materials.push_back( path.IsNULLOrEmpty() || path.Equals( "None", false ) ? -1 : CUnrealMaterialImporter::AddMaterialOfPath( path, emitter.name + "_mesh" + CORE::UInt32ToString( (UInt32) m ), resolver, scene, report ) );
        }
    }
    out.meshParticles.overrideMaterials = materials;
    out.renderer.material = emitterMaterial;
    for ( size_t m=0; m<materials.size(); ++m )
        if ( materials[ m ] >= 0 )
        {
            out.renderer.material = materials[ m ];
            break;
        }
    if ( out.renderer.material < 0 )
        for ( size_t m=0; m<slotMaterials.size(); ++m )
            if ( slotMaterials[ m ] >= 0 )
            {
                out.renderer.material = slotMaterials[ m ];
                break;
            }

    // the facing: the X axis of the mesh towards the camera, with the axis lock of the module
    const CORE::CString alignment = typeData.GetString( "MeshAlignment" );
    const CORE::CString facingOption = typeData.GetString( "CameraFacingOption" );
    const CORE::CString lockOption = typeData.GetString( "AxisLockOption" );
    const bool lockedAlignment = Contains( alignment, "LockedAxis" );
    const bool cameraFacing = typeData.GetBool( "bCameraFacing", false ) || lockedAlignment;
    out.meshParticles.facingAxis[ 0 ] = 1.0f; out.meshParticles.facingAxis[ 1 ] = 0.0f; out.meshParticles.facingAxis[ 2 ] = 0.0f;
    out.meshParticles.upAxis[ 0 ] = 0.0f; out.meshParticles.upAxis[ 1 ] = 0.0f; out.meshParticles.upAxis[ 2 ] = 1.0f;
    if ( cameraFacing )
    {
        out.meshParticles.facing = ASSETCONVERTER::PARTICLEMESHFACING_CAMERAPOSITION;
        out.meshParticles.lockedAxisSpace = ASSETCONVERTER::PARTICLESPACE_WORLD;
        Float32 axis[ 3 ] = { 0.0f, 0.0f, 0.0f };
        bool locked = false;
        if ( Contains( facingOption, "XAxisFacing_ZUp" ) )                    { axis[ 2 ] = 1.0f; locked = true; }
        else if ( Contains( facingOption, "XAxisFacing_NegativeZUp" ) )       { axis[ 2 ] = -1.0f; locked = true; }
        else if ( Contains( facingOption, "XAxisFacing_YUp" ) )               { axis[ 1 ] = 1.0f; locked = true; }
        else if ( Contains( facingOption, "XAxisFacing_NegativeYUp" ) )       { axis[ 1 ] = -1.0f; locked = true; }
        else if ( !facingOption.IsNULLOrEmpty() && !Contains( facingOption, "XAxisFacing_NoUp" ) )
            m_notes.push_back( "the camera facing option " + facingOption + " of the mesh emitter is not carried: the mesh faces the camera with its X axis" );
        if ( !locked && ( lockedAlignment || Contains( facingOption, "LockedAxis" ) ) )
        {
            // an axis lock of the module; none locks X (documented: EPAL_NONE is treated as EPAL_X)
            if ( Contains( lockOption, "ROTATE" ) )
                m_notes.push_back( "the axis lock " + lockOption + " of the mesh emitter turns the particles about the axis: it is not carried" );
            else
            {
                const bool negative = Contains( lockOption, "NEGATIVE" );
                const UInt32 component = Contains( lockOption, "_Y" ) ? 1 : ( Contains( lockOption, "_Z" ) ? 2 : 0 );
                axis[ component ] = negative ? -1.0f : 1.0f;
                locked = true;
            }
        }
        if ( locked )
        {
            out.meshParticles.lockedAxisEnabled = true;
            for ( UInt32 c=0; c<3; ++c )
                out.meshParticles.lockedAxis[ c ] = axis[ c ];
        }
    }
    else
    if ( !lockOption.IsNULLOrEmpty() && !Contains( lockOption, "NONE" ) )
        m_notes.push_back( "the axis lock " + lockOption + " of the mesh emitter is not carried: the mesh keeps its orientation" );
    // the size of the particles is the scale of the mesh (1: its own size): the system holds centimetres, a factor of 1 is 100 of them
    out.meshParticles.scaleMin[ 0 ] = out.meshParticles.scaleMin[ 1 ] = out.meshParticles.scaleMin[ 2 ] = 1.0f;
    out.meshParticles.scaleMax[ 0 ] = out.meshParticles.scaleMax[ 1 ] = out.meshParticles.scaleMax[ 2 ] = 1.0f;
    const Float32 sizeX = out.startSize.GetAverage();
    if ( out.startSize3D && sizeX > 1e-6f )
    {
        const Float32 ratios[ 3 ] = { 1.0f, out.startSizeY.GetAverage() / sizeX, out.startSizeZ.GetAverage() / sizeX };
        for ( UInt32 c=0; c<3; ++c )
            out.meshParticles.scaleMin[ c ] = out.meshParticles.scaleMax[ c ] = ratios[ c ];
        out.meshParticles.scaleUniform = false;
        m_notes.push_back( "the start size of the mesh emitter differs per axis: the ratios of the mean sizes scale the three axes" );
    }
    out.startSize3D = false;
    out.startSize.Scale( 100.0f );
    if ( out.sizeOverLifetimeSeparate )
        m_notes.push_back( "the size over the lifetime of the mesh emitter differs per axis: the curve of X scales the three axes" );
}

/*-------------------------------------------------------------------------*/

void
CMapper::Finish( TSystem& out )
{GUCEF_TRACE;

    // a particle without a lifetime never ages: its curves over life stay at their start
    if ( !m_haveLifetime || out.startLifetime.GetMaximum() <= 0.0f )
    {
        out.startLifetime = TCurve( ENDLESS_LIFETIME );
        m_notes.push_back( "the particles have no lifetime: in Unreal they never age and live until the emitter stops, they are given a lifetime of " + CORE::FloatToString( ENDLESS_LIFETIME ) + " seconds" );
    }

    // the particle budget: what the rate and the bursts keep alive at most
    const Float32 lifetime = out.startLifetime.GetMaximum();
    Float32 alive = out.rateOverTime.GetMaximum() * lifetime;
    for ( size_t b=0; b<out.bursts.size(); ++b )
        alive += out.bursts[ b ].count.GetMaximum();
    out.maxParticles = (UInt32) ( alive * 1.25f ) + 8;
    if ( out.maxParticles > MAX_PARTICLES )
        out.maxParticles = MAX_PARTICLES;
    if ( !out.bursts.empty() && out.rateOverTime.IsZero() )
        out.explosiveness = 1.0f;

    if ( !m_unmapped.empty() )
    {
        CORE::CString text = "modules without a counterpart: ";
        for ( size_t u=0; u<m_unmapped.size(); ++u )
            text += ( 0 == u ? "" : ", " ) + m_unmapped[ u ];
        m_notes.push_back( text );
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealCascadeConverter::AddToScene( CUnrealPackage& package, const CUnrealCascade& cascade, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode, CIUnrealOodleProvider* provider )
{GUCEF_TRACE;

    if ( cascade.emitters.empty() )
    {
        report.AddSkipped( SourceName, cascade.name, "The particle system has no emitters" );
        return false;
    }

    CUnrealExportPropertyCache cache;
    CUnrealParticleMeshCache meshCache( resolver, provider, scene, report );
    scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
    rootNode = scene.AddNode( cascade.name );
    UInt32 converted = 0;

    for ( size_t e=0; e<cascade.emitters.size(); ++e )
    {
        const CUnrealCascade::SEmitter& emitter = cascade.emitters[ e ];
        const CORE::CString subject = cascade.name + "/" + emitter.name;
        if ( !emitter.enabled )
        {
            report.AddSkipped( SourceName, subject, "the emitter is disabled in its level of detail 0" );
            continue;
        }
        const CORE::CDataNode* requiredRoot = emitter.requiredExport >= 0 ? cache.Get( package, emitter.requiredExport ) : GUCEF_NULL;
        if ( GUCEF_NULL == requiredRoot )
        {
            report.AddSkipped( SourceName, subject, "the emitter has no required module that can be read" );
            continue;
        }
        const CUnrealObjectProperties required( *requiredRoot );

        CORE::CString::StringVector notes;
        CMapper mapper( package, cache, notes );
        TSystem out;
        mapper.MapRequired( cascade, emitter, required, out );

        const CORE::CDataNode* spawnRoot = emitter.spawnExport >= 0 ? cache.Get( package, emitter.spawnExport ) : GUCEF_NULL;
        if ( GUCEF_NULL != spawnRoot )
            mapper.MapSpawn( CUnrealObjectProperties( *spawnRoot ), "Rate", "RateScale", true, out );
        else
            mapper.MapSpawn( required, "SpawnRate", "SpawnRateScale", false, out );
        for ( size_t m=0; m<emitter.modules.size(); ++m )
        {
            if ( !emitter.modules[ m ].enabled )
                continue;
            mapper.MapModule( emitter.modules[ m ], out );
        }
        mapper.MapTypeData( emitter, out );
        mapper.Finish( out );

        // the material of the emitter, with its textures
        const Int32 materialReference = required.GetInt32( "Material", 0 );
        CORE::CString materialPath;
        if ( materialReference < 0 && (size_t) ( -materialReference - 1 ) < package.GetImports().size() )
            materialPath = package.GetImportPath( (UInt32) ( -materialReference - 1 ) );
        else
        if ( materialReference > 0 && (size_t) ( materialReference - 1 ) < package.GetExports().size() )
            materialPath = package.GetExportPath( (UInt32) ( materialReference - 1 ) );
        if ( !materialPath.IsNULLOrEmpty() )
        {
            const Int32 material = CUnrealMaterialImporter::AddMaterialOfPath( materialPath, emitter.name, resolver, scene, report );
            out.renderer.material = material;
            if ( material >= 0 )
                ApplyBlend( scene, material, out );
        }
        else
        if ( ASSETCONVERTER::PARTICLERENDER_MESH != out.renderer.mode )
            notes.push_back( "the emitter has no material: the particles are drawn with a default material" );

        // the mesh of a mesh emitter
        if ( ASSETCONVERTER::PARTICLERENDER_MESH == out.renderer.mode )
        {
            const CORE::CDataNode* typeRoot = emitter.typeDataExport >= 0 ? cache.Get( package, emitter.typeDataExport ) : GUCEF_NULL;
            if ( GUCEF_NULL == typeRoot )
            {
                notes.push_back( "the type data of the mesh emitter cannot be read: the particles are drawn as billboards" );
                out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_BILLBOARD;
            }
            else
            {
                mapper.MapMeshTypeData( CUnrealObjectProperties( *typeRoot ), emitter, subject, out.renderer.material, meshCache, resolver, scene, report, out );
                if ( out.renderer.material >= 0 && ASSETCONVERTER::PARTICLERENDER_MESH == out.renderer.mode )
                    ApplyBlend( scene, out.renderer.material, out );
            }
        }

        const UInt32 node = scene.AddNode( emitter.name, (Int32) rootNode );
        scene.m_particleSystems.push_back( out );
        scene.m_nodes[ node ].particleSystem = (Int32) scene.m_particleSystems.size() - 1;
        UInt32 drawn = 1;

        // the light of the particles is one light at the emitter
        if ( mapper.m_light )
        {
            TSystem light = out;
            light.renderer.mode = ASSETCONVERTER::PARTICLERENDER_LIGHT;
            const Float32 size = out.startSize.GetAverage();
            light.renderer.lightRadius = ( size > 0.0f ? size : DEFAULT_LIGHT_RADIUS ) * mapper.m_lightRadiusScale;
            const UInt32 lightNode = scene.AddNode( emitter.name + "_light", (Int32) rootNode );
            scene.m_particleSystems.push_back( light );
            scene.m_nodes[ lightNode ].particleSystem = (Int32) scene.m_particleSystems.size() - 1;
            ++drawn;
        }

        ++converted;
        report.AddInfo( SourceName, subject, "Cascade emitter: " + CORE::UInt32ToString( (UInt32) emitter.modules.size() ) + " modules, " + CORE::UInt32ToString( drawn ) + " particle system(s)" );
        for ( size_t n=0; n<notes.size(); ++n )
            report.AddApproximation( SourceName, subject, notes[ n ] );
    }

    if ( 0 == converted )
    {
        report.AddSkipped( SourceName, cascade.name, "no emitter of the particle system can be drawn" );
        return false;
    }
    return true;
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
