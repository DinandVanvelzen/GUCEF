/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreHlmsDatablock.h"
#include "OgreHlmsManager.h"
#include "OgreRenderable.h"
#include "OgreRootLayout.h"

#include "pluginglueOGRENEXT_COgreNextHlmsUnlit.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextHlmsUnlit::LibraryFolder = "Hlms/GucefUnlit/Any";
const char* const COgreNextHlmsUnlit::AirLibraryFolder = "Hlms/GucefAir/Any";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The slots before it are those of the read only buffers of the Unlit */
const Int32 FirstTextureSlot = 2;

const char* const InAirProperty = "gucef_unlit_air";
const char* const AddsProperty = "gucef_unlit_adds";
const char* const MultipliesProperty = "gucef_unlit_multiplies";
const char* const MultipliesTwiceProperty = "gucef_unlit_multiplies_twice";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextHlmsUnlit::COgreNextHlmsUnlit( Ogre::Archive* dataFolder, Ogre::ArchiveVec* libraryFolders )
    : Ogre::HlmsUnlit( dataFolder, libraryFolders )
    , m_listener()
    , m_graphPassData()
    , m_passData()
    , m_datablocksWithoutAir()
{GUCEF_TRACE;

    m_listener.SetFirstTextureSlot( FirstTextureSlot );
    m_listener.AddFeature( m_graphPassData );
    m_listener.AddFeature( m_passData );
    setListener( &m_listener );
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsUnlit::~COgreNextHlmsUnlit()
{GUCEF_TRACE;

    setListener( GUCEF_NULL );
    m_listener.RemoveFeature( m_passData );
    m_listener.RemoveFeature( m_graphPassData );
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsUnlit*
COgreNextHlmsUnlit::Get( Ogre::HlmsManager* hlmsManager )
{GUCEF_TRACE;

    return GUCEF_NULL != hlmsManager ? dynamic_cast< COgreNextHlmsUnlit* >( hlmsManager->getHlms( Ogre::HLMS_UNLIT ) ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsListener&
COgreNextHlmsUnlit::GetListener( void )
{GUCEF_TRACE;

    return m_listener;
}

/*-------------------------------------------------------------------------*/

COgreNextGraphPassData&
COgreNextHlmsUnlit::GetGraphPassData( void )
{GUCEF_TRACE;

    return m_graphPassData;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsUnlit::SetIsInAir( Ogre::HlmsDatablock& datablock, bool isInAir )
{GUCEF_TRACE;

    if ( isInAir == IsInAir( datablock ) )
        return;
    if ( isInAir )
        m_datablocksWithoutAir.erase( &datablock );
    else
        m_datablocksWithoutAir.insert( &datablock );

    const Ogre::vector< Ogre::Renderable* >::type& renderables = datablock.getLinkedRenderables();
    for ( size_t i=0; i<renderables.size(); ++i )
    {
        Ogre::uint32 hash = 0;
        Ogre::uint32 casterHash = 0;
        calculateHashFor( renderables[ i ], hash, casterHash );
        renderables[ i ]->_setHlmsHashes( hash, casterHash );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsUnlit::IsInAir( const Ogre::HlmsDatablock& datablock ) const
{GUCEF_TRACE;

    return m_datablocksWithoutAir.end() == m_datablocksWithoutAir.find( &datablock );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextHlmsUnlit::createDatablockImpl( Ogre::IdString datablockName, const Ogre::HlmsMacroblock* macroblock, const Ogre::HlmsBlendblock* blendblock, const Ogre::HlmsParamVec& paramVec )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* datablock = Ogre::HlmsUnlit::createDatablockImpl( datablockName, macroblock, blendblock, paramVec );
    // a datablock that was destroyed can have had the same address
    m_datablocksWithoutAir.erase( datablock );
    return datablock;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsCache
COgreNextHlmsUnlit::preparePassHash( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager )
{GUCEF_TRACE;

    // the base class makes a property of the slot: that of a pass before may not be in it
    mTexUnitSlotStart = mSamplerUnitSlotStart = FirstTextureSlot;
    const Ogre::HlmsCache cache = Ogre::HlmsUnlit::preparePassHash( shadowNode, casterPass, dualParaboloid, sceneManager );
    m_listener.BeginPass( cache.setProperties, casterPass );
    mTexUnitSlotStart = mSamplerUnitSlotStart = FirstTextureSlot + m_listener.getNumExtraPassTextures( cache.setProperties, casterPass );
    return cache;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsUnlit::setupRootLayout( Ogre::RootLayout& rootLayout )
{GUCEF_TRACE;

    Ogre::HlmsUnlit::setupRootLayout( rootLayout );

    // the textures of the pass are in the first set, those of the datablock behind them in the second
    const Ogre::uint16 count = m_listener.getNumExtraPassTextures( mSetProperties, 0 != getProperty( Ogre::HlmsBaseProp::ShadowCaster ) );
    static const Ogre::DescBindingTypes::DescBindingTypes types[ 2 ] = { Ogre::DescBindingTypes::Texture, Ogre::DescBindingTypes::Sampler };
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::DescBindingRange& baked = rootLayout.mDescBindingRanges[ 1 ][ types[ i ] ];
        const Ogre::uint16 own = (Ogre::uint16) ( baked.end - baked.start );
        baked.start = (Ogre::uint16) ( FirstTextureSlot + count );
        baked.end = (Ogre::uint16) ( baked.start + own );
        if ( 0 < count )
        {
            rootLayout.mDescBindingRanges[ 0 ][ types[ i ] ].start = (Ogre::uint16) FirstTextureSlot;
            rootLayout.mDescBindingRanges[ 0 ][ types[ i ] ].end = (Ogre::uint16) ( FirstTextureSlot + count );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsUnlit::calculateHashForPreCreate( Ogre::Renderable* renderable, Ogre::PiecesMap* inOutPieces )
{GUCEF_TRACE;

    Ogre::HlmsUnlit::calculateHashForPreCreate( renderable, inOutPieces );

    const Ogre::HlmsDatablock& datablock = *renderable->getDatablock();
    if ( renderable->getUseIdentityProjection() || renderable->getUseIdentityViewProjMatrixIsDynamic() || !IsInAir( datablock ) )
        return;
    setProperty( InAirProperty, 1 );

    const Ogre::HlmsBlendblock& blend = *datablock.getBlendblock( false );
    const Ogre::SceneBlendFactor source = blend.mSourceBlendFactor;
    const Ogre::SceneBlendFactor behind = blend.mDestBlendFactor;
    const bool isProduct = Ogre::SBF_DEST_COLOUR == source || Ogre::SBF_SOURCE_COLOUR == behind;
    if ( isProduct && ( Ogre::SBF_ZERO == behind || Ogre::SBF_SOURCE_COLOUR == behind ) && ( Ogre::SBF_ZERO == source || Ogre::SBF_DEST_COLOUR == source ) )
    {
        setProperty( MultipliesProperty, 1 );
        if ( Ogre::SBF_DEST_COLOUR == source && Ogre::SBF_SOURCE_COLOUR == behind )
            setProperty( MultipliesTwiceProperty, 1 );
    }
    else
    if ( isProduct || Ogre::SBO_ADD != blend.mBlendOperation || Ogre::SBF_ONE == behind || Ogre::SBF_ONE_MINUS_SOURCE_COLOUR == behind )
        setProperty( AddsProperty, 1 );
    else
    if ( Ogre::SBF_ONE == source && Ogre::SBF_ONE_MINUS_SOURCE_ALPHA == behind )
        setProperty( "gucef_premultiplied", 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsUnlit::notifyPropertiesMergedPreGenerationStep( void )
{GUCEF_TRACE;

    if ( 0 != getProperty( COgreNextHlmsPassFeature::PassFeaturesProperty ) )
    {
        // as in the PBS: the colours are linear
        setProperty( "hw_gamma_write", 1 );
        if ( 0 != getProperty( "gucef_volumetric_fog" ) )
            setProperty( Ogre::HlmsBaseProp::VPos, 1 );
        // stereo has another projection for each eye
        if ( 0 != getProperty( Ogre::HlmsBaseProp::InstancedStereo ) )
            setProperty( InAirProperty, 0 );
    }
    const bool isCaster = 0 != getProperty( Ogre::HlmsBaseProp::ShadowCaster );
    const Int32 endSlot = FirstTextureSlot + (Int32) m_listener.getNumExtraPassTextures( mSetProperties, isCaster );
    setProperty( "samplerStateStart", endSlot );
    // a shader without the pieces has no such textures to set
    if ( 0 != getProperty( InAirProperty ) )
        m_listener.SetTextureSlots( *this, mSetProperties, isCaster, endSlot );
    Ogre::HlmsUnlit::notifyPropertiesMergedPreGenerationStep();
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
