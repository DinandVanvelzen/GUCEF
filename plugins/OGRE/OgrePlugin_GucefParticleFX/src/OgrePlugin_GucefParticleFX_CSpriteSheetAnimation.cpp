/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, drag and vortex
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#include "OgrePlugin_GucefParticleFX_CSpriteSheetAnimation.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H ? */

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The largest part of a pass or a life below its end: the end belongs to the last cell */
const float LastPart = 0.99999f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteSheetAnimation::CSpriteSheetAnimation( void )
    : m_start( 0 )
    , m_count( 0 )
    , m_duration( 0.0f )
    , m_cycles( 1.0f )
    , m_startPhaseLow( 0.0f )
    , m_startPhaseHigh( 0.0f )
    , m_randomRow( false )
    , m_frameCurve()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAnimation::SetStart( unsigned int start )
{GUCEF_TRACE;

    m_start = start;
}

/*-------------------------------------------------------------------------*/

unsigned int
CSpriteSheetAnimation::GetStart( void ) const
{GUCEF_TRACE;

    return m_start;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAnimation::SetCount( unsigned int count )
{GUCEF_TRACE;

    m_count = count;
}

/*-------------------------------------------------------------------------*/

unsigned int
CSpriteSheetAnimation::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAnimation::SetDuration( float duration )
{GUCEF_TRACE;

    m_duration = duration;
}

/*-------------------------------------------------------------------------*/

float
CSpriteSheetAnimation::GetDuration( void ) const
{GUCEF_TRACE;

    return m_duration;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAnimation::SetCycles( float cycles )
{GUCEF_TRACE;

    m_cycles = cycles;
}

/*-------------------------------------------------------------------------*/

float
CSpriteSheetAnimation::GetCycles( void ) const
{GUCEF_TRACE;

    return m_cycles;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAnimation::SetStartPhase( float low, float high )
{GUCEF_TRACE;

    m_startPhaseLow = low;
    m_startPhaseHigh = high;
}

/*-------------------------------------------------------------------------*/

float
CSpriteSheetAnimation::GetStartPhaseLow( void ) const
{GUCEF_TRACE;

    return m_startPhaseLow;
}

/*-------------------------------------------------------------------------*/

float
CSpriteSheetAnimation::GetStartPhaseHigh( void ) const
{GUCEF_TRACE;

    return m_startPhaseHigh;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAnimation::SetRandomRow( bool randomRow )
{GUCEF_TRACE;

    m_randomRow = randomRow;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetAnimation::GetRandomRow( void ) const
{GUCEF_TRACE;

    return m_randomRow;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetAnimation::SetFrameCurve( const Ogre::String& keys )
{GUCEF_TRACE;

    if ( Ogre::String::npos == keys.find_first_not_of( " \t" ) )
    {
        m_frameCurve.clear();
        return true;
    }
    return CParticleAffectorUtils::ParseKeys( keys, 2, m_frameCurve );
}

/*-------------------------------------------------------------------------*/

Ogre::String
CSpriteSheetAnimation::GetFrameCurve( void ) const
{GUCEF_TRACE;

    return CParticleAffectorUtils::KeysToString( m_frameCurve );
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetAnimation::IsRandom( void ) const
{GUCEF_TRACE;

    return m_randomRow || m_startPhaseLow != m_startPhaseHigh || !m_frameCurve.empty();
}

/*-------------------------------------------------------------------------*/

unsigned int
CSpriteSheetAnimation::GetCell( float age, float life, float phaseRandom, float rowRandom, float curveRandom, unsigned int rows, unsigned int columns ) const
{GUCEF_TRACE;

    unsigned int cells = rows * columns;
    unsigned int base = 0;
    if ( m_randomRow && rows > 1 )
    {
        const unsigned int row = (unsigned int) ( rowRandom * (float) rows );
        base = ( row < rows ? row : rows - 1 ) * columns;
        cells = columns;
    }
    if ( cells < 2 )
        return base;
    const unsigned int start = m_start < cells ? m_start : cells - 1;
    const unsigned int available = cells - start;
    const unsigned int count = 0 == m_count || m_count > available ? available : m_count;

    age = age < 0.0f ? 0.0f : ( age > LastPart ? LastPart : age );
    float passes = 0.0f;
    if ( m_duration > 0.0f )
        passes = age * ( life > 0.0f ? life / m_duration : 1.0f );
    else
    if ( 0.0f == m_duration )
    {
        float part = age;
        if ( !m_frameCurve.empty() )
        {
            float range[ 2 ];
            CParticleAffectorUtils::Evaluate( m_frameCurve, 2, age, range );
            part = range[ 0 ] + ( range[ 1 ] - range[ 0 ] ) * curveRandom;
            part = part > LastPart ? LastPart : part;
        }
        passes = part * m_cycles;
    }
    const float position = ( passes + m_startPhaseLow + ( m_startPhaseHigh - m_startPhaseLow ) * phaseRandom ) * (float) count;
    long index = (long) floorf( position ) % (long) count;
    if ( index < 0 )
        index += (long) count;
    return base + start + (unsigned int) index;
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
