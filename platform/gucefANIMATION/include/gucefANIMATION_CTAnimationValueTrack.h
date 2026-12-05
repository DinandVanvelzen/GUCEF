/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CTANIMATIONVALUETRACK_H
#define GUCEF_ANIMATION_CTANIMATIONVALUETRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEMPLATES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The storage shared by the track kinds: an encoding with a frame rate or key times, the values and, for cubic keys,
 *  the incoming and outgoing tangents (slopes per second, as glTF cubic spline keys). The derived track classes check
 *  their values and offer the setters; a track that was never set has no keys.
 *
 *  Setting allocates; every query is realtime-safe.
 */
template < typename T >
class CTAnimationValueTrack
{
    public:

    typedef GUCEF::vector< Float32 > TTimeVector;
    typedef GUCEF::vector< T > TValueVector;

    CTAnimationValueTrack( void )
        : m_encoding( ANIMATIONTRACKENCODING_CONSTANT )
        , m_frameRate( 0.0f )
        , m_times()
        , m_values()
        , m_inTangents()
        , m_outTangents()
    {
    }

    TAnimationTrackEncoding GetEncoding( void ) const { return m_encoding; }

    UInt32 GetKeyCount( void ) const { return static_cast< UInt32 >( m_values.size() ); }

    /** Frames per second of a uniform track, 0 for other encodings */
    Float32 GetFrameRate( void ) const { return m_frameRate; }

    /** GetKeyCount() key times of a keyed track, NULL for constant and uniform tracks */
    const Float32* GetTimes( void ) const { return m_times.empty() ? GUCEF_NULL : &m_times[ 0 ]; }

    /** GetKeyCount() values, NULL for a track without keys */
    const T* GetValues( void ) const { return m_values.empty() ? GUCEF_NULL : &m_values[ 0 ]; }

    /** GetKeyCount() incoming tangents of a cubic track, NULL otherwise */
    const T* GetInTangents( void ) const { return m_inTangents.empty() ? GUCEF_NULL : &m_inTangents[ 0 ]; }

    /** GetKeyCount() outgoing tangents of a cubic track, NULL otherwise */
    const T* GetOutTangents( void ) const { return m_outTangents.empty() ? GUCEF_NULL : &m_outTangents[ 0 ]; }

    /** The time of the first key: 0 for constant and uniform tracks */
    Float32 GetStartTime( void ) const { return m_times.empty() ? 0.0f : m_times[ 0 ]; }

    /** The time of the last key: 0 for a constant track */
    Float32 GetEndTime( void ) const
    {
        if ( !m_times.empty() )
            return m_times[ m_times.size() - 1 ];
        if ( ANIMATIONTRACKENCODING_UNIFORM == m_encoding && m_values.size() > 1 )
            return static_cast< Float32 >( m_values.size() - 1 ) / m_frameRate;
        return 0.0f;
    }

    /** True when 'count' times are finite, not negative and strictly increasing */
    static bool AreValidTimes( const Float32* times, UInt32 count )
    {
        if ( GUCEF_NULL == times || 0 == count )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            // the comparisons are false for NaN
            if ( !( times[ i ] >= 0.0f && times[ i ] <= 1.0e9f ) )
                return false;
            if ( i > 0 && !( times[ i ] > times[ i-1 ] ) )
                return false;
        }
        return true;
    }

    protected:

    void Reset( void )
    {
        m_encoding = ANIMATIONTRACKENCODING_CONSTANT;
        m_frameRate = 0.0f;
        m_times.clear();
        m_values.clear();
        m_inTangents.clear();
        m_outTangents.clear();
    }

    void AssignConstant( const T& value )
    {
        const T copy = value;
        Reset();
        m_values.push_back( copy );
    }

    bool AssignUniform( Float32 frameRate, const T* values, UInt32 count )
    {
        if ( !( frameRate > 0.0f && frameRate <= 1.0e6f ) || GUCEF_NULL == values || 0 == count )
            return false;
        Reset();
        m_encoding = ANIMATIONTRACKENCODING_UNIFORM;
        m_frameRate = frameRate;
        m_values.assign( values, values + count );
        return true;
    }

    bool AssignKeyed( TAnimationTrackEncoding encoding, const Float32* times, const T* values, UInt32 count )
    {
        if ( !AreValidTimes( times, count ) || GUCEF_NULL == values )
            return false;
        Reset();
        m_encoding = encoding;
        m_times.assign( times, times + count );
        m_values.assign( values, values + count );
        return true;
    }

    bool AssignCubic( const Float32* times, const T* inTangents, const T* values, const T* outTangents, UInt32 count )
    {
        if ( GUCEF_NULL == inTangents || GUCEF_NULL == outTangents || !AssignKeyed( ANIMATIONTRACKENCODING_KEYED_CUBIC, times, values, count ) )
            return false;
        m_inTangents.assign( inTangents, inTangents + count );
        m_outTangents.assign( outTangents, outTangents + count );
        return true;
    }

    TValueVector& GetMutableValues( void ) { return m_values; }

    protected:

    TAnimationTrackEncoding m_encoding;
    Float32 m_frameRate;
    TTimeVector m_times;
    TValueVector m_values;
    TValueVector m_inTangents;
    TValueVector m_outTangents;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTANIMATIONVALUETRACK_H ? */
