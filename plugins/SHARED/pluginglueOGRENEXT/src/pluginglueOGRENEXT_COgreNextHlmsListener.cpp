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

#include "pluginglueOGRENEXT_COgreNextHlmsListener.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextHlmsListener::COgreNextHlmsListener( void )
    : Ogre::HlmsListener()
    , m_features()
    , m_textureCounts()
    , m_firstTextureSlot( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextHlmsListener::~COgreNextHlmsListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::AddFeature( COgreNextHlmsPassFeature& feature )
{GUCEF_TRACE;

    RemoveFeature( feature );
    TFeatureVector::iterator i = m_features.begin();
    while ( i != m_features.end() && (*i)->GetOrder() <= feature.GetOrder() )
        ++i;
    m_features.insert( i, &feature );
    m_textureCounts.assign( m_features.size(), 0 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::RemoveFeature( COgreNextHlmsPassFeature& feature )
{GUCEF_TRACE;

    for ( TFeatureVector::iterator i=m_features.begin(); i!=m_features.end(); ++i )
    {
        if ( (*i) == &feature )
        {
            m_features.erase( i );
            m_textureCounts.assign( m_features.size(), 0 );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextHlmsListener::GetFeatureCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_features.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 endSlot )
{GUCEF_TRACE;

    if ( m_features.empty() )
        return;
    // the features set properties: they get a copy of those that decided the number of textures
    const Ogre::HlmsPropertyVec merged( properties );
    Int32 slot = endSlot - (Int32) getNumExtraPassTextures( merged, casterPass );
    for ( size_t f=0; f<m_features.size(); ++f )
    {
        m_features[ f ]->SetTextureSlots( hlms, merged, casterPass, slot );
        slot += (Int32) m_features[ f ]->GetTextureCount( merged, casterPass );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::SetFirstTextureSlot( UInt32 slot )
{GUCEF_TRACE;

    m_firstTextureSlot = slot;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::BeginPass( const Ogre::HlmsPropertyVec& passProperties, bool casterPass )
{GUCEF_TRACE;

    for ( size_t f=0; f<m_features.size(); ++f )
        m_textureCounts[ f ] = m_features[ f ]->GetTextureCount( passProperties, casterPass );
}

/*-------------------------------------------------------------------------*/

Ogre::uint16
COgreNextHlmsListener::getNumExtraPassTextures( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t f=0; f<m_features.size(); ++f )
        count += m_features[ f ]->GetTextureCount( properties, casterPass );
    return (Ogre::uint16) count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::preparePassHash( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager, Ogre::Hlms* hlms )
{GUCEF_TRACE;

    for ( size_t f=0; f<m_features.size(); ++f )
        m_features[ f ]->SetPassProperties( *hlms, shadowNode, casterPass, dualParaboloid, *sceneManager );
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextHlmsListener::getPassBufferSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager ) const
{GUCEF_TRACE;

    UInt32 size = 0;
    for ( size_t f=0; f<m_features.size(); ++f )
        size += m_features[ f ]->GetPassDataSize( shadowNode, casterPass, dualParaboloid, *sceneManager );
    return size;
}

/*-------------------------------------------------------------------------*/

float*
COgreNextHlmsListener::preparePassBuffer( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager, float* passBufferPtr )
{GUCEF_TRACE;

    for ( size_t f=0; f<m_features.size(); ++f )
    {
        const UInt32 size = m_features[ f ]->GetPassDataSize( shadowNode, casterPass, dualParaboloid, *sceneManager );
        if ( size > 0 )
            m_features[ f ]->WritePassData( shadowNode, casterPass, dualParaboloid, *sceneManager, passBufferPtr );
        passBufferPtr += size / sizeof( float );
    }
    return passBufferPtr;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsListener::hlmsTypeChanged( bool casterPass, Ogre::CommandBuffer* commandBuffer, const Ogre::HlmsDatablock* datablock, size_t texUnit )
{GUCEF_TRACE;

    UInt32 slot = 0 < texUnit ? (UInt32) texUnit : m_firstTextureSlot;
    for ( size_t f=0; f<m_features.size(); ++f )
    {
        if ( m_textureCounts[ f ] > 0 )
            m_features[ f ]->BindTextures( *commandBuffer, casterPass, slot );
        slot += m_textureCounts[ f ];
    }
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
