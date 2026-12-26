/*
 *  assetpluginUNREAL: Converts a Niagara system into particle systems of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#include "assetpluginUNREAL_CUnrealNiagaraMeshRenderer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#include "assetpluginUNREAL_CUnrealEngineMeshes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H ? */

#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#include "assetpluginUNREAL_CUnrealNiagaraGasConverter.h"
#include "assetpluginUNREAL_CUnrealNiagaraSystemConverter.h"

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
static const Float32 ENDLESS_DURATION = 1000.0f;       /**< a loop longer than this plays for ever */
static const Float32 NIAGARA_SPRITE_SIZE = 50.0f;       /**< the sprite size Niagara gives a particle whose modules set none, in centimetres */
static const Float32 DEFAULT_SPRITE_SIZE = 10.0f;      /**< the sprite size of a particle no module sets, in centimetres */
static const Float32 DEFAULT_RIBBON_WIDTH = 1.0f;      /**< the ribbon width of a particle no module sets, in centimetres */
static const Float32 WIND_RESPONSE = 1.0f;             /**< how fast a velocity takes the wind of WindForce, per second */
static const Float32 AERODYNAMIC_DRAG = 1.0f;          /**< the drag coefficient of AerodynamicDrag when it is not set */
static const Float32 AIR_DENSITY = 1.225e-6f;          /**< the density of air in kilograms per cubic centimetre */
static const Float32 PARTICLE_MASS = 1.0f;             /**< the mass of a particle no module sets, in kilograms */
static const Float32 DEFAULT_LIGHT_RADIUS = 100.0f;    /**< Particles.LightRadius of the light renderer when no module sets it, in centimetres */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CUnrealNiagaraValue V;

/*-------------------------------------------------------------------------*/

/**
 *  Drops the finding of the material mapper that a blend mode has no counterpart in a material: the particle renderer
 *  draws additive and modulating materials with that blend (CUnrealMaterialMapper reports "the blend mode ... has no
 *  counterpart").
 */
static void
DropBlendModeNote( ASSETCONVERTER::CConversionReport& report, const CORE::CString& materialName, const CORE::CString& blendMode )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReportEntry* entry = report.GetCurrentEntry();
    if ( GUCEF_NULL == entry )
        return;
    const CORE::CString note = "the blend mode " + blendMode + " has no counterpart";
    ASSETCONVERTER::CConversionReportEntry::TItemVector& items = entry->items;
    for ( size_t i=items.size(); i>0; --i )
    {
        const ASSETCONVERTER::CConversionReportItem& item = items[ i-1 ];
        if ( ASSETCONVERTER::REPORTITEM_APPROXIMATION == item.kind && materialName == item.subject && 0 == item.message.HasSubstr( note ) )
            items.erase( items.begin() + (std::ptrdiff_t) ( i-1 ) );
    }
}

/*-------------------------------------------------------------------------*/

/** The blend mode of the particles from the blend mode of the material; the renderer draws additive and modulating materials with that blend */
static void
ApplyMaterialBlend( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, Int32 material, ASSETCONVERTER::CAssetParticleSystem& out )
{GUCEF_TRACE;

    const CORE::CString blend = scene.m_materials[ (size_t) material ].m_source.properties.GetAttributeValue( "blendMode" ).AsString( CORE::CString::Empty, true );
    if ( "BLEND_Additive" == blend )
        out.renderer.blendMode = ASSETCONVERTER::PARTICLEBLEND_ADDITIVE;
    else
    if ( "BLEND_Modulate" == blend )
        out.renderer.blendMode = ASSETCONVERTER::PARTICLEBLEND_MULTIPLY;
    else
        out.renderer.blendMode = ASSETCONVERTER::PARTICLEBLEND_ALPHA;
    if ( "BLEND_Additive" == blend || "BLEND_Modulate" == blend )
        DropBlendModeNote( report, scene.m_materials[ (size_t) material ].m_name, blend );
}

/*-------------------------------------------------------------------------*/

/** The particle attribute a binding of a renderer reads ("Particles.LightColor"), empty when the binding is not there */
static CORE::CString
BoundAttributeOf( const CORE::CDataNode* rendererProperties, const char* binding )
{GUCEF_TRACE;

    const CORE::CDataNode* node = GUCEF_NULL != rendererProperties ? rendererProperties->FindChild( binding ) : GUCEF_NULL;
    const CORE::CDataNode* variable = GUCEF_NULL != node ? node->FindChild( "ParamMapVariable" ) : GUCEF_NULL;
    if ( GUCEF_NULL == variable )
        return CORE::CString::Empty;
    const CORE::CString name = variable->GetAttributeValue( "name" ).AsString();
    return "None" == name ? CORE::CString::Empty : name;
}
typedef ASSETCONVERTER::CAssetParticleSystem TSystem;

/** The context of the mapping of one emitter: the reader, the notes, and the modules that were mapped */
class CMapping
{
    public:

    const CUnrealNiagaraEmitterReader& emitter;
    CORE::CString::StringVector& notes;
    mutable V meshStart;            /**< the mesh scale at the spawn (x, y, z) */
    mutable bool meshScaleUniform;  /**< one random factor for the three axes */
    mutable V meshOverLife;         /**< the scale of the mesh scale over the age */
    mutable bool meshOverLifeSet;
    mutable TSystem meshAxes;       /**< what the mesh modules say: the rotation of the meshes and their index */
    mutable V ribbonWidth;          /**< the ribbon width at the spawn */
    mutable V ribbonOverLife;       /**< the scale of the ribbon width over the age */
    mutable bool ribbonOverLifeSet;
    mutable bool vortexVelocitySet;     /**< a velocity vortex (NMS_VortexVelocity) is waiting for the spawn radius of the emitter */
    mutable V vortexVelocityAmount;     /**< its velocity, centimetres per second */
    mutable V vortexVelocityAxis;       /**< its axis */
    mutable CORE::CString vortexVelocityModule;

    CMapping( const CUnrealNiagaraEmitterReader& reader, CORE::CString::StringVector& out )
        : emitter( reader )
        , notes( out )
        , meshStart( V::Scalar( 1.0f ) )
        , meshScaleUniform( true )
        , meshOverLife( V::Scalar( 1.0f ) )
        , meshOverLifeSet( false )
        , ribbonWidth( V::Scalar( DEFAULT_RIBBON_WIDTH ) )
        , ribbonOverLife( V::Scalar( 1.0f ) )
        , ribbonOverLifeSet( false )
        , vortexVelocitySet( false )
        , vortexVelocityAmount( V::Scalar( 0.0f ) )
        , vortexVelocityAxis( V::Scalar( 0.0f ) )
        , vortexVelocityModule()
    {
    }

    /** The value of an input; a value that is not known is noted and gives the fallback */
    V Get( const CUnrealNiagaraEmitterReader::SModule& module, const CORE::CString& input, const V& fallback ) const
    {
        if ( !emitter.HasInput( module.functionName, input ) )
            return fallback;
        V value = emitter.GetInput( module.functionName, input );
        if ( !value.known )
        {
            notes.push_back( module.functionName + "." + input + " is not known (" + value.note + "): " + fallback.ToString() + " is used" );
            return fallback;
        }
        if ( !value.note.IsNULLOrEmpty() )
            notes.push_back( module.functionName + "." + input + ": " + value.note );
        return value;
    }

    Int32 Switch( const CUnrealNiagaraEmitterReader::SModule& module, const CORE::CString& input, Int32 fallback ) const
    {
        const Int32 value = emitter.GetEnumSwitch( module.functionName, input );
        return value < 0 ? fallback : value;
    }

    bool Flag( const CUnrealNiagaraEmitterReader::SModule& module, const CORE::CString& input, bool fallback ) const
    {
        const CORE::CString value = emitter.GetSwitch( module.functionName, input );
        if ( value.IsNULLOrEmpty() )
            return fallback;
        return value.Equals( "true", false );
    }
};

/*-------------------------------------------------------------------------*/

V
RandomBetween( const V& low, const V& high )
{GUCEF_TRACE;

    V range = V::Combine( low, high, V::OPERATION_MINIMUM );
    const V upper = V::Combine( low, high, V::OPERATION_MAXIMUM );
    for ( size_t i=0; i<range.high.size() && i<upper.high.size(); ++i )
        range.high[ i ] = upper.high[ i ];
    return range;
}

/*-------------------------------------------------------------------------*/

/** A linear colour channel in sRGB, as the particle model holds colours; values above 1 (HDR) follow the same curve */
Float32
LinearToSrgb( Float32 value )
{
    if ( value <= 0.0031308f )
        return value * 12.92f;
    return (Float32) ( 1.055 * pow( (double) value, 1.0 / 2.4 ) - 0.055 );
}

/** The colours of a gradient, which Niagara holds linear, in sRGB; alpha stays as it is */
void
LinearToSrgb( ASSETCONVERTER::CAssetParticleGradient& gradient )
{
    for ( UInt32 c=0; c<3; ++c )
    {
        gradient.colourMin[ c ] = LinearToSrgb( gradient.colourMin[ c ] );
        gradient.colourMax[ c ] = LinearToSrgb( gradient.colourMax[ c ] );
    }
    ASSETCONVERTER::CAssetParticleGradient::SGradient* gradients[ 2 ] = { &gradient.gradientMin, &gradient.gradientMax };
    for ( UInt32 g=0; g<2; ++g )
        for ( size_t k=0; k<gradients[ g ]->colourKeys.size(); ++k )
            for ( UInt32 c=0; c<3; ++c )
                gradients[ g ]->colourKeys[ k ].colour[ c ] = LinearToSrgb( gradients[ g ]->colourKeys[ k ].colour[ c ] );
}

void
RgbToHsv( const Float32 rgb[ 3 ], Float32 hsv[ 3 ] )
{GUCEF_TRACE;

    const Float32 maximum = rgb[ 0 ] > rgb[ 1 ] ? ( rgb[ 0 ] > rgb[ 2 ] ? rgb[ 0 ] : rgb[ 2 ] ) : ( rgb[ 1 ] > rgb[ 2 ] ? rgb[ 1 ] : rgb[ 2 ] );
    const Float32 minimum = rgb[ 0 ] < rgb[ 1 ] ? ( rgb[ 0 ] < rgb[ 2 ] ? rgb[ 0 ] : rgb[ 2 ] ) : ( rgb[ 1 ] < rgb[ 2 ] ? rgb[ 1 ] : rgb[ 2 ] );
    const Float32 delta = maximum - minimum;
    Float32 hue = 0.0f;
    if ( delta > 1e-6f )
    {
        if ( maximum == rgb[ 0 ] )
            hue = ( rgb[ 1 ] - rgb[ 2 ] ) / delta;
        else
        if ( maximum == rgb[ 1 ] )
            hue = 2.0f + ( rgb[ 2 ] - rgb[ 0 ] ) / delta;
        else
            hue = 4.0f + ( rgb[ 0 ] - rgb[ 1 ] ) / delta;
        hue /= 6.0f;
        if ( hue < 0.0f )
            hue += 1.0f;
    }
    hsv[ 0 ] = hue;
    hsv[ 1 ] = maximum > 1e-6f ? delta / maximum : 0.0f;
    hsv[ 2 ] = maximum;
}

/*-------------------------------------------------------------------------*/

void
HsvToRgb( const Float32 hsv[ 3 ], Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    Float32 h = hsv[ 0 ] - std::floor( hsv[ 0 ] );
    h *= 6.0f;
    const Int32 sector = (Int32) h;
    const Float32 f = h - (Float32) sector;
    const Float32 v = hsv[ 2 ], s = hsv[ 1 ];
    const Float32 p = v * ( 1.0f - s ), q = v * ( 1.0f - s * f ), t = v * ( 1.0f - s * ( 1.0f - f ) );
    switch ( sector % 6 )
    {
        case 0: rgb[ 0 ] = v; rgb[ 1 ] = t; rgb[ 2 ] = p; break;
        case 1: rgb[ 0 ] = q; rgb[ 1 ] = v; rgb[ 2 ] = p; break;
        case 2: rgb[ 0 ] = p; rgb[ 1 ] = v; rgb[ 2 ] = t; break;
        case 3: rgb[ 0 ] = p; rgb[ 1 ] = q; rgb[ 2 ] = v; break;
        case 4: rgb[ 0 ] = t; rgb[ 1 ] = p; rgb[ 2 ] = v; break;
        default: rgb[ 0 ] = v; rgb[ 1 ] = p; rgb[ 2 ] = q; break;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The colour of Initialize Particle with the random adjustments of hue, saturation, value and alpha (colour mode 3):
 *  the colours at the low and the high ends of the ranges become the range of the colour
 */
V
AdjustColour( const CMapping& mapping, const CUnrealNiagaraEmitterReader::SModule& module, const V& colour )
{GUCEF_TRACE;

    if ( !colour.known || !colour.IsConstantOverTime() )
        return colour;
    const Float32 one[ 2 ] = { 1.0f, 1.0f };
    const Float32 zero[ 2 ] = { 0.0f, 0.0f };
    const V hue = mapping.Flag( module, "AdjustHue", false ) ? mapping.Get( module, "Hue Shift Range", V::Constant( 2, zero ) ) : V::Constant( 2, zero );
    const V saturation = mapping.Flag( module, "AdjustSaturation", false ) ? mapping.Get( module, "Saturation Range", V::Constant( 2, one ) ) : V::Constant( 2, one );
    const V value = mapping.Flag( module, "AdjustValue", false ) ? mapping.Get( module, "Value Range", V::Constant( 2, one ) ) : V::Constant( 2, one );
    const V alpha = mapping.Flag( module, "AdjustAlpha", false ) ? mapping.Get( module, "Alpha Scale Range", V::Constant( 2, one ) ) : V::Constant( 2, one );
    Float32 ends[ 2 ][ 4 ];
    for ( UInt32 e=0; e<2; ++e )
    {
        const Float32 rgb[ 3 ] = { 0 == e ? colour.GetLow( 0, 0 ) : colour.GetHigh( 0, 0 ), 0 == e ? colour.GetLow( 0, 1 ) : colour.GetHigh( 0, 1 ), 0 == e ? colour.GetLow( 0, 2 ) : colour.GetHigh( 0, 2 ) };
        Float32 hsv[ 3 ];
        RgbToHsv( rgb, hsv );
        hsv[ 0 ] += hue.GetLow( 0, e );
        hsv[ 1 ] *= saturation.GetLow( 0, e );
        hsv[ 2 ] *= value.GetLow( 0, e );
        HsvToRgb( hsv, ends[ e ] );
        ends[ e ][ 3 ] = ( 0 == e ? colour.GetLow( 0, 3 ) : colour.GetHigh( 0, 3 ) ) * alpha.GetLow( 0, e );
    }
    return V::Random( 4, ends[ 0 ], ends[ 1 ] );
}

/*-------------------------------------------------------------------------*/

Float32
Length( const V& vector )
{GUCEF_TRACE;

    const Float32 x = vector.GetAverage( 0 ), y = vector.GetAverage( 1 ), z = vector.GetAverage( 2 );
    return MATH::TFloat32Vector3D( x, y, z ).GetLength();
}

/*-------------------------------------------------------------------------*/

/** A start velocity: the direction of emission, the spread that its random range gives and the speed */
void
SetStartVelocity( TSystem& out, const V& velocity, bool added )
{GUCEF_TRACE;

    const Float32 speed = Length( velocity );
    if ( speed < 1e-4f )
        return;
    Float32 direction[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        direction[ c ] = velocity.GetAverage( c ) / speed;
    // the half angle that the random range spans around the mean
    Float32 half[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        half[ c ] = 0.5f * ( velocity.GetHigh( 0, c ) - velocity.GetLow( 0, c ) );
    const Float32 spread = MATH::TFloat32Vector3D( half[ 0 ], half[ 1 ], half[ 2 ] ).GetLength();
    if ( added && out.startSpeed.GetAverage() > 1e-4f && out.shape.directionMode == ASSETCONVERTER::PARTICLEDIRECTION_FIXED )
    {
        // two linear velocities add up
        Float32 sum[ 3 ];
        const Float32 previous = out.startSpeed.GetAverage();
        for ( UInt32 c=0; c<3; ++c )
            sum[ c ] = out.shape.direction[ c ] * previous + direction[ c ] * speed;
        const Float32 total = MATH::TFloat32Vector3D( sum[ 0 ], sum[ 1 ], sum[ 2 ] ).GetLength();
        if ( total > 1e-4f )
            for ( UInt32 c=0; c<3; ++c )
                out.shape.direction[ c ] = sum[ c ] / total;
        out.startSpeed = ASSETCONVERTER::CAssetParticleCurve( total );
        return;
    }
    out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_FIXED;
    for ( UInt32 c=0; c<3; ++c )
        out.shape.direction[ c ] = direction[ c ];
    out.shape.spreadAngle = MATH::Atan2( spread, speed ).GetDegrees();
    out.startSpeed = ASSETCONVERTER::CAssetParticleCurve::RandomBetween( speed > spread ? speed - spread * 0.5f : speed * 0.5f, speed + spread * 0.5f );
    if ( spread < 1e-4f )
        out.startSpeed = ASSETCONVERTER::CAssetParticleCurve( speed );
}

/*-------------------------------------------------------------------------*/

/** The life cycle of the emitter: Emitter State (self), else the System State of the system */
void
MapLifeCycle( const CMapping& mapping, const CUnrealNiagaraEmitterReader& system, TSystem& out )
{GUCEF_TRACE;

    const CUnrealNiagaraEmitterReader::SModule* state = mapping.emitter.FindModule( "EmitterState" );
    const CUnrealNiagaraEmitterReader* reader = &mapping.emitter;
    if ( GUCEF_NULL != state && 0 == mapping.Switch( *state, "Life Cycle Mode", 1 ) )
    {
        state = system.FindModule( "SystemState" );
        reader = &system;
    }
    if ( GUCEF_NULL == state )
    {
        out.looping = true;
        out.duration = 5.0f;
        return;
    }
    CORE::CString::StringVector ignored;
    CMapping stateMapping( *reader, reader == &mapping.emitter ? mapping.notes : ignored );
    // loop behaviour (ENiagaraLoopBehavior): 0 infinite, 1 multiple (with a Loop Count input), 2 once; loop duration mode: 0 fixed, 1 infinite
    const Int32 behaviour = stateMapping.Switch( *state, "Loop Behavior", 0 );
    const bool endless = 1 == stateMapping.Switch( *state, "Loop Duration Mode", 0 );
    Float32 duration = stateMapping.Get( *state, "Loop Duration", V::Scalar( 5.0f ) ).GetAverage( 0 );
    if ( endless || duration > ENDLESS_DURATION )
        duration = ENDLESS_DURATION;
    out.duration = duration > 0.01f ? duration : 0.01f;
    out.looping = 2 != behaviour || duration >= ENDLESS_DURATION;
    if ( 1 == behaviour )
        mapping.notes.push_back( "the emitter loops " + stateMapping.Get( *state, "Loop Count", V::Scalar( 1.0f ) ).ToString() + " times in the source: it loops for ever" );
    if ( stateMapping.Flag( *state, "UseLoopDelay", false ) )
        out.startDelay = stateMapping.Get( *state, "Loop Delay", V::Scalar( 0.0f ) ).ToCurve( 0 );
}

/*-------------------------------------------------------------------------*/

void
MapInitialize( const CMapping& mapping, const CUnrealNiagaraEmitterReader::SModule& module, TSystem& out )
{GUCEF_TRACE;

    const bool versioned = mapping.emitter.HasInput( module.functionName, "Lifetime Mode" );
    const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };

    // lifetime: 0 direct, 1 random
    if ( versioned && 1 == mapping.Switch( module, "Lifetime Mode", 1 ) )
        out.startLifetime = RandomBetween( mapping.Get( module, "Lifetime Min", V::Scalar( 1.0f ) ), mapping.Get( module, "Lifetime Max", V::Scalar( 1.0f ) ) ).ToCurve( 0 );
    else
        out.startLifetime = mapping.Get( module, "Lifetime", V::Scalar( 1.0f ) ).ToCurve( 0 );

    // colour: 0 unset, 1 direct, 2 random range, 3 direct with random hue, saturation, value and alpha
    const Int32 colourMode = versioned ? mapping.Switch( module, "Color Mode", 1 ) : 1;
    V colour = V::Constant( 4, white );
    if ( 1 == colourMode )
        colour = mapping.Get( module, "Color", colour );
    else
    if ( 2 == colourMode )
        colour = RandomBetween( mapping.Get( module, "Color Minimum", colour ), mapping.Get( module, "Color Maximum", colour ) );
    else
    if ( 3 == colourMode )
        colour = AdjustColour( mapping, module, mapping.Get( module, "Color", colour ) );
    out.startColour = colour.Resize( 4 ).ToGradient();

    // sprite size: 0 unset, 1 random uniform, 2 random non uniform, 3 uniform, 4 non uniform
    const Int32 sizeMode = versioned ? mapping.Switch( module, "Sprite Size Mode", 3 ) : 4;
    V size = V::Scalar( DEFAULT_SPRITE_SIZE );
    switch ( sizeMode )
    {
        case 1: size = RandomBetween( mapping.Get( module, "Uniform Sprite Size Min", size ), mapping.Get( module, "Uniform Sprite Size Max", size ) ); break;
        case 2: size = RandomBetween( mapping.Get( module, "Sprite Size Min", size ), mapping.Get( module, "Sprite Size Max", size ) ); break;
        case 3: size = mapping.Get( module, "Uniform Sprite Size", size ); break;
        case 4: size = mapping.Get( module, "Sprite Size", size ); break;
        default: break;
    }
    out.startSize = size.ToCurve( 0 );
    if ( size.components > 1 && std::fabs( size.GetAverage( 1 ) - size.GetAverage( 0 ) ) > 1e-3f * ( 1.0f + size.GetAverage( 0 ) ) )
    {
        out.startSize3D = true;
        out.startSizeY = size.ToCurve( 1 );
        out.startSizeZ = size.ToCurve( 0 );
    }

    // mesh scale, with the modes of the sprite size
    const Int32 meshMode = versioned ? mapping.Switch( module, "Mesh Scale Mode", 0 ) : 4;
    V meshScale = V::Scalar( 1.0f );
    switch ( meshMode )
    {
        case 1: meshScale = RandomBetween( mapping.Get( module, "Mesh Uniform Scale Min", meshScale ), mapping.Get( module, "Mesh Uniform Scale Max", meshScale ) ); break;
        case 2: meshScale = RandomBetween( mapping.Get( module, "Mesh Scale Min", meshScale ), mapping.Get( module, "Mesh Scale Max", meshScale ) ); break;
        case 3: meshScale = mapping.Get( module, "Mesh Uniform Scale", meshScale ); break;
        case 4: meshScale = mapping.Get( module, "Mesh Scale", meshScale ); break;
        default: break;
    }
    mapping.meshStart = meshScale;
    mapping.meshScaleUniform = 1 == meshMode || 3 == meshMode;

    // the ribbon width (InitializeParticle and InitializeRibbon)
    if ( mapping.emitter.HasInput( module.functionName, "Ribbon Width" ) )
        mapping.ribbonWidth = mapping.Get( module, "Ribbon Width", V::Scalar( DEFAULT_RIBBON_WIDTH ) );

    // sprite rotation: 0 degrees, 1 normalised angle, 2 random degrees, 3 unset
    const Int32 rotationMode = versioned ? mapping.Switch( module, "Sprite Rotation Mode", 3 ) : 0;
    if ( 0 == rotationMode )
        out.startRotation = mapping.Get( module, versioned ? "Sprite Rotation Angle" : "Sprite Rotation", V::Scalar( 0.0f ) ).ToCurve( 0 );
    else
    if ( 1 == rotationMode )
        out.startRotation = V::Combine( mapping.Get( module, "Sprite Rotation Angle", V::Scalar( 0.0f ) ), V::Scalar( 360.0f ), V::OPERATION_MULTIPLY ).ToCurve( 0 );
    else
    if ( 2 == rotationMode )
        out.startRotation = RandomBetween( mapping.Get( module, "Sprite Rotation Angle Min", V::Scalar( 0.0f ) ), mapping.Get( module, "Sprite Rotation Angle Max", V::Scalar( 360.0f ) ) ).ToCurve( 0 );
}

/*-------------------------------------------------------------------------*/

void
MapShape( const CMapping& mapping, const CUnrealNiagaraEmitterReader::SModule& module, TSystem& out )
{GUCEF_TRACE;

    // ShapeLocation primitives: 0 sphere, 1 cylinder, 2 box or plane, 3 torus, 4 ring or disc
    Int32 primitive = 0;
    if ( "SphereLocation" == module.scriptName )
        primitive = 0;
    else
    if ( "CylinderLocation" == module.scriptName )
        primitive = 1;
    else
    if ( "BoxLocation" == module.scriptName )
        primitive = 2;
    else
        primitive = mapping.Switch( module, "Shape Primitive", 0 );
    const bool surface = mapping.Flag( module, "Surface Only", false );
    out.shape.radiusThickness = surface ? 0.0f : 1.0f;
    const V offset = mapping.Get( module, "BoxLocation" == module.scriptName ? "Box Offset" : "Offset", V::Scalar( 0.0f ) ).Resize( 3 );
    for ( UInt32 c=0; c<3; ++c )
        out.shape.position[ c ] = offset.GetAverage( c );
    switch ( primitive )
    {
        case 0:
            out.shape.type = ASSETCONVERTER::PARTICLESHAPE_SPHERE;
            out.shape.radius = mapping.Get( module, "Sphere Radius", V::Scalar( 100.0f ) ).GetAverage( 0 );
            break;
        case 1:
        {
            // a cylinder: the box around it, along Z
            const Float32 radius = mapping.Get( module, "Cylinder Radius", V::Scalar( 100.0f ) ).GetAverage( 0 );
            const Float32 height = mapping.Get( module, "Cylinder Height", V::Scalar( 200.0f ) ).GetAverage( 0 );
            out.shape.type = ASSETCONVERTER::PARTICLESHAPE_CIRCLE;
            out.shape.radius = radius;
            out.shape.boxSize[ 0 ] = radius * 2.0f;
            out.shape.boxSize[ 1 ] = radius * 2.0f;
            out.shape.boxSize[ 2 ] = height;
            if ( height > radius * 0.1f )
                mapping.notes.push_back( "the cylinder of " + module.functionName + " emits from its circle" );
            // the circle lies in the plane of the canonical axis +Y: turn +Y to +Z (Unreal's up)
            out.shape.rotation[ 0 ] = 0.70710678f; out.shape.rotation[ 1 ] = 0.0f; out.shape.rotation[ 2 ] = 0.0f; out.shape.rotation[ 3 ] = 0.70710678f;
            break;
        }
        case 2:
        {
            const V box = mapping.Get( module, "Box Size", V::Scalar( 100.0f ) ).Resize( 3 );
            out.shape.type = ASSETCONVERTER::PARTICLESHAPE_BOX;
            for ( UInt32 c=0; c<3; ++c )
                out.shape.boxSize[ c ] = box.GetAverage( c );
            break;
        }
        case 3:
        {
            out.shape.type = ASSETCONVERTER::PARTICLESHAPE_RING;
            out.shape.radius = mapping.Get( module, "Large Radius", V::Scalar( 100.0f ) ).GetAverage( 0 );
            out.shape.ringRadius = mapping.Get( module, "Handle Radius", V::Scalar( 10.0f ) ).GetAverage( 0 );
            out.shape.rotation[ 0 ] = 0.70710678f; out.shape.rotation[ 1 ] = 0.0f; out.shape.rotation[ 2 ] = 0.0f; out.shape.rotation[ 3 ] = 0.70710678f;
            break;
        }
        default:
        {
            out.shape.type = ASSETCONVERTER::PARTICLESHAPE_CIRCLE;
            out.shape.radius = mapping.Get( module, "Ring Radius", V::Scalar( 100.0f ) ).GetAverage( 0 );
            const Float32 coverage = mapping.Get( module, "Disc Coverage", V::Scalar( 0.0f ) ).GetAverage( 0 );
            out.shape.radiusThickness = coverage;
            out.shape.rotation[ 0 ] = 0.70710678f; out.shape.rotation[ 1 ] = 0.0f; out.shape.rotation[ 2 ] = 0.0f; out.shape.rotation[ 3 ] = 0.70710678f;
            break;
        }
    }
    if ( out.shape.radius < 1e-3f && ASSETCONVERTER::PARTICLESHAPE_BOX != out.shape.type )
        out.shape.type = ASSETCONVERTER::PARTICLESHAPE_POINT;
}

/*-------------------------------------------------------------------------*/

void
MapVelocity( const CMapping& mapping, const CUnrealNiagaraEmitterReader::SModule& module, TSystem& out, bool& haveVelocity )
{GUCEF_TRACE;

    // AddVelocity modes: 0 linear, 1 from a point, 2 in a cone
    Int32 mode = 0;
    if ( "AddVelocityInCone" == module.scriptName )
        mode = 2;
    else
    if ( "AddVelocityFromPoint" == module.scriptName )
        mode = 1;
    else
        mode = mapping.Switch( module, "Velocity Mode", 0 );
    const V scale = mapping.Get( module, "Velocity Speed Scale", V::Scalar( 1.0f ) );
    if ( 0 == mode )
    {
        const V velocity = V::Combine( mapping.Get( module, "Velocity", V::Scalar( 0.0f ) ).Resize( 3 ), scale, V::OPERATION_MULTIPLY );
        if ( !velocity.IsConstantOverTime() )
            mapping.notes.push_back( "the velocity of " + module.functionName + " varies over time: its mean is used" );
        SetStartVelocity( out, velocity, haveVelocity );
        haveVelocity = true;
        return;
    }
    const V speed = V::Combine( mapping.Get( module, "AddVelocity" == module.scriptName ? "Velocity Speed" : "Velocity Strength", V::Scalar( 100.0f ) ), scale, V::OPERATION_MULTIPLY );
    if ( haveVelocity )
        mapping.notes.push_back( "the velocity of " + module.functionName + " replaces the velocity of an earlier module" );
    haveVelocity = true;
    out.startSpeed = speed.ToCurve( 0 );
    if ( 1 == mode )
    {
        out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_OUTWARD;
        return;
    }
    const Float32 zUp[ 3 ] = { 0.0f, 0.0f, 1.0f };
    const V axis = mapping.Get( module, "Cone Axis", V::Constant( 3, zUp ) ).Resize( 3 );
    const Float32 length = Length( axis );
    out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_FIXED;
    for ( UInt32 c=0; c<3; ++c )
        out.shape.direction[ c ] = length > 1e-6f ? axis.GetAverage( c ) / length : zUp[ c ];
    // the cone angle is the full angle of the cone
    out.shape.spreadAngle = 0.5f * mapping.Get( module, "Cone Angle", V::Scalar( 45.0f ) ).GetAverage( 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  A value that the particle update sets over the age, as a start value times a scale over the lifetime: the start
 *  value is the largest mean of the value, the scale the value divided by it
 */
void
SplitOverLife( const V& value, UInt32 component, ASSETCONVERTER::CAssetParticleCurve& start, ASSETCONVERTER::CAssetParticleCurve& overLife )
{GUCEF_TRACE;

    const V part = value.GetComponent( component < value.components ? component : 0 );
    Float32 largest = 0.0f;
    for ( UInt32 s=0; s<part.GetSampleCount(); ++s )
    {
        const Float32 mean = 0.5f * ( part.GetLow( s, 0 ) + part.GetHigh( s, 0 ) );
        if ( std::fabs( mean ) > std::fabs( largest ) )
            largest = mean;
    }
    if ( std::fabs( largest ) < 1e-6f )
        largest = 1.0f;
    start = ASSETCONVERTER::CAssetParticleCurve( largest );
    overLife = V::Combine( part, V::Scalar( largest ), V::OPERATION_DIVIDE ).ToCurve( 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  The attributes a Set Variables module assigns: the attributes of a particle system (colour, size, mesh scale,
 *  rotation, lifetime, velocity) are mapped; the attributes of the effect itself are read where other modules use them.
 *  'unmapped' receives the attributes of the particles that have no counterpart
 */
void
MapAssignments( const CMapping& mapping, const CUnrealNiagaraEmitterReader::SModule& module, bool spawn, TSystem& out, bool& haveVelocity, CORE::CString::StringVector& unmapped )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    mapping.emitter.GetInputNames( module.functionName, names );
    const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    for ( size_t n=0; n<names.size(); ++n )
    {
        CORE::CString target = names[ n ];
        if ( target.IsNULLOrEmpty() || '?' == target[ 0 ] )
            continue;
        if ( '*' == target[ 0 ] )
            target = target.SubstrFromRange( 1, target.Length() );
        if ( "Particles.Color" == target )
        {
            const V colour = mapping.Get( module, target, V::Constant( 4, white ) ).Resize( 4 );
            if ( spawn || colour.IsConstantOverTime() )
                out.startColour = colour.ToGradient();
            else
            {
                out.startColour = ASSETCONVERTER::CAssetParticleGradient::Colour( white );
                out.colourOverLifetimeEnabled = true;
                out.colourOverLifetime = colour.ToGradient();
            }
            continue;
        }
        if ( "Particles.SpriteSize" == target )
        {
            const V size = mapping.Get( module, target, V::Scalar( DEFAULT_SPRITE_SIZE ) );
            if ( spawn || size.IsConstantOverTime() )
            {
                out.startSize = size.ToCurve( 0 );
                out.sizeOverLifetimeEnabled = spawn ? out.sizeOverLifetimeEnabled : false;
            }
            else
            {
                SplitOverLife( size, 0, out.startSize, out.sizeOverLifetime );
                out.sizeOverLifetimeEnabled = true;
                out.sizeOverLifetimeSeparate = false;
            }
            continue;
        }
        if ( "Particles.Scale" == target )
        {
            const V scale = mapping.Get( module, target, V::Scalar( 1.0f ) );
            if ( spawn )
                mapping.meshStart = scale;
            else
            {
                mapping.meshStart = V::Scalar( 1.0f );
                mapping.meshOverLife = scale;
                mapping.meshOverLifeSet = true;
            }
            continue;
        }
        if ( "Particles.MeshOrientation" == target && spawn )
        {
            CUnrealNiagaraMeshRenderer::ApplyOrientationAssignment( mapping.Get( module, target, V::Scalar( 0.0f ) ), mapping.meshAxes, mapping.notes );
            continue;
        }
        if ( "Particles.MeshIndex" == target && spawn )
        {
            CUnrealNiagaraMeshRenderer::ApplyMeshIndex( mapping.Get( module, target, V::Scalar( 0.0f ) ), mapping.meshAxes, mapping.notes );
            continue;
        }
        if ( "Particles.RibbonWidth" == target )
        {
            const V width = mapping.Get( module, target, V::Scalar( DEFAULT_RIBBON_WIDTH ) );
            if ( spawn )
                mapping.ribbonWidth = width;
            else
            {
                mapping.ribbonWidth = V::Scalar( 1.0f );
                mapping.ribbonOverLife = width;
                mapping.ribbonOverLifeSet = true;
            }
            continue;
        }
        if ( "Particles.SpriteRotation" == target && spawn )
        {
            out.startRotation = mapping.Get( module, target, V::Scalar( 0.0f ) ).ToCurve( 0 );
            continue;
        }
        if ( "Particles.Lifetime" == target && spawn )
        {
            out.startLifetime = mapping.Get( module, target, V::Scalar( 1.0f ) ).ToCurve( 0 );
            continue;
        }
        if ( "Particles.Velocity" == target && spawn )
        {
            SetStartVelocity( out, mapping.Get( module, target, V::Scalar( 0.0f ) ).Resize( 3 ), false );
            haveVelocity = true;
            continue;
        }
        if ( 0 == target.HasSubstr( "Particles." ) )
        {
            // the standard attributes that are not carried; the effect's own attributes feed other modules
            static const char* const standard[] = { "Particles.Position", "Particles.Age", "Particles.MeshOrientation", "Particles.SpriteRotation", "Particles.Lifetime",
                                                    "Particles.Velocity", "Particles.SubImageIndex", "Particles.DynamicMaterialParameter", "Particles.SpriteFacing", "Particles.SpriteAlignment",
                                                    "Particles.Mass", "Particles.LightRadius", "Particles.MaterialRandom", GUCEF_NULL };
            for ( UInt32 s=0; GUCEF_NULL != standard[ s ]; ++s )
                if ( target.HasSubstr( standard[ s ] ) == 0 )
                {
                    unmapped.push_back( target + ( spawn ? " at the spawn" : " in the update" ) );
                    break;
                }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
MapUpdateModule( const CMapping& mapping, const CUnrealNiagaraEmitterReader::SModule& module, TSystem& out, bool& mapped )
{GUCEF_TRACE;

    const CORE::CString& name = module.scriptName;
    mapped = true;
    if ( "ScaleColor" == name )
    {
        // scale RGB (with ScaleRGB) and alpha (with ScaleA), or the whole RGBA
        const Float32 one[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        V scale = V::Constant( 4, one );
        if ( mapping.emitter.HasInput( module.functionName, "Scale RGB" ) || mapping.emitter.HasInput( module.functionName, "Scale Alpha" ) )
        {
            GUCEF::vector< V > parts;
            parts.push_back( mapping.Flag( module, "ScaleRGB", true ) ? mapping.Get( module, "Scale RGB", V::Constant( 3, one ) ).Resize( 3 ) : V::Constant( 3, one ) );
            parts.push_back( mapping.Flag( module, "ScaleA", true ) ? mapping.Get( module, "Scale Alpha", V::Scalar( 1.0f ) ) : V::Scalar( 1.0f ) );
            scale = V::Join( parts );
        }
        else
            scale = mapping.Get( module, "Scale RGBA", scale ).Resize( 4 );
        if ( out.colourOverLifetimeEnabled )
            mapping.notes.push_back( "several colour modules over the lifetime: the last one is used" );
        out.colourOverLifetimeEnabled = true;
        out.colourOverLifetime = scale.ToGradient();
        return;
    }
    if ( "Color" == name )
    {
        // sets the colour each frame: it replaces the start colour
        const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        V colour = mapping.Get( module, "Color", V::Constant( 4, white ) ).Resize( 4 );
        const V scaleColour = mapping.Get( module, "Scale Color", V::Scalar( 1.0f ) ).Resize( 3 );
        const V scaleAlpha = mapping.Get( module, "Scale Alpha", V::Scalar( 1.0f ) );
        GUCEF::vector< V > parts;
        parts.push_back( V::Combine( colour.Resize( 3 ), scaleColour, V::OPERATION_MULTIPLY ) );
        parts.push_back( V::Combine( colour.GetComponent( 3 ), scaleAlpha, V::OPERATION_MULTIPLY ) );
        colour = V::Join( parts );
        if ( colour.IsConstantOverTime() )
            out.startColour = colour.ToGradient();
        else
        {
            out.startColour = ASSETCONVERTER::CAssetParticleGradient::Colour( white );
            out.colourOverLifetimeEnabled = true;
            out.colourOverLifetime = colour.ToGradient();
        }
        return;
    }
    if ( "ScaleSpriteSize" == name )
    {
        // modes: 0 uniform, 1 uniform curve, 2 non uniform, 3 non uniform curve
        const Int32 mode = mapping.Switch( module, "Scale Sprite Size Mode", 0 );
        const Float32 one[ 2 ] = { 1.0f, 1.0f };
        V scale = V::Scalar( 1.0f );
        if ( 0 == mode )
            scale = mapping.Get( module, "Uniform Scale Factor", scale );
        else
        if ( 1 == mode )
            scale = V::Combine( mapping.emitter.GetInput( module.functionName, "Uniform Curve Sprite Scale" ).SampleCurve( mapping.emitter.GetInput( module.functionName, "Uniform Curve Index" ) ),
                                mapping.Get( module, "Uniform Curve Scale", V::Scalar( 1.0f ) ), V::OPERATION_MULTIPLY );
        else
        if ( 2 == mode )
            scale = mapping.Get( module, "Scale Factor", V::Constant( 2, one ) );
        else
            scale = V::Combine( mapping.emitter.GetInput( module.functionName, "Non-Uniform Curve Sprite Scale" ).SampleCurve( mapping.emitter.GetInput( module.functionName, "Non-Uniform Curve Index" ) ),
                                mapping.Get( module, "Non-Uniform Curve Scale", V::Constant( 2, one ) ), V::OPERATION_MULTIPLY );
        if ( !scale.known )
        {
            mapping.notes.push_back( "the size scale of " + module.functionName + " is not known (" + scale.note + ")" );
            return;
        }
        out.sizeOverLifetimeEnabled = true;
        out.sizeOverLifetime = scale.ToCurve( 0 );
        if ( scale.components > 1 )
        {
            out.sizeOverLifetimeSeparate = true;
            out.sizeOverLifetimeY = scale.ToCurve( 1 );
            out.sizeOverLifetimeZ = scale.ToCurve( 0 );
        }
        return;
    }
    if ( "ScaleMeshSize" == name )
    {
        const V scale = mapping.Get( module, "Scale Factor", V::Scalar( 1.0f ) );
        mapping.meshOverLife = scale;
        mapping.meshOverLifeSet = true;
        return;
    }
    if ( "ScaleRibbonWidth" == name )
    {
        mapping.ribbonOverLife = mapping.Get( module, "Ribbon Width Scale", V::Scalar( 1.0f ) );
        mapping.ribbonOverLifeSet = true;
        return;
    }
    if ( "Drag" == name )
    {
        if ( mapping.Flag( module, "Use Linear Drag", true ) )
            out.drag = mapping.Get( module, "Drag", V::Scalar( 1.0f ) ).ToCurve( 0 );
        return;
    }
    if ( "WindForce" == name )
    {
        // the velocity takes the wind's at a rate the module derives from its friction mode, which is not read
        const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const V wind = mapping.Get( module, "Wind Speed", V::Constant( 3, zero ) ).Resize( 3 );
        const Float32 scale = mapping.Get( module, "Wind Speed Scale", V::Scalar( 1.0f ) ).GetAverage( 0 );
        for ( UInt32 c=0; c<3; ++c )
            out.windVelocity[ c ] = wind.GetAverage( c ) * scale;
        out.windResponse = WIND_RESPONSE;
        mapping.notes.push_back( "the wind of " + module.functionName + " is a pull to its velocity at " + V::Scalar( WIND_RESPONSE ).ToString() + " per second (its friction and turbulence are not carried)" );
        return;
    }
    if ( "AerodynamicDrag" == name )
    {
        // the drag by the square of the speed: dv/dt = -( density * coefficient * area / ( 2 * mass ) ) * |v| * v, with the
        // area of the mean sprite; the lift and the drag on the rotation of meshes have no counterpart
        if ( mapping.Flag( module, "Use Linear Drag", true ) )
        {
            const Float32 coefficient = mapping.Get( module, "Aerodynamic Drag", V::Scalar( AERODYNAMIC_DRAG ) ).GetAverage( 0 );
            const Float32 size = out.startSize.GetAverage();
            out.quadraticDrag = coefficient > 0.0f ? 0.5f * AIR_DENSITY * coefficient * size * size / PARTICLE_MASS : 0.0f;
        }
        mapping.notes.push_back( "the aerodynamic drag of " + module.functionName + " is a drag by the square of the speed of a 1 kg particle with the area of the mean sprite (its lift and rotational drag are not carried)" );
        return;
    }
    if ( "GravityForce" == name )
    {
        const Float32 down[ 3 ] = { 0.0f, 0.0f, -980.0f };
        const V gravity = mapping.Get( module, "Gravity", V::Constant( 3, down ) ).Resize( 3 );
        for ( UInt32 c=0; c<3; ++c )
            out.gravity[ c ] += gravity.GetAverage( c );
        return;
    }
    if ( "CurlNoiseForce" == name || "VectorNoiseForce" == name )
    {
        out.noise.enabled = true;
        out.noise.strength = mapping.Get( module, "Noise Strength", V::Scalar( 100.0f ) ).ToCurve( 0 );
        out.noise.frequency = mapping.Get( module, "Noise Frequency", V::Scalar( 0.01f ) ).GetAverage( 0 );
        return;
    }
    if ( "PointAttractionForce" == name )
    {
        // pulls towards the attractor: a negative radial acceleration
        out.radialAcceleration = V::Combine( mapping.Get( module, "Attraction Strength", V::Scalar( 100.0f ) ), V::Scalar( -1.0f ), V::OPERATION_MULTIPLY ).ToCurve( 0 );
        mapping.notes.push_back( "the point attraction of " + module.functionName + " is a radial acceleration towards the emitter (its radius, falloff and kill radius are not carried)" );
        return;
    }
    if ( "NMS_VortexVelocity" == name )
    {
        // a velocity around an axis, not an acceleration: the orbit of the particle model is applied once the spawn radius is known
        const Float32 up[ 3 ] = { 0.0f, 0.0f, 1.0f };
        mapping.vortexVelocityAmount = mapping.Get( module, "Velocity Amount", V::Scalar( 0.0f ) );
        mapping.vortexVelocityAxis = mapping.Get( module, "Vortex Axis", V::Constant( 3, up ) ).Resize( 3 );
        mapping.vortexVelocityModule = module.functionName;
        mapping.vortexVelocitySet = true;
        mapped = true;
        return;
    }
    if ( "VortexForce" == name )
    {
        out.tangentialAcceleration = mapping.Get( module, "Vortex Force Amount", V::Scalar( 100.0f ) ).ToCurve( 0 );
        if ( mapping.emitter.HasInput( module.functionName, "Origin Pull Amount" ) )
            out.radialAcceleration = V::Combine( mapping.Get( module, "Origin Pull Amount", V::Scalar( 0.0f ) ), V::Scalar( -1.0f ), V::OPERATION_MULTIPLY ).ToCurve( 0 );
        mapping.notes.push_back( "the vortex of " + module.functionName + " is a tangential acceleration around the emitter axis" );
        return;
    }
    if ( "SpriteRotationRate" == name || "AddRotationalVelocity" == name )
    {
        out.angularVelocity = mapping.Get( module, "Rotation Rate", V::Scalar( 0.0f ) ).ToCurve( 0 );
        return;
    }
    if ( "ScaleVelocity" == name )
    {
        out.speedModifier = mapping.Get( module, "Velocity Scale", V::Scalar( 1.0f ) ).GetComponent( 0 ).ToCurve( 0 );
        return;
    }
    if ( "SolveForcesAndVelocity" == name )
    {
        if ( mapping.Flag( module, "Clamp Velocity", false ) )
        {
            out.limitSpeed = true;
            out.speedLimit = mapping.Get( module, "Speed Limit", V::Scalar( 1000.0f ) ).ToCurve( 0 );
        }
        return;
    }
    if ( "SubUVAnimation" == name )
    {
        out.textureSheet.enabled = true;
        const Float32 loops = mapping.Get( module, "SubUV Loop Count", V::Scalar( 1.0f ) ).GetAverage( 0 );
        out.textureSheet.cycles = loops > 0.0f ? loops : 1.0f;
        if ( mapping.Flag( module, "Random Start Frame", false ) )
            out.textureSheet.startFrame = ASSETCONVERTER::CAssetParticleCurve::RandomBetween( 0.0f, 1.0f );
        return;
    }
    if ( "ParticleState" == name || "EmitterState" == name || "SpawnRate" == name || "SpawnBurst_Instantaneous" == name || "SystemState" == name )
        return;
    if ( "PlayAudio" == name || "PlayPersistentAudio" == name || "UpdatePersistentAudio" == name )
        return;     // a sound emitter of the scene, made by AddSoundEmitters() (with the volume and pitch of UpdatePersistentAudio)
    if ( "CameraOffset" == name || "DynamicMaterialParameters" == name ||
         "ApplyInitialForces" == name || "SpriteFacingAndAlignment" == name || "KillParticles" == name )
    {
        mapped = false;
        return;
    }
    mapped = false;
}


/** What the evaluation of an input over the age of the system needs and learns */
struct STimeInput
{
    CUnrealNiagaraEmitterReader* emitter;
    CORE::CString function;
    CORE::CString input;
    CORE::CString fadeParameter;        /**< the output parameter of a deactivation fade module; empty: none */
    bool overParticleAge;               /**< the input also changes over the age of the particle: its mean is used */
    bool random;                        /**< the input is random: its lower value is used */
    CORE::CString note;                 /**< why the input is not known */

    STimeInput( void ) : emitter( GUCEF_NULL ), function(), input(), fadeParameter(), overParticleAge( false ), random( false ), note() {}
};

/** TTimeFunction of an input: the value at a system age and a fade value of a deactivation fade */
bool
EvaluateTimeInput( void* context, Float32 systemAge, Float32 fade, Float32& value )
{GUCEF_TRACE;

    STimeInput& in = *static_cast< STimeInput* >( context );
    in.emitter->SetParameterOverride( "Engine.System.Age", V::Scalar( systemAge ) );
    if ( !in.fadeParameter.IsNULLOrEmpty() )
        in.emitter->SetParameterOverride( in.fadeParameter, V::Scalar( fade ) );
    const CUnrealNiagaraValue result = in.emitter->GetInput( in.function, in.input );
    in.emitter->ClearParameterOverrides();
    if ( !result.known )
    {
        in.note = result.note;
        return false;
    }
    if ( result.IsRandom() )
        in.random = true;
    if ( result.IsConstantOverTime() )
    {
        value = result.GetLow( 0, 0 );
        return true;
    }
    in.overParticleAge = true;
    Float32 sum = 0.0f;
    const UInt32 count = result.GetSampleCount();
    for ( UInt32 s=0; s<count; ++s )
        sum += result.GetLow( s, 0 );
    value = count > 0 ? sum / (Float32) count : 0.0f;
    return true;
}

/** The fixed Loop Duration of the module of the reader, 0 when the reader has no such module, the duration is infinite or not known */
Float32
FixedLoopDuration( const CUnrealNiagaraEmitterReader& reader, const char* moduleName )
{GUCEF_TRACE;

    const CUnrealNiagaraEmitterReader::SModule* module = reader.FindModule( moduleName );
    if ( GUCEF_NULL == module || 1 == reader.GetEnumSwitch( module->functionName, "Loop Duration Mode" ) )
        return 0.0f;
    const CUnrealNiagaraValue duration = reader.GetInput( module->functionName, "Loop Duration" );
    return duration.known && duration.GetAverage( 0 ) > 0.0f ? duration.GetAverage( 0 ) : 0.0f;
}

/**
 *  The module of the particle or emitter update scripts that fades a sound out after the effect stops (a module whose
 *  script graph is recognised by CUnrealNiagaraSystemConverter::RecogniseDeactivationFade): its function name, the output
 *  parameter and the fade duration in seconds. False when there is none
 */
bool
FindDeactivationFade( const CUnrealNiagaraEmitterReader& emitter, const CUnrealObjectPathResolver& resolver,
                      CORE::CString& functionName, CORE::CString& outputName, Float32& seconds )
{GUCEF_TRACE;

    const CUnrealNiagaraEmitterReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        const CUnrealNiagaraEmitterReader::SModule& module = modules[ m ];
        if ( "ParticleUpdateScript" != module.usage && "EmitterUpdateScript" != module.usage )
            continue;
        if ( 0 == module.scriptPath.HasSubstr( "/Niagara/" ) )
            continue;
        CORE::CString::StringVector reads, writes;
        CORE::CString output, durationInput;
        if ( !emitter.GetModuleScriptParameters( module, &resolver, reads, writes ) ||
             !CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( reads, writes, output, durationInput ) )
            continue;
        const CUnrealNiagaraValue duration = emitter.GetInput( module.functionName, durationInput );
        if ( !duration.known || duration.IsRandom() || !duration.IsConstantOverTime() || !( duration.GetAverage( 0 ) > 0.0f ) )
            continue;
        functionName = module.functionName;
        outputName = output;
        seconds = duration.GetAverage( 0 );
        return true;
    }
    return false;
}

/** The audio player data interface of a PlayAudio module: the one the module holds, else the one of the emitter in the package */
static Int32
FindAudioPlayer( const CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraEmitterReader::SModule& module )
{GUCEF_TRACE;

    static const char* const AudioPlayerClass = "NiagaraDataInterfaceAudioPlayer";
    const CUnrealPackage* package = emitter.GetPackage();
    if ( GUCEF_NULL == package )
        return -1;
    Int32 index = emitter.FindDataInterface( module.functionName, "Audio Player" );
    if ( index >= 0 && (size_t) index < package->GetExports().size() && AudioPlayerClass == package->GetClassName( package->GetExports()[ (size_t) index ] ) )
        return index;

    // the data interface objects of the package: the one in the object of this emitter, else the only one
    Int32 only = -1;
    UInt32 count = 0;
    for ( size_t e=0; e<package->GetExports().size(); ++e )
    {
        if ( AudioPlayerClass != package->GetClassName( package->GetExports()[ e ] ) )
            continue;
        ++count;
        only = (Int32) e;
        if ( package->GetExportPath( (UInt32) e ).HasSubstr( emitter.GetName() ) >= 0 )
            return (Int32) e;
    }
    return 1 == count ? only : -1;
}

/**
 *  The sound emitters of an emitter: a PlayAudio or PlayPersistentAudio module plays the sound of its audio player data
 *  interface. 'node' is the node of the emitter. Returns the number of sound emitters added.
 */
static UInt32
AddSoundEmitters( CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraEmitterReader& system, const CUnrealNiagaraParameterStore& user, const CORE::CString& subject, Float32 startTime, Int32& node,
                  const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& audioFolder, UInt32 rootNode, const CORE::CString& handleName,
                  ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    UInt32 added = 0;
    const CUnrealNiagaraEmitterReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        const CUnrealNiagaraEmitterReader::SModule& module = modules[ m ];
        if ( "PlayAudio" != module.scriptName && "PlayPersistentAudio" != module.scriptName )
            continue;

        // the user parameter that switches the sound of the system on or off: its default decides
        bool audioOn = true;
        for ( size_t p=0; p<user.GetParameters().size(); ++p )
        {
            const CUnrealNiagaraParameterStore::SParameter& parameter = user.GetParameters()[ p ];
            Float32 value = 1.0f;
            if ( 0 == parameter.name.HasSubstr( "User." ) && parameter.name.HasSubstr( "AudioOn" ) >= 0 && user.GetFloats( parameter.name, 1, &value ) && value < 0.5f )
                audioOn = false;
        }
        if ( !audioOn )
        {
            report.AddInfo( SourceName, subject, "the sound of the emitter is switched off by its user parameter AudioOn: no sound emitter" );
            continue;
        }
        const Int32 playerIndex = FindAudioPlayer( emitter, module );
        const CORE::CDataNode* player = playerIndex >= 0 ? emitter.GetExportProperties( (UInt32) playerIndex ) : GUCEF_NULL;
        const CORE::CString soundPath = GUCEF_NULL != player && GUCEF_NULL != player->FindChild( "SoundToPlay" ) ? CUnrealObjectProperties( *player ).GetString( "SoundToPlay" ) : CORE::CString::Empty;
        if ( soundPath.IsNULLOrEmpty() || soundPath.HasChar( '/' ) < 0 )
        {
            report.AddWarning( SourceName, subject, "the module " + module.functionName + " plays no sound that can be read: the audio player data interface names none" );
            continue;
        }
        if ( audioFolder.IsNULLOrEmpty() )
        {
            report.AddSkipped( SourceName, subject, "the emitter plays the sound " + soundPath + ": there is no intermediate folder to write the audio files to" );
            continue;
        }
        Int32 effect = -1;
        if ( !CUnrealSoundConverter::AddToScene( resolver, soundPath, provider, audioFolder, scene, report, effect ) || effect < 0 )
            continue;

        ASSETCONVERTER::CAssetSoundEmitter sound;
        sound.name = handleName;
        for ( UInt32 suffix=1; ; ++suffix )
        {
            bool taken = false;
            for ( size_t s=0; s<scene.m_soundEmitters.size(); ++s )
                taken = taken || scene.m_soundEmitters[ s ].name == sound.name;
            if ( !taken )
                break;
            sound.name = handleName + "_" + CORE::UInt32ToString( suffix );
        }
        if ( node < 0 )
            node = (Int32) scene.AddNode( handleName, (Int32) rootNode );
        sound.node = node;
        sound.audioEffect = (UInt32) effect;
        sound.startTime = startTime;
        sound.follow = true;
        CORE::CString::StringVector notes;

        // when the module plays: the stage of its script and its "Play Audio" condition
        const bool persistent = "PlayPersistentAudio" == module.scriptName;
        const bool particleScript = 0 == module.usage.HasSubstr( "Particle" );
        const bool spawnScript = module.usage.HasSubstr( "Spawn" ) >= 0;
        bool conditional = false;
        if ( emitter.HasInput( module.functionName, "Play Audio" ) )
        {
            const CUnrealNiagaraValue play = emitter.GetInput( module.functionName, "Play Audio" );
            if ( play.known && !play.IsRandom() && play.IsConstantOverTime() && play.GetAverage( 0 ) < 0.5f )
            {
                report.AddInfo( SourceName, subject, "the module " + module.functionName + " never plays: its Play Audio input is false" );
                continue;
            }
            conditional = !play.known || play.IsRandom() || !play.IsConstantOverTime();
        }
        const Int32 systemIndex = node >= 0 && (size_t) node < scene.m_nodes.size() ? scene.m_nodes[ (size_t) node ].particleSystem : -1;
        if ( particleScript )
        {
            if ( systemIndex < 0 )
                notes.push_back( "the sound plays for the particles of an emitter that draws nothing: those are not simulated, it plays once per start" );
            else
            {
                sound.particleSystem = systemIndex;
                sound.trigger = persistent ? ASSETCONVERTER::SOUNDEMITTERTRIGGER_PERSISTENT : ASSETCONVERTER::SOUNDEMITTERTRIGGER_PER_PARTICLE;
                sound.follow = persistent;
                if ( !spawnScript && conditional )
                    notes.push_back( "the sound plays for a particle when a condition of the particle update script holds: it plays " +
                                     CORE::CString( persistent ? "for the life of each particle" : "at each birth" ) );
                else
                if ( !spawnScript && !persistent )
                    notes.push_back( "the sound plays at every update of each particle in the source: it plays at each birth" );
            }
        }
        else
        {
            if ( systemIndex >= 0 )
                sound.particleSystem = systemIndex;
            if ( !spawnScript && conditional )
                notes.push_back( "the sound plays when a condition of the emitter update script holds: it plays once per start" );
        }

        // volume, pitch and the time into the sound; per particle values over the age of a persistent sound are curves
        const char* const inputs[] = { "Volume", "Pitch", "Start Time" };
        Float32 constants[ 3 ] = { 1.0f, 1.0f, 0.0f };
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( !emitter.HasInput( module.functionName, inputs[ i ] ) )
                continue;
            const CUnrealNiagaraValue value = emitter.GetInput( module.functionName, inputs[ i ] );
            if ( !value.known )
            {
                notes.push_back( CORE::CString( "the " ) + inputs[ i ] + " of the sound is not known (" + value.note + "): the default is used" );
                continue;
            }
            constants[ i ] = value.GetAverage( 0 );
            if ( value.IsRandom() )
                notes.push_back( CORE::CString( "the " ) + inputs[ i ] + " of the sound is random per play in the source: the mean is used" );
            else
            if ( !value.IsConstantOverTime() )
                notes.push_back( CORE::CString( "the " ) + inputs[ i ] + " of the sound changes over time in the source: the mean is used" );
        }
        sound.volume = constants[ 0 ];
        sound.pitch = constants[ 1 ];
        sound.clipStart = constants[ 2 ] > 0.0f ? constants[ 2 ] : 0.0f;
        if ( persistent && ASSETCONVERTER::SOUNDEMITTERTRIGGER_PERSISTENT == sound.trigger )
        {
            const CUnrealNiagaraEmitterReader::SModule* update = emitter.FindModule( "UpdatePersistentAudio" );
            if ( GUCEF_NULL != update )
            {
                const char* const factors[ 2 ][ 2 ] = { { "Volume Factor", "Volume" }, { "Pitch Factor", "Pitch" } };
                AUDIO::TAudioFxCurve* curves[ 2 ] = { &sound.volumeOverAge, &sound.pitchOverAge };
                for ( UInt32 f=0; f<2; ++f )
                {
                    const char* input = emitter.HasInput( update->functionName, factors[ f ][ 0 ] ) ? factors[ f ][ 0 ] :
                                        ( emitter.HasInput( update->functionName, factors[ f ][ 1 ] ) ? factors[ f ][ 1 ] : GUCEF_NULL );
                    if ( GUCEF_NULL == input )
                        continue;
                    const CUnrealNiagaraValue value = emitter.GetInput( update->functionName, input );
                    if ( !value.known )
                    {
                        // an input over the age of the system (Engine.System.Age) is sampled at the tick rate into a curve over seconds
                        STimeInput timeInput;
                        timeInput.emitter = &emitter;
                        timeInput.function = update->functionName;
                        timeInput.input = input;
                        CORE::CString fadeFunction, fadeOutput;
                        Float32 fadeSeconds = 0.0f;
                        const bool isVolume = 0 == f;
                        if ( isVolume && FindDeactivationFade( emitter, resolver, fadeFunction, fadeOutput, fadeSeconds ) )
                            timeInput.fadeParameter = "Output." + fadeFunction + "." + fadeOutput;
                        Float32 horizon = std::max( 1.0f, std::max( FixedLoopDuration( system, "SystemState" ), FixedLoopDuration( emitter, "EmitterState" ) ) );
                        if ( horizon > ENDLESS_DURATION )
                            horizon = ENDLESS_DURATION;
                        AUDIO::TAudioFxCurve& overTime = isVolume ? sound.volumeOverTime : sound.pitchOverTime;
                        bool settled = true;
                        if ( !CUnrealNiagaraSystemConverter::SampleOverSystemAge( &EvaluateTimeInput, &timeInput, horizon, ENDLESS_DURATION, overTime, settled ) )
                        {
                            overTime.Clear();
                            notes.push_back( CORE::CString( "the " ) + input + " of the persistent sound is not known (" + ( timeInput.note.IsNULLOrEmpty() ? value.note : timeInput.note ) + "): it is 1" );
                            continue;
                        }
                        if ( isVolume )
                            sound.volume = 1.0f;
                        else
                            sound.pitch = 1.0f;
                        if ( timeInput.overParticleAge )
                            notes.push_back( CORE::CString( "the " ) + input + " of the persistent sound depends on the age of the system and of the particle in the source: its mean over the particle age is used" );
                        if ( timeInput.random )
                            notes.push_back( CORE::CString( "the " ) + input + " of the persistent sound is random per particle in the source: the lower value is used" );
                        if ( !settled )
                            notes.push_back( CORE::CString( "the " ) + input + " of the sound still changes after " + CORE::FloatToString( ENDLESS_DURATION ) + " s in the source: it holds its value from then on" );
                        if ( !timeInput.fadeParameter.IsNULLOrEmpty() )
                        {
                            GUCEF::vector< Float32 > times;
                            for ( UInt32 k=0; k<overTime.GetKeyCount(); ++k )
                                times.push_back( overTime.GetKey( k ).time );
                            bool separable = true;
                            if ( CUnrealNiagaraSystemConverter::SampleAfterStop( &EvaluateTimeInput, &timeInput, times, fadeSeconds, sound.volumeAfterStop, separable ) )
                            {
                                report.AddInfo( SourceName, subject, "the module " + fadeFunction + " fades the sound out over " + CORE::FloatToString( fadeSeconds ) + " s after the effect stops" );
                                if ( !separable )
                                    notes.push_back( "the fade after the stop depends on the age of the system in the source: the fade at the last time with sound is used" );
                            }
                            else
                                sound.volumeAfterStop.Clear();
                        }
                        continue;
                    }
                    if ( value.IsRandom() )
                        notes.push_back( CORE::CString( "the " ) + input + " of the persistent sound is random per particle in the source: the lower value is used" );
                    if ( CUnrealNiagaraValue::DOMAIN_EMITTER_AGE == value.domain )
                        notes.push_back( CORE::CString( "the " ) + input + " of the persistent sound follows the age of the emitter in the source: it follows the age of the particle" );
                    const UInt32 samples = value.IsConstantOverTime() ? 1 : value.GetSampleCount();
                    for ( UInt32 s=0; s<samples; ++s )
                    {
                        const Float32 t = samples > 1 ? (Float32) s / (Float32) ( samples - 1 ) : 0.0f;
                        const UInt32 key = curves[ f ]->AddKey( t, value.GetLow( s, 0 ) );
                        if ( AUDIO::TAudioFxCurve::INVALID_INDEX != key )
                            curves[ f ]->SetTangentMode( key, MATH::CURVETANGENT_LINEAR );
                    }
                    // the update replaces the factor the play module started the sound with
                    if ( 0 == f )
                        sound.volume = 1.0f;
                    else
                        sound.pitch = 1.0f;
                }
            }
        }

        // the settings of the audio player: attenuation, concurrency and the plays per tick
        const CORE::CDataNode noPlayer( "none" );
        const CUnrealObjectProperties playerValues( GUCEF_NULL != player ? *player : noPlayer );
        const CORE::CString attenuationPath = playerValues.GetString( "Attenuation" );
        if ( !attenuationPath.IsNULLOrEmpty() && attenuationPath.HasChar( '/' ) >= 0 )
        {
            CORE::CDataNode properties( "root" );
            if ( CUnrealSoundConverter::ReadAssetProperties( resolver, attenuationPath, "SoundAttenuation", properties ) )
            {
                const CORE::CDataNode* settings = properties.FindChild( "Attenuation" );
                CORE::CDataNode empty( "Attenuation" );
                CUnrealSoundConverter::ReadAttenuation( GUCEF_NULL != settings ? *settings : empty, sound.attenuation, notes );
                sound.overrideAttenuation = true;
            }
            else
                report.AddWarning( SourceName, subject, "the attenuation " + attenuationPath + " of the audio player cannot be read: the sound has the attenuation of its own settings" );
        }
        const CORE::CString concurrencyPath = playerValues.GetString( "Concurrency" );
        if ( !concurrencyPath.IsNULLOrEmpty() && concurrencyPath.HasChar( '/' ) >= 0 )
        {
            CORE::CDataNode properties( "root" );
            if ( CUnrealSoundConverter::ReadAssetProperties( resolver, concurrencyPath, "SoundConcurrency", properties ) )
            {
                const CORE::CDataNode* settings = properties.FindChild( "Concurrency" );
                CORE::CDataNode empty( "Concurrency" );
                AUDIO::CAudioFxDefinition concurrency;
                CUnrealSoundConverter::ReadConcurrency( GUCEF_NULL != settings ? *settings : empty, concurrency, notes );
                sound.overrideConcurrency = true;
                sound.maxInstances = concurrency.maxInstances;
                sound.resolution = concurrency.resolution;
                if ( concurrency.concurrencyVolumeScale < 1.0f || concurrency.retriggerTime > 0.0f )
                    notes.push_back( "the concurrency of the audio player scales the volume or holds off retriggers in the source: only its limit is carried" );
            }
            else
                report.AddWarning( SourceName, subject, "the concurrency " + concurrencyPath + " of the audio player cannot be read: the sound has the concurrency of its own settings" );
        }
        if ( ASSETCONVERTER::SOUNDEMITTERTRIGGER_PER_PARTICLE == sound.trigger )
            sound.maxPlaysPerUpdate = playerValues.GetBool( "bLimitPlaysPerTick", true ) ? (UInt32) std::max( 0, playerValues.GetInt32( "MaxPlaysPerTick", 10 ) ) : 0;
        if ( playerValues.GetCount( "ParameterNames" ) > 0 )
            notes.push_back( "the audio player passes particle attributes to the sound as parameters in the source: they are not passed" );

        scene.m_soundEmitters.push_back( sound );
        ++added;
        report.AddInfo( SourceName, subject, "the emitter plays the sound " + scene.m_audioEffects[ (size_t) effect ].name + " (" +
                        ASSETCONVERTER::CAssetSoundEmitter::TriggerToString( sound.trigger ) + ")" );
        for ( size_t n=0; n<notes.size(); ++n )
            report.AddApproximation( SourceName, subject, notes[ n ] );
    }
    return added;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CUnrealNiagaraSystemConverter::TickSeconds = 1.0f / 60.0f;

/*-------------------------------------------------------------------------*/

namespace {

/** The largest tolerated distance of a sample to the line of the curve that replaces it */
static const double CURVE_TOLERANCE = 1.0e-4;

/**
 *  Linear keys through the samples at the ticks: from an anchor, the line to a later sample is kept while every sample
 *  between lies within the tolerance of a line through the anchor (the slopes that fit form an interval that shrinks
 *  with each sample); the sample before the first one that does not fit becomes the next key. The last sample is a key,
 *  dropped when it equals the key before it and 'dropLast' is set.
 */
void
SimplifySamples( const GUCEF::vector< Float32 >& times, const GUCEF::vector< Float32 >& values, bool dropLast, AUDIO::TAudioFxCurve& curve )
{GUCEF_TRACE;

    curve.Clear();
    if ( times.empty() )
        return;
    GUCEF::vector< size_t > keys;
    keys.push_back( 0 );
    size_t anchor = 0;
    double lowSlope = -1.0e30, highSlope = 1.0e30;
    for ( size_t i=1; i<times.size(); ++i )
    {
        const double dt = (double) times[ i ] - (double) times[ anchor ];
        if ( !( dt > 0.0 ) )
            continue;
        const double low = ( (double) values[ i ] - CURVE_TOLERANCE - (double) values[ anchor ] ) / dt;
        const double high = ( (double) values[ i ] + CURVE_TOLERANCE - (double) values[ anchor ] ) / dt;
        const double newLow = std::max( lowSlope, low );
        const double newHigh = std::min( highSlope, high );
        if ( newLow <= newHigh )
        {
            lowSlope = newLow;
            highSlope = newHigh;
            continue;
        }
        // sample i does not fit the line: the one before it becomes a key and the anchor
        anchor = i - 1;
        keys.push_back( anchor );
        const double dt2 = (double) times[ i ] - (double) times[ anchor ];
        lowSlope = ( (double) values[ i ] - CURVE_TOLERANCE - (double) values[ anchor ] ) / dt2;
        highSlope = ( (double) values[ i ] + CURVE_TOLERANCE - (double) values[ anchor ] ) / dt2;
    }
    if ( keys.back() != times.size() - 1 )
        keys.push_back( times.size() - 1 );
    if ( dropLast && keys.size() >= 2 && std::fabs( (double) values[ keys[ keys.size() - 1 ] ] - (double) values[ keys[ keys.size() - 2 ] ] ) <= CURVE_TOLERANCE )
        keys.pop_back();
    for ( size_t k=0; k<keys.size(); ++k )
    {
        const UInt32 key = curve.AddKey( times[ keys[ k ] ], values[ keys[ k ] ] );
        if ( AUDIO::TAudioFxCurve::INVALID_INDEX != key )
            curve.SetTangentMode( key, MATH::CURVETANGENT_LINEAR );
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraSystemConverter::SampleOverSystemAge( TTimeFunction function, void* context, Float32 horizon, Float32 maxHorizon,
                                                    AUDIO::TAudioFxCurve& curve, bool& settled )
{GUCEF_TRACE;

    curve.Clear();
    settled = true;
    if ( GUCEF_NULL == function )
        return false;
    if ( !( horizon > TickSeconds ) )
        horizon = TickSeconds;
    if ( maxHorizon < horizon )
        maxHorizon = horizon;

    GUCEF::vector< Float32 > times, values;
    for ( ;; )
    {
        const UInt32 count = (UInt32) std::ceil( (double) horizon / (double) TickSeconds );
        times.clear();
        values.clear();
        for ( UInt32 k=0; k<=count; ++k )
        {
            const Float32 t = (Float32) k * TickSeconds;
            Float32 value = 0.0f;
            if ( !function( context, t, 0.0f, value ) )
                return false;
            times.push_back( t );
            values.push_back( value );
        }

        // settled: the samples of the last second are all the same
        settled = true;
        const UInt32 span = std::min< UInt32 >( count, (UInt32) 60 );
        for ( UInt32 k=count-span; k<count && settled; ++k )
            settled = std::fabs( (double) values[ k ] - (double) values[ count ] ) <= CURVE_TOLERANCE;
        if ( settled || horizon >= maxHorizon )
            break;
        horizon = std::min( horizon * 2.0f, maxHorizon );
    }
    SimplifySamples( times, values, true, curve );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraSystemConverter::SampleAfterStop( TTimeFunction function, void* context, const GUCEF::vector< Float32 >& sampleTimes,
                                                Float32 fadeSeconds, AUDIO::TAudioFxCurve& curve, bool& separable )
{GUCEF_TRACE;

    curve.Clear();
    separable = true;
    if ( GUCEF_NULL == function || !( fadeSeconds > 0.0f ) )
        return false;

    GUCEF::vector< Float32 > ages = sampleTimes;
    if ( ages.empty() )
        ages.push_back( 0.0f );

    // the value without the fade at each age that has a sound, and the ratio per fade step at the last of them
    static const UInt32 steps = 8;
    GUCEF::vector< Float32 > validAges, base;
    for ( size_t a=0; a<ages.size(); ++a )
    {
        Float32 value = 0.0f;
        if ( !function( context, ages[ a ], 0.0f, value ) )
            return false;
        if ( value > 1.0e-4f )
        {
            validAges.push_back( ages[ a ] );
            base.push_back( value );
        }
    }

    GUCEF::vector< Float32 > times, ratios;
    for ( UInt32 j=0; j<=steps; ++j )
    {
        const Float32 fade = (Float32) j / (Float32) steps;
        times.push_back( fade * fadeSeconds );
        Float32 ratio = 1.0f;
        if ( !validAges.empty() )
        {
            Float32 value = 0.0f;
            if ( !function( context, validAges.back(), fade, value ) )
                return false;
            ratio = value / base.back();
        }
        ratios.push_back( ratio );
    }

    // the ratio must be the same at every age: compare each age with the ratio of the last one
    for ( UInt32 j=0; j<=steps && separable; ++j )
    {
        const Float32 fade = (Float32) j / (Float32) steps;
        for ( size_t a=0; a+1<validAges.size() && separable; ++a )
        {
            Float32 value = 0.0f;
            if ( !function( context, validAges[ a ], fade, value ) )
                return false;
            separable = std::fabs( (double) value - (double) ratios[ j ] * (double) base[ a ] ) <= 1.0e-3;
        }
    }
    SimplifySamples( times, ratios, false, curve );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( const CORE::CString::StringVector& reads, const CORE::CString::StringVector& writes,
                                                          CORE::CString& outputName, CORE::CString& durationInput )
{GUCEF_TRACE;

    bool state = false, time = false, alive = false;
    UInt32 outputs = 0, durations = 0;
    CORE::CString output, duration;
    for ( size_t r=0; r<reads.size(); ++r )
    {
        if ( reads[ r ] == "Engine.Owner.ExecutionState|ENiagaraExecutionState" )
            state = true;
        else
        if ( reads[ r ] == "Engine.Time|NiagaraFloat" )
            time = true;
        else
        if ( 0 == reads[ r ].HasSubstr( "Module." ) && reads[ r ].Length() > 20 && reads[ r ].SubstrFromRange( reads[ r ].Length() - 13, reads[ r ].Length() ) == "|NiagaraFloat" )
        {
            ++durations;
            duration = reads[ r ].SubstrFromRange( 7, reads[ r ].Length() - 13 );
        }
    }
    for ( size_t w=0; w<writes.size(); ++w )
    {
        if ( writes[ w ] == "DataInstance.Alive|NiagaraBool" )
            alive = true;
        else
        if ( 0 == writes[ w ].HasSubstr( "Output.Module." ) && writes[ w ].Length() > 27 && writes[ w ].SubstrFromRange( writes[ w ].Length() - 13, writes[ w ].Length() ) == "|NiagaraFloat" )
        {
            ++outputs;
            output = writes[ w ].SubstrFromRange( 14, writes[ w ].Length() - 13 );
        }
    }
    if ( !state || !time || !alive || 1 != outputs || 1 != durations )
        return false;
    outputName = output;
    durationInput = duration;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraSystemConverter::ApplyVortexVelocity( const CUnrealNiagaraValue& amount, const CUnrealNiagaraValue& vortexAxis, const CORE::CString& moduleName, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    // radians per second about the axis at the radius of the spawn shape
    const bool hasRadius = ASSETCONVERTER::PARTICLESHAPE_POINT != out.shape.type && ASSETCONVERTER::PARTICLESHAPE_BOX != out.shape.type && out.shape.radius > 1e-3f;
    if ( !hasRadius )
    {
        notes.push_back( "the vortex velocity of " + moduleName + " is left out: the spawn shape has no radius to turn the velocity into an orbit" );
        return;
    }
    Float32 axis[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        axis[ c ] = vortexAxis.GetAverage( c );
    Float32 length = MATH::TFloat32Vector3D( axis[ 0 ], axis[ 1 ], axis[ 2 ] ).GetLength();
    if ( length < 1e-6f )
    {
        axis[ 0 ] = 0.0f; axis[ 1 ] = 0.0f; axis[ 2 ] = 1.0f;
        length = 1.0f;
    }
    ASSETCONVERTER::CAssetParticleCurve* components[ 3 ] = { &out.orbitalVelocity.x, &out.orbitalVelocity.y, &out.orbitalVelocity.z };
    for ( UInt32 c=0; c<3; ++c )
    {
        *components[ c ] = amount.ToCurve( 0 );
        components[ c ]->Scale( axis[ c ] / ( length * out.shape.radius ) );
    }
    out.orbitalVelocity.enabled = true;
    out.orbitalVelocity.space = ASSETCONVERTER::PARTICLESPACE_LOCAL;
    notes.push_back( "the vortex velocity of " + moduleName + " is an orbit at the radius of the spawn shape (" + CORE::FloatToString( out.shape.radius ) + ")" );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraSystemConverter::ApplySpriteSizeDefault( ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    // a sprite size of 0 is a size no module gave: the default size of the sprite of Niagara is used
    if ( out.startSize.GetMaximum() > 0.0f )
        return;
    out.startSize = ASSETCONVERTER::CAssetParticleCurve( NIAGARA_SPRITE_SIZE );
    notes.push_back( "the sprite size of " + out.name + " is 0 after its modules: " + CORE::FloatToString( NIAGARA_SPRITE_SIZE ) + " (the default of Niagara) is used" );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraSystemConverter::MapEmitter( const CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraEmitterReader& system, ASSETCONVERTER::CAssetParticleSystem& out, ASSETCONVERTER::CAssetParticleSystem& meshOut, ASSETCONVERTER::CAssetParticleSystem& ribbonOut, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    CMapping mapping( emitter, notes );
    out.name = emitter.GetName();
    const CORE::CDataNode* local = emitter.GetProperties().FindChild( "bLocalSpace" );
    out.simulationSpace = GUCEF_NULL != local && local->GetValue().AsBool( false, true ) ? ASSETCONVERTER::PARTICLESPACE_LOCAL : ASSETCONVERTER::PARTICLESPACE_WORLD;
    out.startSpeed = ASSETCONVERTER::CAssetParticleCurve( 0.0f );
    out.rateOverTime = ASSETCONVERTER::CAssetParticleCurve( 0.0f );
    out.startSize = ASSETCONVERTER::CAssetParticleCurve( DEFAULT_SPRITE_SIZE );
    out.shape.type = ASSETCONVERTER::PARTICLESHAPE_POINT;
    out.shape.directionMode = ASSETCONVERTER::PARTICLEDIRECTION_FIXED;
    out.shape.direction[ 0 ] = 0.0f; out.shape.direction[ 1 ] = 0.0f; out.shape.direction[ 2 ] = 1.0f;
    MapLifeCycle( mapping, system, out );
    emitter.SetLoopDuration( out.duration < ENDLESS_DURATION ? out.duration : 0.0f );

    V rate = V::Scalar( 0.0f );
    bool haveRate = false;
    bool haveVelocity = false;
    CORE::CString::StringVector skipped;
    const CUnrealNiagaraEmitterReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        const CUnrealNiagaraEmitterReader::SModule& module = modules[ m ];
        const CORE::CString& name = module.scriptName;
        const bool spawn = 0 == module.usage.HasSubstr( "ParticleSpawn" );
        if ( "SpawnRate" == name )
        {
            V moduleRate = mapping.Get( module, "SpawnRate", V::Scalar( 0.0f ) );
            if ( mapping.Flag( module, "Use Spawn Probability", false ) )
                moduleRate = V::Combine( moduleRate, mapping.Get( module, "Spawn Probability", V::Scalar( 1.0f ) ), V::OPERATION_MULTIPLY );
            rate = haveRate ? V::Combine( rate, moduleRate, V::OPERATION_ADD ) : moduleRate;
            haveRate = true;
            continue;
        }
        if ( "SpawnBurst_Instantaneous" == name )
        {
            TSystem::SBurst burst;
            burst.time = mapping.Get( module, "Spawn Time", V::Scalar( 0.0f ) ).GetAverage( 0 );
            burst.count = mapping.Get( module, "Spawn Count", V::Scalar( 1.0f ) ).ToCurve( 0 );
            burst.cycles = 1;
            burst.interval = 0.0f;
            burst.probability = mapping.Flag( module, "Use Spawn Probability", false ) ? mapping.Get( module, "Spawn Probability", V::Scalar( 1.0f ) ).GetAverage( 0 ) : 1.0f;
            out.bursts.push_back( burst );
            continue;
        }
        if ( "SpawnPerUnit" == name )
        {
            out.rateOverDistance = V::Combine( mapping.Get( module, "SpawnPerUnit", V::Scalar( 0.0f ) ), V::Scalar( 0.01f ), V::OPERATION_MULTIPLY ).ToCurve( 0 );
            continue;
        }
        if ( "InitializeParticle" == name || "InitializeRibbon" == name )
        {
            MapInitialize( mapping, module, out );
            continue;
        }
        if ( "ShapeLocation" == name || "SphereLocation" == name || "CylinderLocation" == name || "BoxLocation" == name )
        {
            MapShape( mapping, module, out );
            continue;
        }
        if ( "AddVelocity" == name || "AddVelocityInCone" == name || "AddVelocityFromPoint" == name )
        {
            if ( spawn )
                MapVelocity( mapping, module, out, haveVelocity );
            else
                skipped.push_back( module.functionName + " (a velocity added every frame)" );
            continue;
        }
        if ( "InitialMeshOrientation" == name )
        {
            const V vector = mapping.Get( module, "Orientation Vector", V::Scalar( 0.0f ) );
            const V axis = mapping.Get( module, "Orientation Axis", V::Scalar( 0.0f ) );
            const V rotation = mapping.Get( module, "Rotation", V::Scalar( 0.0f ) );
            const bool hasVector = mapping.emitter.HasInput( module.functionName, "Orientation Vector" );
            const bool hasAxis = mapping.emitter.HasInput( module.functionName, "Orientation Axis" );
            const bool hasRotation = mapping.emitter.HasInput( module.functionName, "Rotation" );
            CUnrealNiagaraMeshRenderer::ApplyInitialOrientation( hasVector ? &vector : GUCEF_NULL, hasAxis ? &axis : GUCEF_NULL, hasRotation ? &rotation : GUCEF_NULL, module.functionName, mapping.meshAxes, notes );
            continue;
        }
        if ( "UpdateMeshOrientation" == name )
        {
            CUnrealNiagaraMeshRenderer::ApplyUpdateOrientation( mapping.Get( module, "Rotation Rate", V::Scalar( 0.0f ) ), mapping.Get( module, "Rotation Vector", V::Scalar( 0.0f ) ), module.functionName, mapping.meshAxes, notes );
            continue;
        }
        if ( "MeshRotationForce" == name )
        {
            skipped.push_back( module.functionName + " (a rotational force on the mesh: the engine does not document how the torque and the lever radius turn into a rotation, the meshes do not accelerate)" );
            continue;
        }
        if ( "SetVariables" == name )
        {
            CORE::CString::StringVector unmapped;
            MapAssignments( mapping, module, spawn, out, haveVelocity, unmapped );
            for ( size_t u=0; u<unmapped.size(); ++u )
                skipped.push_back( "the assignment of " + unmapped[ u ] );
            continue;
        }
        bool mapped = false;
        MapUpdateModule( mapping, module, out, mapped );
        if ( !mapped && "ParticleState" != name && "EmitterState" != name && "SolveForcesAndVelocity" != name && "CameraOffset" != name && "AlignSpriteToMeshOrientation" != name )
            skipped.push_back( module.functionName );
    }
    out.rateOverTime = rate.ToCurve( 0 );
    if ( !out.bursts.empty() && !haveRate )
        out.explosiveness = 1.0f;

    if ( mapping.vortexVelocitySet )
        ApplyVortexVelocity( mapping.vortexVelocityAmount, mapping.vortexVelocityAxis, mapping.vortexVelocityModule, out, notes );
    ApplySpriteSizeDefault( out, notes );

    // the particle budget: what the rate and the bursts keep alive at most
    const Float32 lifetime = out.startLifetime.GetMaximum();
    Float32 alive = out.rateOverTime.GetMaximum() * lifetime;
    for ( size_t b=0; b<out.bursts.size(); ++b )
        alive += out.bursts[ b ].count.GetMaximum();
    out.maxParticles = (UInt32) ( alive * 1.25f ) + 8;
    if ( out.maxParticles > 20000 )
        out.maxParticles = 20000;

    // Niagara's colours are linear; the particle model holds sRGB
    LinearToSrgb( out.startColour );
    LinearToSrgb( out.colourOverLifetime );

    // the same particles drawn as meshes: sized by the mesh scale, a mesh taken as 100 centimetres across
    meshOut = out;
    CUnrealNiagaraMeshRenderer::ApplyScale( mapping.meshStart, mapping.meshScaleUniform, meshOut );
    meshOut.sizeOverLifetimeEnabled = mapping.meshOverLifeSet;
    meshOut.sizeOverLifetimeSeparate = false;
    if ( mapping.meshOverLifeSet )
    {
        meshOut.sizeOverLifetime = mapping.meshOverLife.GetComponent( 0 ).ToCurve( 0 );
        if ( mapping.meshOverLife.components > 1 && ( std::fabs( mapping.meshOverLife.GetAverage( 1 ) - mapping.meshOverLife.GetAverage( 0 ) ) > 1e-3f || std::fabs( mapping.meshOverLife.GetAverage( 2 ) - mapping.meshOverLife.GetAverage( 0 ) ) > 1e-3f ) )
            notes.push_back( "the mesh scale over the lifetime differs per axis: the curve of the first axis scales the three" );
    }
    // the rotations and the mesh index of the mesh modules
    meshOut.startRotation3D = mapping.meshAxes.startRotation3D;
    if ( mapping.meshAxes.startRotation3D )
    {
        meshOut.startRotationX = mapping.meshAxes.startRotationX;
        meshOut.startRotationY = mapping.meshAxes.startRotationY;
        meshOut.startRotation = mapping.meshAxes.startRotation;
    }
    meshOut.angularVelocity3D = mapping.meshAxes.angularVelocity3D;
    if ( mapping.meshAxes.angularVelocity3D )
    {
        meshOut.angularVelocityX = mapping.meshAxes.angularVelocityX;
        meshOut.angularVelocityY = mapping.meshAxes.angularVelocityY;
        meshOut.angularVelocity = mapping.meshAxes.angularVelocity;
    }
    meshOut.meshParticles.meshes = mapping.meshAxes.meshParticles.meshes;
    if ( GUCEF_NULL != mapping.meshAxes.source.GetAttribute( "meshIndexLow" ) )
    {
        meshOut.source.SetAttribute( "meshIndexLow", mapping.meshAxes.source.GetAttributeValue( "meshIndexLow" ).AsInt32() );
        meshOut.source.SetAttribute( "meshIndexHigh", mapping.meshAxes.source.GetAttributeValue( "meshIndexHigh" ).AsInt32() );
    }

    // the same particles drawn as a ribbon: sized by the ribbon width
    ribbonOut = out;
    ribbonOut.startSize3D = false;
    ribbonOut.startSize = mapping.ribbonWidth.GetComponent( 0 ).ToCurve( 0 );
    ribbonOut.sizeOverLifetimeEnabled = mapping.ribbonOverLifeSet;
    ribbonOut.sizeOverLifetimeSeparate = false;
    if ( mapping.ribbonOverLifeSet )
        ribbonOut.sizeOverLifetime = mapping.ribbonOverLife.GetComponent( 0 ).ToCurve( 0 );

    if ( !skipped.empty() )
    {
        CORE::CString text = "modules without a counterpart: ";
        for ( size_t s=0; s<skipped.size(); ++s )
            text += ( 0 == s ? "" : ", " ) + skipped[ s ];
        notes.push_back( text );
    }
}

/*-------------------------------------------------------------------------*/

/** The names of the emitters whose particles feed the gas of a Grid3D gas emitter of the system: they keep a particle system without a renderer */
static void
FindGasSourceEmitters( CUnrealPackage& package, const CORE::CDataNode& handles, const CUnrealNiagaraParameterStore& user, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* handle = handles.GetFirstChild(); GUCEF_NULL != handle; handle = handle->GetNext() )
    {
        const CORE::CDataNode* enabled = handle->FindChild( "bIsEnabled" );
        if ( GUCEF_NULL != enabled && !enabled->GetValue().AsBool( true, true ) )
            continue;
        const CORE::CDataNode* versioned = handle->FindChild( "VersionedInstance" );
        const CORE::CDataNode* instance = GUCEF_NULL != versioned ? versioned->FindChild( "Emitter" ) : handle->FindChild( "Instance" );
        const CUnrealPackageIndex index( GUCEF_NULL != instance ? instance->GetValue().AsInt32( 0, true ) : 0 );
        CUnrealNiagaraEmitterReader probe;
        if ( !index.IsExport() || !probe.ReadEmitter( package, index.ToExportIndex(), user ) || !CUnrealNiagaraGasConverter::IsGasEmitter( probe ) )
            continue;
        const CORE::CString source = CUnrealNiagaraGasConverter::FindSourceEmitter( probe );
        if ( !source.IsNULLOrEmpty() )
            names.push_back( source );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraSystemConverter::AddToScene( CUnrealPackage& package, UInt32 systemExport, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode, CIUnrealOodleProvider* provider, const CORE::CString& audioFolder )
{GUCEF_TRACE;

    const CORE::CString systemName = package.GetExports()[ systemExport ].objectName;
    CUnrealNiagaraParameterStore user;
    CUnrealNiagaraEmitterReader system;
    system.ReadSystem( package, systemExport, user );
    const CORE::CDataNode* properties = system.GetExportProperties( systemExport );
    if ( GUCEF_NULL == properties )
    {
        report.AddError( SourceName, systemName, "The Niagara system cannot be read" );
        return false;
    }
    const CORE::CDataNode* compiled = properties->FindChild( "SystemCompiledData" );
    if ( GUCEF_NULL != compiled && GUCEF_NULL != compiled->FindChild( "InstanceParamStore" ) )
        user.Read( *compiled->FindChild( "InstanceParamStore" ) );
    if ( GUCEF_NULL != properties->FindChild( "ExposedParameters" ) )
        user.Read( *properties->FindChild( "ExposedParameters" ) );
    if ( !system.GetError().IsNULLOrEmpty() )
        report.AddApproximation( SourceName, systemName, system.GetError() + ": the emitters follow their own life cycle" );

    const CORE::CDataNode* handles = properties->FindChild( "EmitterHandles" );
    if ( GUCEF_NULL == handles || GUCEF_NULL == handles->GetFirstChild() )
    {
        report.AddSkipped( SourceName, systemName, "The Niagara system has no emitters" );
        return false;
    }
    scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
    CUnrealParticleMeshCache meshCache( resolver, provider, scene, report );
    rootNode = scene.AddNode( systemName );
    UInt32 converted = 0;
    CORE::CString::StringVector gasSourceEmitters;
    FindGasSourceEmitters( package, *handles, user, gasSourceEmitters );
    CUnrealNiagaraGasConverter::TPendingSourceVector gasSources;
    for ( const CORE::CDataNode* handle = handles->GetFirstChild(); GUCEF_NULL != handle; handle = handle->GetNext() )
    {
        const CORE::CString handleName = GUCEF_NULL != handle->FindChild( "Name" ) ? handle->FindChild( "Name" )->GetValue().AsString( CORE::CString::Empty, true ) : CORE::CString( "emitter" );
        const CORE::CString subject = systemName + "/" + handleName;
        const CORE::CDataNode* enabled = handle->FindChild( "bIsEnabled" );
        if ( GUCEF_NULL != enabled && !enabled->GetValue().AsBool( true, true ) )
        {
            report.AddSkipped( SourceName, subject, "the emitter is disabled in the system" );
            continue;
        }
        const CORE::CDataNode* versioned = handle->FindChild( "VersionedInstance" );
        const CORE::CDataNode* instance = GUCEF_NULL != versioned ? versioned->FindChild( "Emitter" ) : handle->FindChild( "Instance" );
        const CUnrealPackageIndex index( GUCEF_NULL != instance ? instance->GetValue().AsInt32( 0, true ) : 0 );
        if ( !index.IsExport() )
        {
            report.AddSkipped( SourceName, subject, "the emitter is not in the package" );
            continue;
        }
        CUnrealNiagaraEmitterReader emitter;
        if ( !emitter.ReadEmitter( package, index.ToExportIndex(), user ) )
        {
            report.AddWarning( SourceName, subject, emitter.GetError() );
            continue;
        }

        // a NiagaraFluids gas emitter is a gas simulation at a node of its own: its mesh renderer is the volume box
        if ( CUnrealNiagaraGasConverter::IsGasEmitter( emitter ) )
        {
            if ( CUnrealNiagaraGasConverter::AddToScene( emitter, user, subject, handleName, rootNode, scene, report, gasSources ) )
                ++converted;
            continue;
        }

        ASSETCONVERTER::CAssetParticleSystem base;
        ASSETCONVERTER::CAssetParticleSystem meshBase;
        ASSETCONVERTER::CAssetParticleSystem ribbonBase;
        CORE::CString::StringVector notes;
        MapEmitter( emitter, system, base, meshBase, ribbonBase, notes );

        // a particle system per renderer
        const GUCEF::vector< UInt32 >& renderers = emitter.GetRenderers();
        UInt32 drawn = 0;
        Int32 emitterNode = -1;
        UInt32 switchedOff = 0;
        UInt32 unreadable = 0;
        for ( size_t r=0; r<renderers.size(); ++r )
        {
            const CORE::CString rendererClass = package.GetClassName( package.GetExports()[ renderers[ r ] ] );
            const CORE::CDataNode* rendererProperties = emitter.GetExportProperties( renderers[ r ] );
            if ( GUCEF_NULL == rendererProperties )
            {
                ++unreadable;
                continue;
            }
            const CORE::CDataNode* rendererEnabled = rendererProperties->FindChild( "bIsEnabled" );
            if ( GUCEF_NULL != rendererEnabled && !rendererEnabled->GetValue().AsBool( true, true ) )
            {
                ++switchedOff;
                continue;
            }
            const bool meshRenderer = "NiagaraMeshRendererProperties" == rendererClass;
            bool meshMaterialSet = false;
            const bool ribbonRenderer = "NiagaraRibbonRendererProperties" == rendererClass;
            ASSETCONVERTER::CAssetParticleSystem out = meshRenderer ? meshBase : ( ribbonRenderer ? ribbonBase : base );
            if ( "NiagaraSpriteRendererProperties" == rendererClass || "NiagaraRibbonRendererProperties" == rendererClass )
            {
                out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_BILLBOARD;
                const CORE::CString alignment = GUCEF_NULL != rendererProperties->FindChild( "Alignment" ) ? rendererProperties->FindChild( "Alignment" )->GetValue().AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
                if ( alignment.HasSubstr( "VelocityAligned" ) >= 0 )
                {
                    out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_STRETCHED;
                    out.renderer.lengthScale = 1.0f;
                }
                const CORE::CString facing = GUCEF_NULL != rendererProperties->FindChild( "FacingMode" ) ? rendererProperties->FindChild( "FacingMode" )->GetValue().AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
                if ( facing.HasSubstr( "CustomFacingVector" ) >= 0 )
                    notes.push_back( "the custom facing vector of the sprites is not carried: they face the camera" );
                const CORE::CDataNode* subImage = rendererProperties->FindChild( "SubImageSize" );
                if ( GUCEF_NULL != subImage )
                {
                    out.textureSheet.tilesX = (UInt32) subImage->GetAttributeValue( "x" ).AsFloat32( 1.0f, true );
                    out.textureSheet.tilesY = (UInt32) subImage->GetAttributeValue( "y" ).AsFloat32( 1.0f, true );
                    if ( out.textureSheet.tilesX * out.textureSheet.tilesY <= 1 )
                        out.textureSheet.enabled = false;
                }
                else
                    out.textureSheet.enabled = false;
                bool alignsToOrientation = false;
                const CUnrealNiagaraEmitterReader::TModuleVector& emitterModules = emitter.GetModules();
                for ( size_t m=0; m<emitterModules.size() && !alignsToOrientation; ++m )
                    alignsToOrientation = "AlignSpriteToMeshOrientation" == emitterModules[ m ].scriptName;
                if ( alignsToOrientation && !ribbonRenderer )
                {
                    // sprites that follow Particles.MeshOrientation are meshes: a quad with the orientation modules of the emitter
                    const Int32 quad = meshCache.GetMesh( package, CUnrealEngineMeshes::GetSpriteQuadPath(), 0, subject );
                    if ( quad >= 0 )
                    {
                        ASSETCONVERTER::CAssetParticleSystem aligned = meshBase;
                        aligned.textureSheet = out.textureSheet;
                        aligned.renderer.sortMode = out.renderer.sortMode;
                        CUnrealNiagaraMeshRenderer::ApplySpriteQuad( out, quad, aligned, notes );
                        out = aligned;
                    }
                    else
                        notes.push_back( "the sprites are aligned to Particles.MeshOrientation: the quad that draws them cannot be made, they face the camera" );
                }
                if ( ribbonRenderer )
                {
                    // a ribbon connects the particles of the emitter in the order of their age
                    out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_RIBBON;
                    out.textureSheet.enabled = false;
                    if ( alignment.HasSubstr( "CustomFacing" ) >= 0 || facing.HasSubstr( "Custom" ) >= 0 )
                        notes.push_back( "the custom facing of the ribbon is not carried: it faces the camera" );
                }
            }
            else
            if ( "NiagaraMeshRendererProperties" == rendererClass )
            {
                if ( !CUnrealNiagaraMeshRenderer::ReadRenderer( package, *rendererProperties, subject, meshCache, resolver, scene, report, out, notes ) )
                {
                    report.AddSkipped( SourceName, subject, "the mesh renderer has no mesh that can be made: the particles are not drawn" );
                    continue;
                }
                meshMaterialSet = true;
            }
            else
            if ( "NiagaraLightRendererProperties" == rendererClass )
            {
                // a light per particle: the effect plays one light at the emitter, with the colour and size of its particles
                out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_LIGHT;
                // the radius is Particles.LightRadius times RadiusScale; no module of the converter writes LightRadius, so it has
                // the default of the renderer
                const CORE::CDataNode* radiusScale = rendererProperties->FindChild( "RadiusScale" );
                const Float32 scale = GUCEF_NULL != radiusScale ? radiusScale->GetValue().AsFloat32( 1.0f, true ) : 1.0f;
                out.renderer.lightRadius = DEFAULT_LIGHT_RADIUS * scale;
                const CORE::CString colour = BoundAttributeOf( rendererProperties, "ColorBinding" );
                notes.push_back( "the lights of the particles are one light at the emitter: its colour is the colour of the particles" +
                                 ( colour.IsNULLOrEmpty() || colour.Equals( "Particles.Color", false ) ? CORE::CString::Empty : " (not their " + colour + ")" ) +
                                 ", its reach " + V::Scalar( out.renderer.lightRadius ).ToString() + " cm (the default light radius times the radius scale), with the falloff of an Ogre light" );
            }
            else
            if ( "NiagaraDecalRendererProperties" == rendererClass )
            {
                // a decal per particle: the effect plays one ground decal at the emitter with the material
                out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_DECAL;
                notes.push_back( "the decals of the particles are one decal on the ground below the emitter, its radius half their mean size" );
            }
            else
            {
                report.AddSkipped( SourceName, subject, "the renderer " + rendererClass + " has no counterpart in the particle systems" );
                continue;
            }

            // the material of the renderer, with its textures
            const CORE::CDataNode* material = rendererProperties->FindChild( "Material" );
            if ( GUCEF_NULL == material )
                material = rendererProperties->FindChild( "MaterialInterface" );
            if ( GUCEF_NULL != material && 0 != material->GetValue().AsInt32( 0, true ) )
            {
                CUnrealSkeletalMesh::TMaterialSlotVector slots( 1 );
                slots[ 0 ].material = CUnrealPackageIndex( material->GetValue().AsInt32( 0, true ) );
                slots[ 0 ].slotName = handleName;
                slots[ 0 ].uvDensities[ 0 ] = slots[ 0 ].uvDensities[ 1 ] = slots[ 0 ].uvDensities[ 2 ] = slots[ 0 ].uvDensities[ 3 ] = 1.0f;
                GUCEF::vector< Int32 > slotMaterials;
                CUnrealMaterialImporter::AddMaterialsOfSlots( package, slots, resolver, scene, report, slotMaterials );
                if ( !slotMaterials.empty() && slotMaterials[ 0 ] >= 0 )
                {
                    out.renderer.material = slotMaterials[ 0 ];
                    ApplyMaterialBlend( scene, report, slotMaterials[ 0 ], out );
                }
            }
            else
            if ( meshMaterialSet && out.renderer.material >= 0 )
                ApplyMaterialBlend( scene, report, out.renderer.material, out );
            out.renderer.useParticleColour = true;

            const UInt32 node = scene.AddNode( renderers.size() > 1 ? handleName + "_" + CORE::UInt32ToString( (UInt32) r ) : handleName, (Int32) rootNode );
            if ( emitterNode < 0 )
                emitterNode = (Int32) node;
            scene.m_particleSystems.push_back( out );
            scene.m_nodes[ node ].particleSystem = (Int32) scene.m_particleSystems.size() - 1;
            ++drawn;
        }
        if ( 0 == drawn )
        {
            // an emitter that draws nothing but plays a sound for each of its particles keeps its particles: a system that draws nothing
            bool particleSounds = false;
            const CUnrealNiagaraEmitterReader::TModuleVector& modules = emitter.GetModules();
            for ( size_t m=0; m<modules.size() && !particleSounds; ++m )
                particleSounds = ( "PlayAudio" == modules[ m ].scriptName || "PlayPersistentAudio" == modules[ m ].scriptName ) && 0 == modules[ m ].usage.HasSubstr( "Particle" );
            bool feedsGas = false;
            for ( size_t g=0; g<gasSourceEmitters.size() && !feedsGas; ++g )
                feedsGas = gasSourceEmitters[ g ] == handleName;
            if ( particleSounds || feedsGas )
            {
                ASSETCONVERTER::CAssetParticleSystem silent = base;
                silent.renderer.mode = ASSETCONVERTER::PARTICLERENDER_NONE;
                const UInt32 node = scene.AddNode( handleName, (Int32) rootNode );
                scene.m_particleSystems.push_back( silent );
                scene.m_nodes[ node ].particleSystem = (Int32) scene.m_particleSystems.size() - 1;
                emitterNode = (Int32) node;
            }
        }
        const UInt32 sounds = AddSoundEmitters( emitter, system, user, subject, base.startDelay.GetAverage(), emitterNode, resolver, provider, audioFolder, rootNode, handleName, scene, report );
        if ( 0 == drawn && sounds > 0 )
        {
            ++converted;
            continue;
        }
        if ( 0 == drawn )
        {
            if ( renderers.empty() )
                report.AddInfo( SourceName, subject, "the emitter has no renderer: it draws nothing (it drives other emitters)" );
            else
            if ( switchedOff == renderers.size() )
                report.AddInfo( SourceName, subject, "the renderers of the emitter are switched off: it draws nothing" );
            else
            if ( unreadable > 0 )
                report.AddSkipped( SourceName, subject, "the emitter draws nothing: the properties of " + CORE::UInt32ToString( unreadable ) + " of its renderers cannot be read" );
            else
                report.AddSkipped( SourceName, subject, "the emitter draws nothing a particle system can draw" );
            continue;
        }
        ++converted;
        report.AddInfo( SourceName, subject, "Niagara emitter: " + CORE::UInt32ToString( (UInt32) emitter.GetModules().size() ) + " modules, " + CORE::UInt32ToString( drawn ) + " particle system(s)" );
        for ( size_t n=0; n<notes.size(); ++n )
            report.AddApproximation( SourceName, subject, notes[ n ] );
    }
    CUnrealNiagaraGasConverter::ResolveSources( rootNode, gasSources, scene, report, systemName );
    if ( 0 == converted )
    {
        report.AddSkipped( SourceName, systemName, "no emitter of the Niagara system can be drawn" );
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
