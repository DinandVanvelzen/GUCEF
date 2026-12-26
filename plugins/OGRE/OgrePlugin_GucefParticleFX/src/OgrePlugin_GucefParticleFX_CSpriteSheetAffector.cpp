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

#include <stdlib.h>
#include <ctype.h>

#include "OgreColourValue.h"
#include "OgreMath.h"
#include "OgreVector.h"
#include "OgreParticle.h"
#include "OgreParticleSystem.h"
#include "OgreStringConverter.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H
#include "OgrePlugin_GucefParticleFX_CSpriteSheetAffector.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H
#include "OgrePlugin_GucefParticleFX_CTSpriteSheetParameters.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H ? */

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

/* the parameters of the texture animation */
Ogre::String GetSheet( const CSpriteSheetAffector& a ) { return Ogre::StringConverter::toString( a.GetRows() ) + " " + Ogre::StringConverter::toString( a.GetColumns() ); }
void SetSheet( CSpriteSheetAffector& a, const Ogre::String& v )
{
    const char* cursor = v.c_str();
    char* end = GUCEF_NULL;
    while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
        ++cursor;
    if ( '-' == *cursor )
        return;
    const unsigned long rows = strtoul( cursor, &end, 10 );
    if ( end == cursor )
        return;
    cursor = end;
    while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
        ++cursor;
    if ( '-' == *cursor )
        return;
    const unsigned long columns = strtoul( cursor, &end, 10 );
    if ( end != cursor )
        a.SetSheetSize( (unsigned int) rows, (unsigned int) columns );
}

CTParameter< CSpriteSheetAffector > g_sheet( GetSheet, SetSheet );

const unsigned int PhaseSalt = 0x27D4EB2Fu;
const unsigned int RowSalt = 0x165667B1u;
const unsigned int CurveSalt = 0x9E3779B1u;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteSheetAffector::CSpriteSheetAffector( Ogre::ParticleSystem* system )
    : Ogre::ParticleAffector( system )
    , m_animation()
    , m_rows( 1 )
    , m_columns( 1 )
{GUCEF_TRACE;

    mType = "GucefSpriteSheet";
    if ( createParamDictionary( "GucefSpriteSheetAffector" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "sheet", "The rows and the columns of the sprite sheet", Ogre::PT_STRING ), &g_sheet );
        CTSpriteSheetParameters< CSpriteSheetAffector >::AddTo( *dictionary );
    }
}

/*-------------------------------------------------------------------------*/

CSpriteSheetAnimation&
CSpriteSheetAffector::GetAnimation( void )
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

const CSpriteSheetAnimation&
CSpriteSheetAffector::GetAnimation( void ) const
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAffector::SetSheetSize( unsigned int rows, unsigned int columns )
{GUCEF_TRACE;

    m_rows = rows > 0 ? rows : 1;
    m_columns = columns > 0 ? columns : 1;
}

/*-------------------------------------------------------------------------*/

unsigned int
CSpriteSheetAffector::GetRows( void ) const
{GUCEF_TRACE;

    return m_rows;
}

/*-------------------------------------------------------------------------*/

unsigned int
CSpriteSheetAffector::GetColumns( void ) const
{GUCEF_TRACE;

    return m_columns;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAffector::_initParticle( Ogre::Particle* particle )
{GUCEF_TRACE;

    // the seed of the random values of the particle, new for every life in the same slot
    particle->mRandomTexcoordOffset = (Ogre::uint8) ( Ogre::Math::UnitRandom() * 255.0f );
    Apply( particle );
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAffector::_affectParticles( Ogre::ParticleSystem* system, Ogre::Real /* timeElapsed */ )
{GUCEF_TRACE;

    // without an animation the cell of the birth stays
    if ( m_animation.GetDuration() < 0.0f )
        return;
    GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )
        Apply( particle );
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetAffector::Apply( Ogre::Particle* particle ) const
{GUCEF_TRACE;

    const unsigned int seed = particle->mRandomTexcoordOffset;
    const float age = particle->mTotalTimeToLive > 0.0f ? 1.0f - particle->mTimeToLive / particle->mTotalTimeToLive : 0.0f;
    const unsigned int cell = m_animation.GetCell( age, particle->mTotalTimeToLive                             ,
                                                   CParticleAffectorUtils::RandomOf( particle, PhaseSalt + seed ),
                                                   CParticleAffectorUtils::RandomOf( particle, RowSalt + seed )  ,
                                                   CParticleAffectorUtils::RandomOf( particle, CurveSalt + seed ),
                                                   m_rows, m_columns                                             );
    particle->mTexcoordIndex = (Ogre::uint8) ( cell < 256 ? cell : 255 );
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
