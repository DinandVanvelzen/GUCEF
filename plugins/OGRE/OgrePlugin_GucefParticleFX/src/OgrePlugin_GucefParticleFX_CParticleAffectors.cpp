/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, drag, vortex and wind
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
#include <sstream>
#include <algorithm>

#include "Ogre.h"
#include "OgreParticle.h"
#include "OgreParticleSystem.h"
#include "OgreStringConverter.h"
#include "OgreNode.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The normalised age of a particle: 0 at its birth, 1 at its death */
inline float
AgeOf( const Ogre::Particle* particle )
{
    if ( particle->mTotalTimeToLive <= 0.0f )
        return 1.0f;
    const float age = 1.0f - particle->mTimeToLive / particle->mTotalTimeToLive;
    return age < 0.0f ? 0.0f : ( age > 1.0f ? 1.0f : age );
}

Ogre::String
ColourToString( const Ogre::ColourValue& colour )
{
    return Ogre::StringConverter::toString( colour );
}

/* the parameters of the colour curve */
Ogre::String GetColourKeys( const CColourCurveAffector& a ) { return CParticleAffectorUtils::KeysToString( a.keys ); }
void SetColourKeys( CColourCurveAffector& a, const Ogre::String& v ) { CParticleAffectorUtils::ParseKeys( v, 4, a.keys ); }
Ogre::String GetRandomMin( const CColourCurveAffector& a ) { return ColourToString( a.randomMin ); }
void SetRandomMin( CColourCurveAffector& a, const Ogre::String& v ) { a.randomMin = Ogre::StringConverter::parseColourValue( v, Ogre::ColourValue::White ); }
Ogre::String GetRandomMax( const CColourCurveAffector& a ) { return ColourToString( a.randomMax ); }
void SetRandomMax( CColourCurveAffector& a, const Ogre::String& v ) { a.randomMax = Ogre::StringConverter::parseColourValue( v, Ogre::ColourValue::White ); }
CTParameter< CColourCurveAffector > g_colourKeys( GetColourKeys, SetColourKeys );
CTParameter< CColourCurveAffector > g_randomMin( GetRandomMin, SetRandomMin );
CTParameter< CColourCurveAffector > g_randomMax( GetRandomMax, SetRandomMax );
Ogre::String GetHdrFold( const CColourCurveAffector& a ) { return Ogre::StringConverter::toString( a.hdrFold ); }
void SetHdrFold( CColourCurveAffector& a, const Ogre::String& v ) { a.hdrFold = Ogre::StringConverter::parseBool( v, false ); }
CTParameter< CColourCurveAffector > g_hdrFold( GetHdrFold, SetHdrFold );
Ogre::String GetHdrScale( const CColourCurveAffector& a ) { return Ogre::StringConverter::toString( a.hdrScale ); }
void SetHdrScale( CColourCurveAffector& a, const Ogre::String& v ) { const float scale = Ogre::StringConverter::parseReal( v, 0.0f ); a.hdrScale = scale > 0.0f ? scale : 0.0f; }
CTParameter< CColourCurveAffector > g_hdrScale( GetHdrScale, SetHdrScale );

/* the parameters of the size curve */
Ogre::String GetSizeKeys( const CSizeCurveAffector& a ) { return CParticleAffectorUtils::KeysToString( a.keys ); }
void SetSizeKeys( CSizeCurveAffector& a, const Ogre::String& v ) { CParticleAffectorUtils::ParseKeys( v, 2, a.keys ); }
Ogre::String GetScaleRange( const CSizeCurveAffector& a ) { return Ogre::StringConverter::toString( a.scaleMin ) + " " + Ogre::StringConverter::toString( a.scaleMax ); }
void SetScaleRange( CSizeCurveAffector& a, const Ogre::String& v )
{
    std::istringstream in( v );
    float low = 1.0f, high = 1.0f;
    if ( in >> low )
    {
        if ( !( in >> high ) )
            high = low;
        a.scaleMin = low;
        a.scaleMax = high;
    }
}
CTParameter< CSizeCurveAffector > g_sizeKeys( GetSizeKeys, SetSizeKeys );
CTParameter< CSizeCurveAffector > g_scaleRange( GetScaleRange, SetScaleRange );

/* the parameters of the drag */
Ogre::String GetDrag( const CDragAffector& a ) { return Ogre::StringConverter::toString( a.drag ); }
void SetDrag( CDragAffector& a, const Ogre::String& v ) { a.drag = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetSpeedLimit( const CDragAffector& a ) { return Ogre::StringConverter::toString( a.speedLimit ); }
void SetSpeedLimit( CDragAffector& a, const Ogre::String& v ) { a.speedLimit = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetDragKeys( const CDragAffector& a ) { return CParticleAffectorUtils::KeysToString( a.keys ); }
void SetDragKeys( CDragAffector& a, const Ogre::String& v ) { CParticleAffectorUtils::ParseKeys( v, 1, a.keys ); }
CTParameter< CDragAffector > g_drag( GetDrag, SetDrag );
CTParameter< CDragAffector > g_dragKeys( GetDragKeys, SetDragKeys );
Ogre::String GetQuadratic( const CDragAffector& a ) { return Ogre::StringConverter::toString( a.quadratic ); }
void SetQuadratic( CDragAffector& a, const Ogre::String& v ) { a.quadratic = Ogre::StringConverter::parseReal( v, 0.0f ); }
CTParameter< CDragAffector > g_quadratic( GetQuadratic, SetQuadratic );
CTParameter< CDragAffector > g_speedLimit( GetSpeedLimit, SetSpeedLimit );

/* the parameters of the vortex */
Ogre::String GetAxis( const CVortexAffector& a ) { return Ogre::StringConverter::toString( a.axis ); }
void SetAxis( CVortexAffector& a, const Ogre::String& v )
{
    a.axis = Ogre::StringConverter::parseVector3( v, Ogre::Vector3::UNIT_Y );
    if ( a.axis.squaredLength() < 1e-12f )
        a.axis = Ogre::Vector3::UNIT_Y;
    a.axis.normalise();
}
Ogre::String GetTangential( const CVortexAffector& a ) { return Ogre::StringConverter::toString( a.tangential ); }
void SetTangential( CVortexAffector& a, const Ogre::String& v ) { a.tangential = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetRadial( const CVortexAffector& a ) { return Ogre::StringConverter::toString( a.radial ); }
void SetRadial( CVortexAffector& a, const Ogre::String& v ) { a.radial = Ogre::StringConverter::parseReal( v, 0.0f ); }
CTParameter< CVortexAffector > g_axis( GetAxis, SetAxis );
CTParameter< CVortexAffector > g_tangential( GetTangential, SetTangential );
CTParameter< CVortexAffector > g_radial( GetRadial, SetRadial );

/* the parameters of the wind */
Ogre::String GetWindVelocity( const CWindAffector& a ) { return Ogre::StringConverter::toString( a.velocity ); }
void SetWindVelocity( CWindAffector& a, const Ogre::String& v ) { a.velocity = Ogre::StringConverter::parseVector3( v, Ogre::Vector3::ZERO ); }
Ogre::String GetWindResponse( const CWindAffector& a ) { return Ogre::StringConverter::toString( a.response ); }
void SetWindResponse( CWindAffector& a, const Ogre::String& v ) { a.response = Ogre::StringConverter::parseReal( v, 0.0f ); }
CTParameter< CWindAffector > g_windVelocity( GetWindVelocity, SetWindVelocity );
CTParameter< CWindAffector > g_windResponse( GetWindResponse, SetWindResponse );

/* the parameters of the orbit */
Ogre::String GetOrbitKeys( const COrbitAffector& a ) { return CParticleAffectorUtils::KeysToString( a.keys ); }
void SetOrbitKeys( COrbitAffector& a, const Ogre::String& v ) { CParticleAffectorUtils::ParseKeys( v, 4, a.keys ); }
Ogre::String GetOrbitKeysMax( const COrbitAffector& a ) { return CParticleAffectorUtils::KeysToString( a.keysMax ); }
void SetOrbitKeysMax( COrbitAffector& a, const Ogre::String& v ) { CParticleAffectorUtils::ParseKeys( v, 4, a.keysMax ); }
Ogre::String GetOrbitOffset( const COrbitAffector& a ) { return Ogre::StringConverter::toString( a.offset ); }
void SetOrbitOffset( COrbitAffector& a, const Ogre::String& v ) { a.offset = Ogre::StringConverter::parseVector3( v, Ogre::Vector3::ZERO ); }
CTParameter< COrbitAffector > g_orbitKeys( GetOrbitKeys, SetOrbitKeys );
CTParameter< COrbitAffector > g_orbitKeysMax( GetOrbitKeysMax, SetOrbitKeysMax );
CTParameter< COrbitAffector > g_orbitOffset( GetOrbitOffset, SetOrbitOffset );
Ogre::String GetOrbitWorldAxes( const COrbitAffector& a ) { return Ogre::StringConverter::toString( a.worldAxes ); }
void SetOrbitWorldAxes( COrbitAffector& a, const Ogre::String& v ) { a.worldAxes = Ogre::StringConverter::parseBool( v, false ); }
CTParameter< COrbitAffector > g_orbitWorldAxes( GetOrbitWorldAxes, SetOrbitWorldAxes );

const unsigned int ColourSalt = 0x9E3779B9u;
const unsigned int SizeSalt = 0x85EBCA6Bu;
const unsigned int OrbitSalt = 0xC2B2AE35u;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

float
CParticleAffectorUtils::RandomOf( const void* particle, unsigned int salt )
{
    // a 64 bit mix (splitmix64 finaliser) of the address and the salt
    unsigned long long x = (unsigned long long) (size_t) particle ^ ( (unsigned long long) salt << 32 | salt );
    x ^= x >> 30; x *= 0xBF58476D1CE4E5B9ull;
    x ^= x >> 27; x *= 0x94D049BB133111EBull;
    x ^= x >> 31;
    return (float) ( ( x >> 40 ) & 0xFFFFFF ) / (float) 0xFFFFFF;
}

/*-------------------------------------------------------------------------*/

bool
CParticleAffectorUtils::ParseKeys( const Ogre::String& text, unsigned int width, GUCEF::vector< float >& keys )
{
    std::istringstream in( text );
    GUCEF::vector< float > values;
    float value = 0.0f;
    while ( in >> value )
        values.push_back( value );
    const size_t stride = width + 1;
    if ( values.empty() || 0 != values.size() % stride )
        return false;
    // sorted by time, stable for equal times
    std::vector< size_t > order( values.size() / stride );
    for ( size_t i=0; i<order.size(); ++i )
        order[ i ] = i;
    std::stable_sort( order.begin(), order.end(), [&values, stride]( size_t a, size_t b ) { return values[ a * stride ] < values[ b * stride ]; } );
    keys.clear();
    for ( size_t i=0; i<order.size(); ++i )
        keys.insert( keys.end(), values.begin() + order[ i ] * stride, values.begin() + ( order[ i ] + 1 ) * stride );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::String
CParticleAffectorUtils::KeysToString( const GUCEF::vector< float >& keys )
{
    Ogre::String text;
    for ( size_t i=0; i<keys.size(); ++i )
        text += ( 0 == i ? "" : " " ) + Ogre::StringConverter::toString( keys[ i ] );
    return text;
}

/*-------------------------------------------------------------------------*/

void
CParticleAffectorUtils::Evaluate( const GUCEF::vector< float >& keys, unsigned int width, float time, float* out )
{
    const size_t stride = width + 1;
    const size_t count = keys.size() / stride;
    if ( 0 == count )
    {
        for ( unsigned int c=0; c<width; ++c )
            out[ c ] = 1.0f;
        return;
    }
    if ( time <= keys[ 0 ] || 1 == count )
    {
        for ( unsigned int c=0; c<width; ++c )
            out[ c ] = keys[ 1 + c ];
        return;
    }
    for ( size_t k=1; k<count; ++k )
    {
        const float t1 = keys[ k * stride ];
        if ( time > t1 && k + 1 < count )
            continue;
        const float t0 = keys[ ( k - 1 ) * stride ];
        float f = t1 > t0 ? ( time - t0 ) / ( t1 - t0 ) : 1.0f;
        f = f < 0.0f ? 0.0f : ( f > 1.0f ? 1.0f : f );
        for ( unsigned int c=0; c<width; ++c )
            out[ c ] = keys[ ( k - 1 ) * stride + 1 + c ] + ( keys[ k * stride + 1 + c ] - keys[ ( k - 1 ) * stride + 1 + c ] ) * f;
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CParticleAffectorUtils::EncodeHdrColour( const float rgba[ 4 ], float scale, float encoded[ 4 ] )
{
    for ( unsigned int i=0; i<3; ++i )
    {
        float v = scale > 0.0f ? rgba[ i ] / scale : 0.0f;
        v = v < 0.0f ? 0.0f : ( v > 1.0f ? 1.0f : v );
        encoded[ i ] = std::pow( v, 1.0f / 2.2f );
    }
    encoded[ 3 ] = rgba[ 3 ] < 0.0f ? 0.0f : ( rgba[ 3 ] > 1.0f ? 1.0f : rgba[ 3 ] );
}

/*-------------------------------------------------------------------------*/

void
CParticleAffectorUtils::DecodeHdrColour( const float encoded[ 4 ], float scale, float rgba[ 4 ] )
{
    for ( unsigned int i=0; i<3; ++i )
        rgba[ i ] = std::pow( encoded[ i ] < 0.0f ? 0.0f : encoded[ i ], 2.2f ) * scale;
    rgba[ 3 ] = encoded[ 3 ];
}

/*-------------------------------------------------------------------------*/

void
CParticleAffectorUtils::FoldHdrColour( float rgba[ 4 ] )
{
    const float k = rgba[ 0 ] > rgba[ 1 ] ? ( rgba[ 0 ] > rgba[ 2 ] ? rgba[ 0 ] : rgba[ 2 ] ) : ( rgba[ 1 ] > rgba[ 2 ] ? rgba[ 1 ] : rgba[ 2 ] );
    if ( k > 1.0f )
    {
        rgba[ 0 ] /= k;
        rgba[ 1 ] /= k;
        rgba[ 2 ] /= k;
        rgba[ 3 ] = rgba[ 3 ] * k > 1.0f ? 1.0f : rgba[ 3 ] * k;
    }
}

/*-------------------------------------------------------------------------*/

CColourCurveAffector::CColourCurveAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , keys()
    , randomMin( Ogre::ColourValue::White )
    , randomMax( Ogre::ColourValue::White )
    , hdrFold( false )
    , hdrScale( 0.0f )
{
    mType = "GucefColourCurve";
    if ( createParamDictionary( "GucefColourCurveAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "keys", "groups of t r g b a over the normalised age", Ogre::PT_STRING ), &g_colourKeys );
        dictionary->addParameter( Ogre::ParameterDef( "random_min", "the lower random colour a particle is multiplied with", Ogre::PT_COLOURVALUE ), &g_randomMin );
        dictionary->addParameter( Ogre::ParameterDef( "random_max", "the upper random colour a particle is multiplied with", Ogre::PT_COLOURVALUE ), &g_randomMax );
        dictionary->addParameter( Ogre::ParameterDef( "hdr_fold", "colours brighter than 1 keep their energy in the alpha", Ogre::PT_BOOL ), &g_hdrFold );
        dictionary->addParameter( Ogre::ParameterDef( "hdr_scale", "above 0: colours up to this scale are stored gamma encoded in the particle colour for the shaders of GucefHdrColour", Ogre::PT_REAL ), &g_hdrScale );
    }
}

/*-------------------------------------------------------------------------*/

void
CColourCurveAffector::Apply( Ogre::Particle* particle ) const
{
    float rgba[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    CParticleAffectorUtils::Evaluate( keys, 4, AgeOf( particle ), rgba );
    const float random = CParticleAffectorUtils::RandomOf( particle, ColourSalt );
    const Ogre::ColourValue factor = randomMin + ( randomMax - randomMin ) * random;
    Ogre::ColourValue colour( rgba[ 0 ] * factor.r, rgba[ 1 ] * factor.g, rgba[ 2 ] * factor.b, rgba[ 3 ] * factor.a );
    if ( hdrScale > 0.0f )
    {
        const float in[ 4 ] = { colour.r, colour.g, colour.b, colour.a };
        float out[ 4 ];
        CParticleAffectorUtils::EncodeHdrColour( in, hdrScale, out );
        colour = Ogre::ColourValue( out[ 0 ], out[ 1 ], out[ 2 ], out[ 3 ] );
    }
    else
    if ( hdrFold )
    {
        // the light of an additive particle (colour x alpha) stays the same while the alpha stays below 1
        float in[ 4 ] = { colour.r, colour.g, colour.b, colour.a };
        CParticleAffectorUtils::FoldHdrColour( in );
        colour = Ogre::ColourValue( in[ 0 ], in[ 1 ], in[ 2 ], in[ 3 ] );
    }
    colour.saturate();
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_SET_PARTICLE_COLOUR( particle, colour );
}

/*-------------------------------------------------------------------------*/

void
CColourCurveAffector::_initParticle( Ogre::Particle* particle )
{
    Apply( particle );
}

/*-------------------------------------------------------------------------*/

void
CColourCurveAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real /* timeElapsed */ )
{
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
        Apply( particle );
}

/*-------------------------------------------------------------------------*/

CSizeCurveAffector::CSizeCurveAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , keys()
    , scaleMin( 1.0f )
    , scaleMax( 1.0f )
{
    mType = "GucefSizeCurve";
    if ( createParamDictionary( "GucefSizeCurveAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "keys", "groups of t x y: the factor of the default width and height over the normalised age", Ogre::PT_STRING ), &g_sizeKeys );
        dictionary->addParameter( Ogre::ParameterDef( "scale_range", "the random scale of a particle", Ogre::PT_STRING ), &g_scaleRange );
    }
}

/*-------------------------------------------------------------------------*/

void
CSizeCurveAffector::Apply( Ogre::Particle* particle ) const
{
    float factor[ 2 ] = { 1.0f, 1.0f };
    CParticleAffectorUtils::Evaluate( keys, 2, AgeOf( particle ), factor );
    const float scale = scaleMin + ( scaleMax - scaleMin ) * CParticleAffectorUtils::RandomOf( particle, SizeSalt );
    const float width = mParent->getDefaultWidth() * factor[ 0 ] * scale;
    const float height = mParent->getDefaultHeight() * factor[ 1 ] * scale;
    particle->setDimensions( width > 0.0f ? width : 0.0f, height > 0.0f ? height : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CSizeCurveAffector::_initParticle( Ogre::Particle* particle )
{
    Apply( particle );
}

/*-------------------------------------------------------------------------*/

void
CSizeCurveAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real /* timeElapsed */ )
{
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
        Apply( particle );
}

/*-------------------------------------------------------------------------*/

CDragAffector::CDragAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , drag( 0.0f )
    , keys()
    , quadratic( 0.0f )
    , speedLimit( 0.0f )
{
    mType = "GucefDrag";
    if ( createParamDictionary( "GucefDragAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "drag", "the velocity falls by exp( -drag * seconds )", Ogre::PT_REAL ), &g_drag );
        dictionary->addParameter( Ogre::ParameterDef( "keys", "groups of t drag: the drag over the normalised age, in place of 'drag'", Ogre::PT_STRING ), &g_dragKeys );
        dictionary->addParameter( Ogre::ParameterDef( "quadratic", "the drag by the square of the speed: dv/dt = -quadratic * |v| * v", Ogre::PT_REAL ), &g_quadratic );
        dictionary->addParameter( Ogre::ParameterDef( "speed_limit", "the highest speed, 0 for none", Ogre::PT_REAL ), &g_speedLimit );
    }
}

/*-------------------------------------------------------------------------*/

void
CDragAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed )
{
    const float constantKeep = drag > 0.0f ? std::exp( -drag * timeElapsed ) : 1.0f;
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
    {
        float keep = constantKeep;
        if ( !keys.empty() )
        {
            float atAge = 0.0f;
            CParticleAffectorUtils::Evaluate( keys, 1, AgeOf( particle ), &atAge );
            keep = atAge > 0.0f ? std::exp( -atAge * timeElapsed ) : 1.0f;
        }
        particle->mDirection *= keep;
        if ( quadratic > 0.0f )
            particle->mDirection /= 1.0f + quadratic * particle->mDirection.length() * timeElapsed;
        if ( speedLimit > 0.0f )
        {
            const float speed = particle->mDirection.length();
            if ( speed > speedLimit )
                particle->mDirection *= speedLimit / speed;
        }
    }
}

/*-------------------------------------------------------------------------*/

CVortexAffector::CVortexAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , axis( Ogre::Vector3::UNIT_Y )
    , tangential( 0.0f )
    , radial( 0.0f )
{
    mType = "GucefVortex";
    if ( createParamDictionary( "GucefVortexAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "axis", "the axis of the vortex in the space of the system", Ogre::PT_VECTOR3 ), &g_axis );
        dictionary->addParameter( Ogre::ParameterDef( "tangential", "the acceleration around the axis", Ogre::PT_REAL ), &g_tangential );
        dictionary->addParameter( Ogre::ParameterDef( "radial", "the acceleration away from the axis (negative: towards it)", Ogre::PT_REAL ), &g_radial );
    }
}

/*-------------------------------------------------------------------------*/

void
CVortexAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed )
{
    // the origin and the axis in the space the particles live in
    Ogre::Vector3 origin = Ogre::Vector3::ZERO;
    Ogre::Vector3 worldAxis = axis;
    if ( !system->getKeepParticlesInLocalSpace() && GUCEF_NULL != system->getParentNode() )
    {
        origin = system->getParentNode()->_getDerivedPosition();
        worldAxis = system->getParentNode()->_getDerivedOrientation() * axis;
    }
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
    {
        const Ogre::Vector3 offset = particle->mPosition - origin;
        Ogre::Vector3 out = offset - worldAxis * offset.dotProduct( worldAxis );
        const float distance = out.length();
        if ( distance < 1e-6f )
            continue;
        out /= distance;
        const Ogre::Vector3 around = worldAxis.crossProduct( out );
        particle->mDirection += ( around * tangential + out * radial ) * timeElapsed;
    }
}

/*-------------------------------------------------------------------------*/

CWindAffector::CWindAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , velocity( Ogre::Vector3::ZERO )
    , response( 0.0f )
{
    mType = "GucefWind";
    if ( createParamDictionary( "GucefWindAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "velocity", "the velocity of the wind in the space of the particles", Ogre::PT_VECTOR3 ), &g_windVelocity );
        dictionary->addParameter( Ogre::ParameterDef( "response", "how fast a particle takes the wind's velocity: by 1 - exp( -response * seconds )", Ogre::PT_REAL ), &g_windResponse );
    }
}

/*-------------------------------------------------------------------------*/

void
CWindAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed )
{
    if ( response <= 0.0f )
        return;
    const float take = 1.0f - std::exp( -response * timeElapsed );
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
        particle->mDirection += ( velocity - particle->mDirection ) * take;
}

/*-------------------------------------------------------------------------*/

COrbitAffector::COrbitAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , keys()
    , keysMax()
    , offset( Ogre::Vector3::ZERO )
    , worldAxes( false )
{
    mType = "GucefOrbit";
    if ( createParamDictionary( "GucefOrbitAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "keys", "t x y z radial: the angular velocity (radians per second about the axes of the system) and the speed away from the centre over the normalised age", Ogre::PT_STRING ), &g_orbitKeys );
        dictionary->addParameter( Ogre::ParameterDef( "keys_max", "t x y z radial: the other end of the random range of a particle", Ogre::PT_STRING ), &g_orbitKeysMax );
        dictionary->addParameter( Ogre::ParameterDef( "offset", "the centre of the orbit from the origin of the system, in its axes", Ogre::PT_VECTOR3 ), &g_orbitOffset );
        dictionary->addParameter( Ogre::ParameterDef( "world_axes", "the angular velocity is about the axes of the world, not of the system", Ogre::PT_BOOL ), &g_orbitWorldAxes );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
COrbitAffector::Move( const Ogre::Vector3& position, const Ogre::Vector3& centre, const Ogre::Vector3& angular, float radial, float seconds )
{
    Ogre::Vector3 relative = position - centre;
    const float rate = angular.length();
    if ( rate > 1e-12f )
        relative = Ogre::Quaternion( Ogre::Radian( rate * seconds ), angular / rate ) * relative;
    const float distance = relative.length();
    if ( 0.0f != radial && distance > 1e-6f )
    {
        // towards the centre a particle stops at it
        const float moved = distance + radial * seconds;
        relative *= ( moved > 0.0f ? moved : 0.0f ) / distance;
    }
    return centre + relative;
}

/*-------------------------------------------------------------------------*/

void
COrbitAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed )
{
    if ( keys.empty() )
        return;
    // the centre and the axes of the angular velocity in the space the particles live in
    Ogre::Vector3 centre = offset;
    Ogre::Quaternion axes = Ogre::Quaternion::IDENTITY;
    const Ogre::Node* node = system->getParentNode();
    if ( GUCEF_NULL != node )
    {
        const Ogre::Quaternion orientation = node->_getDerivedOrientation();
        if ( system->getKeepParticlesInLocalSpace() )
        {
            if ( worldAxes )
                axes = orientation.Inverse();
        }
        else
        {
            centre = node->_getDerivedPosition() + orientation * offset;
            if ( !worldAxes )
                axes = orientation;
        }
    }
    const bool random = keysMax.size() == keys.size();
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
    {
        const float age = AgeOf( particle );
        float values[ 4 ];
        CParticleAffectorUtils::Evaluate( keys, 4, age, values );
        if ( random )
        {
            float high[ 4 ];
            CParticleAffectorUtils::Evaluate( keysMax, 4, age, high );
            const float r = CParticleAffectorUtils::RandomOf( particle, OrbitSalt );
            for ( unsigned int i=0; i<4; ++i )
                values[ i ] += ( high[ i ] - values[ i ] ) * r;
        }
        const Ogre::Vector3 angular = axes * Ogre::Vector3( values[ 0 ], values[ 1 ], values[ 2 ] );
        particle->mPosition = Move( particle->mPosition, centre, angular, values[ 3 ], timeElapsed );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
