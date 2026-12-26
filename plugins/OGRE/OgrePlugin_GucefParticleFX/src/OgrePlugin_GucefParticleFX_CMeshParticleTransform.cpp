/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <cmath>
#include <algorithm>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "OgreMatrix3.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#include "OgrePlugin_GucefParticleFX_CMeshParticleTransform.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const unsigned int SaltEntry = 0x4D455348;
const unsigned int SaltScale = 0x5343414C;
const unsigned int SaltStartRotation = 0x524F5400;
const unsigned int SaltRotationRate = 0x52415400;

inline float
Lerp( float a, float b, float t )
{
    return a + ( b - a ) * t;
}

inline Ogre::Vector3
Lerp( const Ogre::Vector3& a, const Ogre::Vector3& b, const float* t )
{
    return Ogre::Vector3( Lerp( a.x, b.x, t[ 0 ] ), Lerp( a.y, b.y, t[ 1 ] ), Lerp( a.z, b.z, t[ 2 ] ) );
}

/** The axes of an order, the first applied first */
void
GetAxes( EMeshParticleEulerOrder order, unsigned int axes[ 3 ] )
{
    static const unsigned int table[ 6 ][ 3 ] = { { 0, 1, 2 }, { 0, 2, 1 }, { 1, 0, 2 }, { 1, 2, 0 }, { 2, 0, 1 }, { 2, 1, 0 } };
    const unsigned int index = (unsigned int) order < 6 ? (unsigned int) order : 4;
    for ( unsigned int i=0; i<3; ++i )
        axes[ i ] = table[ index ][ i ];
}

Ogre::Vector3
GetUnitAxis( unsigned int axis )
{
    return 0 == axis ? Ogre::Vector3::UNIT_X : ( 1 == axis ? Ogre::Vector3::UNIT_Y : Ogre::Vector3::UNIT_Z );
}

/** A unit vector at a right angle to 'v' */
Ogre::Vector3
GetPerpendicular( const Ogre::Vector3& v )
{
    const Ogre::Vector3 other = fabsf( v.x ) < 0.9f ? Ogre::Vector3::UNIT_X : Ogre::Vector3::UNIT_Y;
    Ogre::Vector3 result = v.crossProduct( other );
    result.normalise();
    return result;
}

Ogre::Quaternion
GetArc( const Ogre::Vector3& from, const Ogre::Vector3& to )
{
    return from.getRotationTo( to, GetPerpendicular( from ) );
}

}


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

SMeshParticleEntry::SMeshParticleEntry( void )
    : mesh()
    , weight( 1.0f )
    , scale( 1.0f, 1.0f, 1.0f )
    , rotation( Ogre::Quaternion::IDENTITY )
    , pivot( Ogre::Vector3::ZERO )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
SMeshParticleEntry::Parse( const Ogre::String& value )
{GUCEF_TRACE;

    const char* cursor = value.c_str();
    while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
        ++cursor;
    if ( '\0' == *cursor )
        return false;
    const char* meshStart = cursor;
    while ( '\0' != *cursor && !isspace( (unsigned char) *cursor ) )
        ++cursor;
    mesh.assign( meshStart, (size_t) ( cursor - meshStart ) );

    bool isFirst = true;
    while ( '\0' != *cursor )
    {
        while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
            ++cursor;
        if ( '\0' == *cursor )
            break;
        const char* tokenStart = cursor;
        while ( '\0' != *cursor && !isspace( (unsigned char) *cursor ) )
            ++cursor;
        const size_t tokenLen = (size_t) ( cursor - tokenStart );
        float v[ 4 ];
        if ( 5 == tokenLen && 0 == memcmp( tokenStart, "scale", 5 ) )
        {
            for ( int i=0; i<3; ++i )
            {
                char* end = GUCEF_NULL;
                v[ i ] = strtof( cursor, &end );
                if ( end == cursor ) return false;
                cursor = end;
            }
            scale = Ogre::Vector3( v[ 0 ], v[ 1 ], v[ 2 ] );
        }
        else if ( 8 == tokenLen && 0 == memcmp( tokenStart, "rotation", 8 ) )
        {
            for ( int i=0; i<4; ++i )
            {
                char* end = GUCEF_NULL;
                v[ i ] = strtof( cursor, &end );
                if ( end == cursor ) return false;
                cursor = end;
            }
            rotation = Ogre::Quaternion( v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] );     // w x y z
            rotation.normalise();
        }
        else if ( 5 == tokenLen && 0 == memcmp( tokenStart, "pivot", 5 ) )
        {
            for ( int i=0; i<3; ++i )
            {
                char* end = GUCEF_NULL;
                v[ i ] = strtof( cursor, &end );
                if ( end == cursor ) return false;
                cursor = end;
            }
            pivot = Ogre::Vector3( v[ 0 ], v[ 1 ], v[ 2 ] );
        }
        else if ( 9 == tokenLen && 0 == memcmp( tokenStart, "materials", 9 ) )
        {
            // the rest of the value: a material per submesh, - keeps the material the mesh has
            while ( '\0' != *cursor )
            {
                while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
                    ++cursor;
                if ( '\0' == *cursor )
                    break;
                const char* matStart = cursor;
                while ( '\0' != *cursor && !isspace( (unsigned char) *cursor ) )
                    ++cursor;
                const size_t matLen = (size_t) ( cursor - matStart );
                if ( 1 == matLen && '-' == *matStart )
                    materials.push_back( Ogre::String() );
                else
                    materials.push_back( Ogre::String( matStart, matLen ) );
            }
        }
        else if ( isFirst )
        {
            // the weight
            char* end = GUCEF_NULL;
            weight = strtof( tokenStart, &end );
            if ( end != cursor )
                return false;
        }
        else
            return false;
        isFirst = false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

SMeshParticleSettings::SMeshParticleSettings( void )
    : referenceSize( 1.0f )
    , entries()
    , overrideMaterials()
    , facing( MESHFACING_DEFAULT )
    , facingAxis( Ogre::Vector3::UNIT_X )
    , upAxis( Ogre::Vector3::UNIT_Y )
    , lockedAxisEnabled( false )
    , lockedAxis( Ogre::Vector3::UNIT_Y )
    , lockedAxisWorld( false )
    , scaleMin( 1.0f, 1.0f, 1.0f )
    , scaleMax( 1.0f, 1.0f, 1.0f )
    , scaleUniform( true )
    , startRotationMin( Ogre::Vector3::ZERO )
    , startRotationMax( Ogre::Vector3::ZERO )
    , rotationRateMin( Ogre::Vector3::ZERO )
    , rotationRateMax( Ogre::Vector3::ZERO )
    , rotationOrder( MESHEULER_ZXY )
    , subUvColumns( 1 )
    , subUvRows( 1 )
    , subUvBlend( false )
    , subUvFramesPerLife( 0.0f )
    , subUvStart( 0.0f )
    , subUvFrameCount( 0 )
    , sort( MESHSORT_NONE )
    , maxCameraDistance( 0.0f )
    , minCameraDistance( 0.0f )
    , lodLevel( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

unsigned int
SMeshParticleSettings::GetInstanceTexCoordCount( void ) const
{GUCEF_TRACE;

    return subUvBlend ? 6 : 5;
}

/*-------------------------------------------------------------------------*/

SMeshParticleInput::SMeshParticleInput( void )
    : position( Ogre::Vector3::ZERO )
    , direction( Ogre::Vector3::ZERO )
    , width( 1.0f )
    , age( 0.0f )
    , totalLife( 1.0f )
    , texcoordIndex( 0 )
    , cameraPosition( Ogre::Vector3::ZERO )
    , cameraForward( -Ogre::Vector3::UNIT_Z )
    , entryRandom( 0.0f )
{GUCEF_TRACE;

    for ( unsigned int i=0; i<3; ++i )
        scaleRandom[ i ] = startRotationRandom[ i ] = rotationRateRandom[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
SMeshParticleInput::SetRandomsOf( const void* particle )
{GUCEF_TRACE;

    entryRandom = CParticleAffectorUtils::RandomOf( particle, SaltEntry );
    scaleRandom[ 0 ] = CParticleAffectorUtils::RandomOf( particle, SaltScale );
    scaleRandom[ 1 ] = CParticleAffectorUtils::RandomOf( particle, SaltScale + 1 );
    scaleRandom[ 2 ] = CParticleAffectorUtils::RandomOf( particle, SaltScale + 2 );
    for ( unsigned int a=0; a<3; ++a )
    {
        startRotationRandom[ a ] = CParticleAffectorUtils::RandomOf( particle, SaltStartRotation + a );
        rotationRateRandom[ a ] = CParticleAffectorUtils::RandomOf( particle, SaltRotationRate + a );
    }
}

/*-------------------------------------------------------------------------*/

SMeshParticleResult::SMeshParticleResult( void )
    : entry( 0 )
    , isMirrored( false )
{GUCEF_TRACE;

    for ( unsigned int i=0; i<12; ++i )
        rows[ i ] = ( 0 == i || 5 == i || 10 == i ) ? 1.0f : 0.0f;
    uvRect[ 0 ] = uvRect[ 1 ] = 0.0f;
    uvRect[ 2 ] = uvRect[ 3 ] = 1.0f;
    blend[ 0 ] = blend[ 1 ] = blend[ 2 ] = blend[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleTransform::ChooseEntry( const SMeshParticleSettings& settings, float random )
{GUCEF_TRACE;

    float total = 0.0f;
    for ( size_t i=0; i<settings.entries.size(); ++i )
        total += settings.entries[ i ].weight > 0.0f ? settings.entries[ i ].weight : 0.0f;
    if ( settings.entries.empty() )
        return 0;
    if ( total <= 0.0f )
        return 0;
    const float target = random * total;
    float cumulative = 0.0f;
    for ( size_t i=0; i<settings.entries.size(); ++i )
    {
        cumulative += settings.entries[ i ].weight > 0.0f ? settings.entries[ i ].weight : 0.0f;
        if ( target < cumulative )
            return (unsigned int) i;
    }
    return (unsigned int) settings.entries.size() - 1;
}

/*-------------------------------------------------------------------------*/

Ogre::Quaternion
CMeshParticleTransform::GetEulerRotation( const Ogre::Vector3& degrees, EMeshParticleEulerOrder order )
{GUCEF_TRACE;

    unsigned int axes[ 3 ];
    GetAxes( order, axes );
    Ogre::Quaternion result = Ogre::Quaternion::IDENTITY;
    for ( unsigned int i=0; i<3; ++i )
    {
        const Ogre::Quaternion step( Ogre::Degree( degrees[ axes[ i ] ] ), GetUnitAxis( axes[ i ] ) );
        result = step * result;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

Ogre::Quaternion
CMeshParticleTransform::GetFacingRotation( const SMeshParticleSettings& settings, const SMeshParticleInput& input )
{GUCEF_TRACE;

    if ( MESHFACING_DEFAULT == settings.facing )
        return Ogre::Quaternion::IDENTITY;

    Ogre::Vector3 target = Ogre::Vector3::ZERO;
    switch ( settings.facing )
    {
        case MESHFACING_VELOCITY: target = input.direction; break;
        case MESHFACING_CAMERA_POSITION: target = input.cameraPosition - input.position; break;
        case MESHFACING_CAMERA_PLANE: target = -input.cameraForward; break;
        default: break;
    }

    Ogre::Vector3 axis = settings.facingAxis;
    axis.normalise();
    Ogre::Vector3 locked = settings.lockedAxis;
    locked.normalise();
    if ( settings.lockedAxisEnabled )
        target -= locked * target.dotProduct( locked );
    if ( target.squaredLength() < 1e-12f )
    {
        // nothing to face: the velocity of a particle at rest keeps the mesh as it is; a target along the locked axis has no direction
        // in the plane, any direction of the plane is as good
        const bool isAtRest = MESHFACING_VELOCITY == settings.facing && input.direction.squaredLength() < 1e-12f;
        if ( isAtRest || !settings.lockedAxisEnabled )
            return Ogre::Quaternion::IDENTITY;
        target = GetPerpendicular( locked );
    }
    target.normalise();

    Ogre::Quaternion facing = GetArc( axis, target );
    if ( settings.lockedAxisEnabled )
    {
        // spin about the facing direction until the up axis lies in the plane of the direction and the locked axis
        Ogre::Vector3 up = facing * settings.upAxis;
        up.normalise();
        const Ogre::Vector3 upFlat = up - target * up.dotProduct( target );
        const Ogre::Vector3 lockedFlat = locked - target * locked.dotProduct( target );
        if ( upFlat.squaredLength() > 1e-12f && lockedFlat.squaredLength() > 1e-12f )
        {
            Ogre::Vector3 u = upFlat; u.normalise();
            Ogre::Vector3 l = lockedFlat; l.normalise();
            const float cosine = std::max( -1.0f, std::min( 1.0f, u.dotProduct( l ) ) );
            const float sine = target.dotProduct( u.crossProduct( l ) );
            const float angle = atan2f( sine, cosine );
            facing = Ogre::Quaternion( Ogre::Radian( angle ), target ) * facing;
        }
    }
    return facing;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleTransform::GetFrame( const SMeshParticleSettings& settings, const SMeshParticleInput& input, unsigned int& frame, float& fraction, unsigned int& nextFrame )
{GUCEF_TRACE;

    const unsigned int sheet = std::max( 1u, settings.subUvColumns * settings.subUvRows );
    fraction = 0.0f;
    if ( settings.subUvFramesPerLife > 0.0f && input.totalLife > 0.0f )
    {
        // the animation loops over its frames from the first one
        const unsigned int count = std::min( sheet, settings.subUvFrameCount > 0 ? settings.subUvFrameCount : sheet );
        const unsigned int first = std::min( sheet - 1, (unsigned int) std::max( 0.0f, settings.subUvStart ) );
        const float position = std::max( 0.0f, input.age / input.totalLife ) * settings.subUvFramesPerLife;
        const float whole = floorf( position );
        fraction = position - whole;
        const unsigned long long index = (unsigned long long) whole;
        frame = std::min( sheet - 1, first + (unsigned int) ( index % count ) );
        nextFrame = std::min( sheet - 1, first + (unsigned int) ( ( index + 1 ) % count ) );
    }
    else
    {
        frame = std::min( input.texcoordIndex, sheet - 1 );
        nextFrame = std::min( frame + 1, sheet - 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleTransform::Compute( const SMeshParticleSettings& settings, const SMeshParticleInput& input, SMeshParticleResult& result )
{GUCEF_TRACE;

    result.entry = ChooseEntry( settings, input.entryRandom );
    const SMeshParticleEntry defaultEntry;
    const SMeshParticleEntry& entry = result.entry < settings.entries.size() ? settings.entries[ result.entry ] : defaultEntry;

    const float factor = settings.referenceSize > 0.0f ? input.width / settings.referenceSize : input.width;
    Ogre::Vector3 scale;
    if ( settings.scaleUniform )
    {
        const float r = input.scaleRandom[ 0 ];
        const float uniform[ 3 ] = { r, r, r };
        scale = Lerp( settings.scaleMin, settings.scaleMax, uniform );
    }
    else
        scale = Lerp( settings.scaleMin, settings.scaleMax, input.scaleRandom );
    scale *= factor;

    Ogre::Vector3 degrees;
    for ( unsigned int a=0; a<3; ++a )
    {
        const float start = Lerp( settings.startRotationMin[ a ], settings.startRotationMax[ a ], input.startRotationRandom[ a ] );
        const float rate = Lerp( settings.rotationRateMin[ a ], settings.rotationRateMax[ a ], input.rotationRateRandom[ a ] );
        degrees[ a ] = start + rate * input.age;
    }
    const Ogre::Quaternion rotation = GetFacingRotation( settings, input ) * GetEulerRotation( degrees, settings.rotationOrder );

    Ogre::Matrix3 r;
    rotation.ToRotationMatrix( r );
    Ogre::Matrix3 entryRotation;
    entry.rotation.ToRotationMatrix( entryRotation );
    // linear part: R * S * Re * Se
    Ogre::Matrix3 linear = Ogre::Matrix3::ZERO;
    for ( unsigned int row=0; row<3; ++row )
        for ( unsigned int column=0; column<3; ++column )
        {
            float sum = 0.0f;
            for ( unsigned int k=0; k<3; ++k )
                sum += r[ row ][ k ] * scale[ k ] * entryRotation[ k ][ column ];
            linear[ row ][ column ] = sum * entry.scale[ column ];
        }
    const Ogre::Vector3 pivot( scale.x * entry.pivot.x, scale.y * entry.pivot.y, scale.z * entry.pivot.z );
    const Ogre::Vector3 translation = input.position + r * pivot;
    for ( unsigned int row=0; row<3; ++row )
    {
        for ( unsigned int column=0; column<3; ++column )
            result.rows[ row * 4 + column ] = linear[ row ][ column ];
        result.rows[ row * 4 + 3 ] = translation[ row ];
    }
    result.isMirrored = linear.Determinant() < 0.0f;

    // the frame in the sheet
    const unsigned int columns = std::max( 1u, settings.subUvColumns );
    const unsigned int rows = std::max( 1u, settings.subUvRows );
    unsigned int frame = 0, next = 0;
    float fraction = 0.0f;
    GetFrame( settings, input, frame, fraction, next );
    result.uvRect[ 0 ] = (float) ( frame % columns ) / (float) columns;
    result.uvRect[ 1 ] = (float) ( frame / columns ) / (float) rows;
    result.uvRect[ 2 ] = 1.0f / (float) columns;
    result.uvRect[ 3 ] = 1.0f / (float) rows;
    if ( settings.subUvBlend )
    {
        result.blend[ 0 ] = (float) ( next % columns ) / (float) columns;
        result.blend[ 1 ] = (float) ( next / columns ) / (float) rows;
        result.blend[ 2 ] = fraction;
        result.blend[ 3 ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
