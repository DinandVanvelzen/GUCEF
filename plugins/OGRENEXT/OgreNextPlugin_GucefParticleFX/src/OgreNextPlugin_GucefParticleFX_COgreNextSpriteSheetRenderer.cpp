/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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
#include <algorithm>

#include "OgreBillboard.h"
#include "OgreBillboardSet.h"
#include "OgreParticle.h"
#include "OgreMath.h"
#include "OgreStringConverter.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextSpriteSheetRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Ogre::String GetTexcoordStart( const COgreNextSpriteSheetRenderer& r ) { return Ogre::StringConverter::toString( r.GetTexcoordStart() ); }
void SetTexcoordStart( COgreNextSpriteSheetRenderer& r, const Ogre::String& v ) { r.SetTexcoordStart( (Ogre::uint32) std::max( 0, Ogre::StringConverter::parseInt( v, 0 ) ) ); }
Ogre::String GetTexcoordCount( const COgreNextSpriteSheetRenderer& r ) { return Ogre::StringConverter::toString( r.GetTexcoordCount() ); }
void SetTexcoordCount( COgreNextSpriteSheetRenderer& r, const Ogre::String& v ) { r.SetTexcoordCount( (Ogre::uint32) std::max( 0, Ogre::StringConverter::parseInt( v, 0 ) ) ); }
Ogre::String GetDuration( const COgreNextSpriteSheetRenderer& r ) { return Ogre::StringConverter::toString( r.GetDuration() ); }
void SetDuration( COgreNextSpriteSheetRenderer& r, const Ogre::String& v ) { r.SetDuration( Ogre::StringConverter::parseReal( v, 0.0f ) ); }
Ogre::String GetRandomOffset( const COgreNextSpriteSheetRenderer& r ) { return Ogre::StringConverter::toString( r.GetRandomOffset() ); }
void SetRandomOffset( COgreNextSpriteSheetRenderer& r, const Ogre::String& v ) { r.SetRandomOffset( Ogre::StringConverter::parseBool( v, false ) ); }

CTParameter< COgreNextSpriteSheetRenderer > g_texcoordStart( GetTexcoordStart, SetTexcoordStart );
CTParameter< COgreNextSpriteSheetRenderer > g_texcoordCount( GetTexcoordCount, SetTexcoordCount );
CTParameter< COgreNextSpriteSheetRenderer > g_duration( GetDuration, SetDuration );
CTParameter< COgreNextSpriteSheetRenderer > g_randomOffset( GetRandomOffset, SetRandomOffset );

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String COgreNextSpriteSheetRenderer::TypeName = "gucef_sprite_sheet";

/*-------------------------------------------------------------------------*/

COgreNextSpriteSheetRenderer::COgreNextSpriteSheetRenderer( Ogre::IdType id, Ogre::ObjectMemoryManager* memoryManager, Ogre::SceneManager* sceneManager )
    : Ogre::v1::BillboardParticleRenderer( id, memoryManager, sceneManager )
    , m_texcoordStart( 0 )
    , m_texcoordCount( 0 )
    , m_duration( 0.0f )
    , m_randomOffset( false )
    , m_lastTimeToLive()
    , m_phases()
    , m_frames()
{GUCEF_TRACE;

    // the dictionary of the billboard renderer is shared by all of its instances: the parameters of this type go into a dictionary of their own that repeats the ones of the billboard renderer
    if ( createParamDictionary( "GucefSpriteSheetRenderer" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "billboard_type", "The type of billboard to use: point, oriented_common, oriented_self, perpendicular_common or perpendicular_self", Ogre::PT_STRING ), &msBillboardTypeCmd );
        dictionary->addParameter( Ogre::ParameterDef( "billboard_origin", "Where a billboard appears in relation to its position, such as center or top_left", Ogre::PT_STRING ), &msBillboardOriginCmd );
        dictionary->addParameter( Ogre::ParameterDef( "billboard_rotation_type", "vertex: rotate the vertices around the facing direction; texcoord: rotate the texture coordinates", Ogre::PT_STRING ), &msBillboardRotationTypeCmd );
        dictionary->addParameter( Ogre::ParameterDef( "common_direction", "The common orientation of the particles of the type oriented_common and perpendicular_common", Ogre::PT_VECTOR3 ), &msCommonDirectionCmd );
        dictionary->addParameter( Ogre::ParameterDef( "common_up_vector", "The common up vector of the particles of the type perpendicular_self and perpendicular_common", Ogre::PT_VECTOR3 ), &msCommonUpVectorCmd );
        dictionary->addParameter( Ogre::ParameterDef( "point_rendering", "Whether the particles are points instead of quads", Ogre::PT_BOOL ), &msPointRenderingCmd );
        dictionary->addParameter( Ogre::ParameterDef( "accurate_facing", "Whether the particles face the camera by the relative position instead of the camera direction", Ogre::PT_BOOL ), &msAccurateFacingCmd );
        dictionary->addParameter( Ogre::ParameterDef( "stacks", "The rows of the sprite sheet", Ogre::PT_INT ), &msTextureStacksCmd );
        dictionary->addParameter( Ogre::ParameterDef( "slices", "The columns of the sprite sheet", Ogre::PT_INT ), &msTextureSlicesCmd );
        dictionary->addParameter( Ogre::ParameterDef( "texcoord_start", "The first cell of the animation", Ogre::PT_INT ), &g_texcoordStart );
        dictionary->addParameter( Ogre::ParameterDef( "texcoord_count", "The number of cells of the animation, 0 for all from the first one on", Ogre::PT_INT ), &g_texcoordCount );
        dictionary->addParameter( Ogre::ParameterDef( "duration", "The seconds of one pass over the cells, 0 for the life of the particle, below 0 for no animation", Ogre::PT_REAL ), &g_duration );
        dictionary->addParameter( Ogre::ParameterDef( "random_offset", "Whether every particle starts at a random cell of the animation", Ogre::PT_BOOL ), &g_randomOffset );
    }
}

/*-------------------------------------------------------------------------*/

COgreNextSpriteSheetRenderer::~COgreNextSpriteSheetRenderer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextSpriteSheetRenderer::getType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSpriteSheetRenderer::SetTexcoordStart( Ogre::uint32 start )
{GUCEF_TRACE;

    m_texcoordStart = start;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextSpriteSheetRenderer::GetTexcoordStart( void ) const
{GUCEF_TRACE;

    return m_texcoordStart;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSpriteSheetRenderer::SetTexcoordCount( Ogre::uint32 count )
{GUCEF_TRACE;

    m_texcoordCount = count;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextSpriteSheetRenderer::GetTexcoordCount( void ) const
{GUCEF_TRACE;

    return m_texcoordCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSpriteSheetRenderer::SetDuration( float duration )
{GUCEF_TRACE;

    m_duration = duration;
}

/*-------------------------------------------------------------------------*/

float
COgreNextSpriteSheetRenderer::GetDuration( void ) const
{GUCEF_TRACE;

    return m_duration;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSpriteSheetRenderer::SetRandomOffset( bool randomOffset )
{GUCEF_TRACE;

    m_randomOffset = randomOffset;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSpriteSheetRenderer::GetRandomOffset( void ) const
{GUCEF_TRACE;

    return m_randomOffset;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Ogre::uint32 >&
COgreNextSpriteSheetRenderer::GetFrames( void ) const
{GUCEF_TRACE;

    return m_frames;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextSpriteSheetRenderer::ComputeFrame( float timeToLive, float totalTimeToLive, float phase, Ogre::uint32 cellCount, Ogre::uint32 start, Ogre::uint32 count, float duration )
{GUCEF_TRACE;

    if ( cellCount < 2 )
        return 0;
    if ( start >= cellCount )
        start = cellCount - 1;
    Ogre::uint32 available = cellCount - start;
    if ( 0 == count || count > available )
        count = available;

    // below 0 no animation: the cell that the phase picks stays
    if ( duration < 0.0f )
        return start + ( (Ogre::uint32) floorf( phase * (float) count ) % count );

    float age = totalTimeToLive > 0.0f ? 1.0f - timeToLive / totalTimeToLive : 0.0f;
    if ( age < 0.0f )
        age = 0.0f;
    else if ( age > 1.0f )
        age = 1.0f;
    const float speed = duration > 0.0f && totalTimeToLive > 0.0f ? totalTimeToLive / duration : 1.0f;
    const float position = ( age * speed + phase ) * (float) count;
    const long cell = (long) floorf( position );
    long index = cell % (long) count;
    if ( index < 0 )
        index += (long) count;
    return start + (Ogre::uint32) index;
}

/*-------------------------------------------------------------------------*/

float
COgreNextSpriteSheetRenderer::GetPhaseOf( const Ogre::Particle* particle )
{GUCEF_TRACE;

    if ( !m_randomOffset )
        return 0.0f;

    // the remaining life only decreases: a larger value than at the last update is a new particle in the slot of an old one
    GUCEF::map< const Ogre::Particle*, float >::iterator last = m_lastTimeToLive.find( particle );
    if ( last == m_lastTimeToLive.end() )
    {
        m_lastTimeToLive[ particle ] = particle->mTimeToLive;
        const float phase = Ogre::Math::UnitRandom();
        m_phases[ particle ] = phase;
        return phase;
    }
    if ( particle->mTimeToLive > last->second )
        m_phases[ particle ] = Ogre::Math::UnitRandom();
    last->second = particle->mTimeToLive;
    return m_phases[ particle ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextSpriteSheetRenderer::_updateRenderQueue( Ogre::RenderQueue* queue                           ,
                                                  Ogre::Camera* camera                               ,
                                                  const Ogre::Camera* lodCamera                      ,
                                                  Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                                  bool cullIndividually                              ,
                                                  Ogre::RenderableArray& outRenderables              )
{GUCEF_TRACE;

    mBillboardSet->setCullIndividually( cullIndividually );
    mBillboardSet->_notifyCurrentCamera( camera, lodCamera );

    const Ogre::uint32 cellCount = mTextureStacks * mTextureSlices;
    m_frames.clear();
    mBillboardSet->beginBillboards( currentParticles.size() );
    for ( Ogre::list< Ogre::Particle* >::type::iterator i = currentParticles.begin(); i != currentParticles.end(); ++i )
    {
        Ogre::Particle* p = *i;
        // the fields of a billboard that the setters reach are set through them: a new billboard per particle starts without own dimensions and without a texture rectangle
        Ogre::v1::Billboard bb( p->mPosition, mBillboardSet, p->mColour );
        if ( mBillboardSet->getBillboardType() == Ogre::v1::BBT_ORIENTED_SELF ||
             mBillboardSet->getBillboardType() == Ogre::v1::BBT_PERPENDICULAR_SELF )
        {
            bb.mDirection = p->mDirection;
            bb.mDirection.normalise();
        }
        bb.setRotation( p->mRotation );
        if ( p->hasOwnDimensions() )
            bb.setDimensions( p->getOwnWidth(), p->getOwnHeight() );

        if ( cellCount > 1 )
        {
            const Ogre::uint32 frame = ComputeFrame( p->mTimeToLive, p->mTotalTimeToLive, GetPhaseOf( p ), cellCount, m_texcoordStart, m_texcoordCount, m_duration );
            m_frames.push_back( frame );
            bb.setTexcoordIndex( static_cast< Ogre::uint16 >( frame ) );
        }
        mBillboardSet->injectBillboard( bb, camera );
    }
    mBillboardSet->endBillboards();

    mBillboardSet->_updateRenderQueueImpl( queue, camera, lodCamera );

    outRenderables.clear();
    outRenderables.push_back( mBillboardSet );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
