/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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
#include <stdio.h>

#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreMaterial.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectPlayerImpl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The key of "no tint": the strength and the dissolve both quantize to 0 */
const UInt32 NoTintKey = 0xFFFFFFFFu;

/** Makes the names of the clones of two managers differ */
UInt32&
GetManagerCounter( void )
{GUCEF_TRACE;

    static UInt32 counter = 0;
    return counter;
}

/*-------------------------------------------------------------------------*/

UInt32
Quantize( Float32 value )
{GUCEF_TRACE;

    if ( !( value > 0.0f ) )
        return 0;
    if ( value >= 1.0f )
        return (UInt32) CEffectPlayer::TintSteps;
    return (UInt32) ( value * (Float32) CEffectPlayer::TintSteps + 0.5f );
}

/*-------------------------------------------------------------------------*/

UInt32
ColourByte( Float32 value )
{GUCEF_TRACE;

    if ( !( value > 0.0f ) )
        return 0;
    if ( value >= 1.0f )
        return 255;
    return (UInt32) ( value * 255.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

/** The tint state of a request: colour bytes, the strength steps and the dissolve steps */
UInt32
MakeKey( const CEffectTintManager::STintRequest& request )
{GUCEF_TRACE;

    const UInt32 strength = Quantize( request.strength );
    const UInt32 dissolve = Quantize( request.dissolve );
    if ( 0 == strength && 0 == dissolve )
        return NoTintKey;
    return ColourByte( request.colour.r ) | ( ColourByte( request.colour.g ) << 8 ) | ( ColourByte( request.colour.b ) << 16 ) |
           ( strength << 24 ) | ( dissolve << 28 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
KeyToText( UInt32 key )
{GUCEF_TRACE;

    char text[ 16 ];
    snprintf( text, sizeof( text ), "%08x", (unsigned int) key );
    return CORE::CString( text );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectTintManager                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

struct CEffectTintManager::SImpl
{
    /** The material a sub entity had before it was tinted */
    struct SOriginal
    {
        Ogre::Entity* entity;
        UInt32 subEntity;
        Ogre::String name;
        Ogre::String group;
    };

    struct STargetRecord
    {
        SEffectTargetState* target;
        GUCEF::vector< STintRequest > requests;
        GUCEF::vector< SOriginal > originals;
        UInt32 appliedKey;
        bool dirty;

        STargetRecord( void ) : target( GUCEF_NULL ), requests(), originals(), appliedKey( NoTintKey ), dirty( false ) {}
    };

    typedef GUCEF::map< const SEffectTargetState*, STargetRecord > TTargetMap;
    typedef GUCEF::map< Ogre::String, Ogre::String > TCloneMap;     /**< clone name to the group it is in */

    TTargetMap targets;
    TCloneMap clones;
    UInt32 sequence;
    CORE::CString prefix;

    SImpl( void ) : targets(), clones(), sequence( 0 ), prefix()
    {
        prefix = CORE::CString( "gupvfxtint" ) + CORE::UInt32ToString( ++GetManagerCounter() ) + "/";
    }

    /** True when the entity is one the target has now */
    static bool IsEntityOf( const SEffectTargetState& target, const Ogre::Entity* entity )
    {GUCEF_TRACE;

        for ( size_t i=0; i<target.description.entities.size(); ++i )
            if ( target.description.entities[ i ] == entity )
                return true;
        return false;
    }

    /** Puts the original materials back on the entities the target still has, and forgets the records of the others without touching them */
    void Restore( STargetRecord& record )
    {GUCEF_TRACE;

        for ( size_t i=0; i<record.originals.size(); ++i )
        {
            const SOriginal& original = record.originals[ i ];
            if ( !IsEntityOf( *record.target, original.entity ) )
                continue;
            try
            {
                if ( original.subEntity < original.entity->getNumSubEntities() )
                    original.entity->getSubEntity( original.subEntity )->setMaterialName( original.name, original.group );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectTintManager: The material \"" << original.name << "\" cannot be put back: " << e.getDescription() );
            }
        }
        record.originals.clear();
        record.appliedKey = NoTintKey;
    }

    const STintRequest* Winner( const STargetRecord& record ) const
    {GUCEF_TRACE;

        const STintRequest* winner = GUCEF_NULL;
        for ( size_t i=0; i<record.requests.size(); ++i )
        {
            const STintRequest& candidate = record.requests[ i ];
            if ( GUCEF_NULL == winner || candidate.priority > winner->priority ||
                 ( candidate.priority == winner->priority && candidate.sequence > winner->sequence ) )
                winner = &candidate;
        }
        return winner;
    }

    /** Changes the passes of a clone to the tint state: lit passes move towards the colour and glow, a dissolving one blends away */
    static void Tint( Ogre::Material& material, UInt32 key )
    {GUCEF_TRACE;

        const Float32 steps = (Float32) CEffectPlayer::TintSteps;
        const Ogre::ColourValue colour( (Float32) ( key & 0xFF ) / 255.0f, (Float32) ( ( key >> 8 ) & 0xFF ) / 255.0f, (Float32) ( ( key >> 16 ) & 0xFF ) / 255.0f );
        const Float32 strength = (Float32) ( ( key >> 24 ) & 0xF ) / steps;
        const Float32 dissolve = (Float32) ( ( key >> 28 ) & 0xF ) / steps;

        for ( unsigned short t=0; t<material.getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material.getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                if ( strength > 0.0f && pass->getLightingEnabled() )
                {
                    Ogre::ColourValue diffuse = pass->getDiffuse();
                    Ogre::ColourValue ambient = pass->getAmbient();
                    Ogre::ColourValue emissive = pass->getSelfIllumination();
                    diffuse.r += ( colour.r - diffuse.r ) * strength;
                    diffuse.g += ( colour.g - diffuse.g ) * strength;
                    diffuse.b += ( colour.b - diffuse.b ) * strength;
                    ambient.r += ( colour.r - ambient.r ) * strength;
                    ambient.g += ( colour.g - ambient.g ) * strength;
                    ambient.b += ( colour.b - ambient.b ) * strength;
                    emissive.r += colour.r * strength * 0.5f;
                    emissive.g += colour.g * strength * 0.5f;
                    emissive.b += colour.b * strength * 0.5f;
                    pass->setDiffuse( diffuse );
                    pass->setAmbient( ambient );
                    pass->setSelfIllumination( emissive );
                }
                if ( dissolve > 0.0f )
                {
                    Ogre::ColourValue diffuse = pass->getDiffuse();
                    diffuse.a *= 1.0f - dissolve;
                    pass->setDiffuse( diffuse );
                    pass->setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
                    pass->setDepthWriteEnabled( false );
                }
            }
        }
    }

    /** The clone of a material for a state, made on first use; an empty pointer when the original is not there */
    Ogre::MaterialPtr GetClone( const Ogre::String& name, const Ogre::String& group, UInt32 key )
    {GUCEF_TRACE;

        Ogre::MaterialManager& manager = Ogre::MaterialManager::getSingleton();
        const Ogre::String cloneName = ( prefix + name.c_str() + "#" + KeyToText( key ) ).STL_String();
        try
        {
            TCloneMap::const_iterator known = clones.find( cloneName );
            if ( known != clones.end() )
            {
                Ogre::MaterialPtr existing = manager.getByName( cloneName, (*known).second );
                if ( existing )
                    return existing;
                clones.erase( cloneName );
            }

            Ogre::MaterialPtr original = manager.getByName( name, group );
            if ( !original )
                return Ogre::MaterialPtr();
            Ogre::MaterialPtr clone = original->clone( cloneName, group );

            // the techniques of other schemes (the shader generator's) were made for the original: the resolver makes them for the clone
            for ( int t=(int) clone->getNumTechniques() - 1; t>=0; --t )
                if ( clone->getTechnique( (unsigned short) t )->getSchemeName() != Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
                    clone->removeTechnique( (unsigned short) t );

            Tint( *clone, key );
            clone->load();
            clones[ cloneName ] = group;
            return clone;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectTintManager: The tint of the material \"" << name << "\" cannot be made: " << e.getDescription() );
        }
        return Ogre::MaterialPtr();
    }

    void ApplyState( STargetRecord& record, UInt32 key )
    {GUCEF_TRACE;

        const SEffectTargetState& target = *record.target;

        // the records of entities the target no longer has are dropped without touching them: they may be gone
        for ( size_t i=0; i<record.originals.size(); )
        {
            if ( IsEntityOf( target, record.originals[ i ].entity ) )
                ++i;
            else
                record.originals.erase( record.originals.begin() + i );
        }

        for ( size_t e=0; e<target.description.entities.size(); ++e )
        {
            Ogre::Entity* entity = target.description.entities[ e ];
            if ( GUCEF_NULL == entity )
                continue;
            for ( UInt32 s=0; s<entity->getNumSubEntities(); ++s )
            {
                Ogre::SubEntity* sub = entity->getSubEntity( s );
                size_t found = record.originals.size();
                for ( size_t o=0; o<record.originals.size(); ++o )
                    if ( record.originals[ o ].entity == entity && record.originals[ o ].subEntity == s )
                    {
                        found = o;
                        break;
                    }
                if ( found == record.originals.size() )
                {
                    SOriginal original;
                    original.entity = entity;
                    original.subEntity = s;
                    original.name = sub->getMaterialName();
                    original.group = sub->getMaterial() ? sub->getMaterial()->getGroup() : Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME;
                    record.originals.push_back( original );
                }
                const SOriginal& original = record.originals[ found ];
                Ogre::MaterialPtr clone = GetClone( original.name, original.group, key );
                if ( clone )
                    sub->setMaterial( clone );
            }
        }
        record.appliedKey = key;
    }

    void DestroyClones( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() )
        {
            TCloneMap::const_iterator i = clones.begin();
            while ( i != clones.end() )
            {
                try
                {
                    Ogre::MaterialManager::getSingleton().remove( (*i).first, (*i).second );
                }
                catch ( const Ogre::Exception& e )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectTintManager: A material clone cannot be destroyed: " << e.getDescription() );
                }
                ++i;
            }
        }
        clones.clear();
    }
};

/*-------------------------------------------------------------------------*/

CEffectTintManager::CEffectTintManager( void )
    : m_impl( GUCEF_NEW SImpl() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectTintManager::~CEffectTintManager()
{GUCEF_TRACE;

    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CEffectTintManager::SetRequest( SEffectTargetState& target, const STintRequest& request )
{GUCEF_TRACE;

    SImpl::STargetRecord& record = m_impl->targets[ &target ];
    record.target = &target;
    record.dirty = true;
    for ( size_t i=0; i<record.requests.size(); ++i )
    {
        if ( record.requests[ i ].owner == request.owner )
        {
            // the order of arrival decides ties: a refresh keeps it
            const UInt32 sequence = record.requests[ i ].sequence;
            record.requests[ i ] = request;
            record.requests[ i ].sequence = sequence;
            return;
        }
    }
    STintRequest added = request;
    added.sequence = ++m_impl->sequence;
    record.requests.push_back( added );
}

/*-------------------------------------------------------------------------*/

void
CEffectTintManager::RemoveRequest( SEffectTargetState& target, const void* owner )
{GUCEF_TRACE;

    SImpl::TTargetMap::iterator found = m_impl->targets.find( &target );
    if ( found == m_impl->targets.end() )
        return;
    SImpl::STargetRecord& record = (*found).second;
    for ( size_t i=0; i<record.requests.size(); ++i )
    {
        if ( record.requests[ i ].owner == owner )
        {
            record.requests.erase( record.requests.begin() + i );
            record.dirty = true;
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectTintManager::ReleaseTarget( SEffectTargetState& target )
{GUCEF_TRACE;

    SImpl::TTargetMap::iterator found = m_impl->targets.find( &target );
    if ( found == m_impl->targets.end() )
        return;
    m_impl->Restore( (*found).second );
    m_impl->targets.erase( found );
}

/*-------------------------------------------------------------------------*/

void
CEffectTintManager::Apply( void )
{GUCEF_TRACE;

    SImpl::TTargetMap::iterator i = m_impl->targets.begin();
    while ( i != m_impl->targets.end() )
    {
        SImpl::STargetRecord& record = (*i).second;
        if ( !record.dirty )
        {
            ++i;
            continue;
        }
        record.dirty = false;

        const STintRequest* winner = m_impl->Winner( record );
        if ( GUCEF_NULL == winner )
        {
            // nothing wants a tint on this target any more
            m_impl->Restore( record );
            m_impl->targets.erase( i++ );
            continue;
        }

        const UInt32 key = MakeKey( *winner );
        if ( key != record.appliedKey )
        {
            if ( NoTintKey == key )
                m_impl->Restore( record );
            else
                m_impl->ApplyState( record, key );
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectTintManager::GetCloneCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_impl->clones.size();
}

/*-------------------------------------------------------------------------*/

void
CEffectTintManager::Shutdown( void )
{GUCEF_TRACE;

    SImpl::TTargetMap::iterator i = m_impl->targets.begin();
    while ( i != m_impl->targets.end() )
    {
        m_impl->Restore( (*i).second );
        ++i;
    }
    m_impl->targets.clear();
    m_impl->DestroyClones();
}

/*-------------------------------------------------------------------------*/

void
CEffectTintManager::Abandon( void )
{GUCEF_TRACE;

    m_impl->targets.clear();
    m_impl->clones.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Colours the entities of the target of the effect: the layer refreshes its request every step and the manager
 *  resolves the winner per target. Only lit passes take the colour (materials that do not use lighting have no
 *  diffuse, ambient or emissive to move); a dissolve blends every pass away.
 */
class CEffectTintLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectTintLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_target( GUCEF_NULL )
        , m_fadingOut( false )
        , m_lastFade( 1.0f )
        , m_lastLayerAge( 0.0f )
    {GUCEF_TRACE;
    }

    virtual ~CEffectTintLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& /*services*/, const SEffectLayerFrame& /*frame*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return true;
    }

    virtual void Update( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_lastFade = frame.fade;
        m_lastLayerAge = frame.layerAge;

        // the target of the effect can change (SetTarget): the request moves with it
        if ( frame.target != m_target )
        {
            if ( GUCEF_NULL != m_target )
                services.tints->RemoveRequest( *m_target, this );
            m_target = frame.target;
        }
        if ( GUCEF_NULL == m_target )
            return;

        // beyond the cull distance nothing plays
        if ( frame.culled )
        {
            services.tints->RemoveRequest( *m_target, this );
            return;
        }

        Float32 flash = 1.0f;
        if ( m_layer.tintFlashRate > 0.0f )
            flash = 0.5f + 0.5f * sinf( 6.28318530718f * m_layer.tintFlashRate * frame.flashPhase );

        CEffectTintManager::STintRequest request;
        request.owner = this;
        request.priority = m_layer.tintPriority;
        request.sequence = 0;
        request.colour = Ogre::ColourValue( m_layer.colour.r, m_layer.colour.g, m_layer.colour.b, m_layer.colour.a );
        request.strength = m_layer.tintStrength * m_layer.GetAlphaAt( frame.layerNormalizedTime ) * m_layer.colour.a * flash * frame.fade;
        request.strength = request.strength < 0.0f ? 0.0f : ( request.strength > 1.0f ? 1.0f : request.strength );
        request.dissolve = 0 == m_layer.tintDissolveCurve.GetPointCount() ? 0.0f : m_layer.tintDissolveCurve.Evaluate( frame.layerNormalizedTime );
        request.dissolve = request.dissolve < 0.0f ? 0.0f : ( request.dissolve > 1.0f ? 1.0f : request.dissolve );
        services.tints->SetRequest( *m_target, request );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fadingOut = true;
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the tint fades with the effect, or ends with the layer's own duration
        return m_fadingOut && ( m_lastFade <= 0.0f || ( m_layer.duration > 0.0f && m_lastLayerAge >= m_layer.duration ) );
    }

    virtual void Stop( SEffectLayerServices& services ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_target )
            services.tints->RemoveRequest( *m_target, this );
        m_target = GUCEF_NULL;
    }

    private:

    SEffectTargetState* m_target;
    bool m_fadingOut;
    Float32 m_lastFade;
    Float32 m_lastLayerAge;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateTintLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectTintLayer( layer );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
