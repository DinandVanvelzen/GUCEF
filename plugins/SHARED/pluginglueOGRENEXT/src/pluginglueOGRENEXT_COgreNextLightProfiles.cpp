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

#include <string.h>

#include "OgreCamera.h"
#include "OgreDataStream.h"
#include "OgreHlmsPbs.h"
#include "OgreImage2.h"
#include "OgreLight.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#include "pluginglueOGRENEXT_COgreNextLightProfiles.h"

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

/** The number of steps about the axis that has every horizontal angle of a profile with even steps on a step, at most one per degree */
UInt32
GetColumnCount( const MATERIAL::CLightProfile::TFloatVector& angles )
{GUCEF_TRACE;

    Float32 smallest = 360.0f;
    for ( size_t i=0; i<angles.size(); ++i )
    {
        const Float32 step = i + 1 < angles.size() ? angles[ i + 1 ] - angles[ i ] : 360.0f - angles[ i ] + angles[ 0 ];
        if ( step > 0.001f && step < smallest )
            smallest = step;
    }
    const UInt32 count = (UInt32) ( 360.0f / smallest + 0.999f );
    return count < 360 ? count : 360;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 COgreNextLightProfiles::Order;
const UInt32 COgreNextLightProfiles::SampleCount;
const UInt32 COgreNextLightProfiles::MaxLights;

/*-------------------------------------------------------------------------*/

COgreNextLightProfiles::CProfile::CProfile( void )
    : name()
    , columns( 0 )
    , rows()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextLightProfiles::CRecord::CRecord( void )
    : light( GUCEF_NULL )
    , profile( -1 )
    , channel( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextLightProfiles::COgreNextLightProfiles( COgreNextHlmsPbs& hlms )
    : COgreNextHlmsPassFeature( Order )
    , m_hlms( &hlms )
    , m_texture( GUCEF_NULL )
    , m_profiles()
    , m_records()
{GUCEF_TRACE;

    m_hlms->GetListener().AddFeature( *this );
}

/*-------------------------------------------------------------------------*/

COgreNextLightProfiles::~COgreNextLightProfiles()
{GUCEF_TRACE;

    m_hlms->GetListener().RemoveFeature( *this );
    DestroyTexture();
}

/*-------------------------------------------------------------------------*/

void
COgreNextLightProfiles::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_records.size(); ++i )
        if ( GUCEF_NULL != m_records[ i ].light )
            m_records[ i ].light->_setLightProfileIdx( 0 );
    m_records.clear();
    m_profiles.clear();
    DestroyTexture();
}

/*-------------------------------------------------------------------------*/

void
COgreNextLightProfiles::DestroyTexture( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_texture )
        return;
    m_hlms->setLightProfilesTexture( GUCEF_NULL );
    Ogre::Root::getSingleton()._setLightProfilesInvHeight( 1.0f );
    m_texture->getTextureManager()->destroyTexture( m_texture );
    m_texture = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextLightProfiles::FindProfile( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_profiles.size(); ++i )
        if ( m_profiles[ i ].name == name )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLightProfiles::Has( const CORE::CString& name ) const
{GUCEF_TRACE;

    return FindProfile( name ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLightProfiles::Add( const CORE::CString& name, const MATERIAL::CLightProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
    {
        problem = "a light profile has no name";
        return false;
    }
    if ( !profile.IsValid( problem ) )
        return false;
    CProfile entry;
    entry.name = name;
    entry.columns = profile.IsSymmetric() ? 0 : GetColumnCount( profile.GetHorizontalAngles() );
    entry.rows.resize( (size_t) ( entry.columns + 1 ) * SampleCount );
    for ( UInt32 r=0; r<=entry.columns; ++r )
    {
        const Float32 horizontal = entry.columns > 0 ? 360.0f * (Float32) ( r % entry.columns ) / (Float32) entry.columns : 0.0f;
        for ( UInt32 i=0; i<SampleCount; ++i )
        {
            // the texel centres: the shader reads the angle over 180 degrees as the coordinate
            entry.rows[ (size_t) r * SampleCount + i ] = profile.Evaluate( ( (Float32) i + 0.5f ) * 180.0f / (Float32) SampleCount, horizontal );
        }
    }
    const Int32 place = FindProfile( name );
    if ( place >= 0 )
        m_profiles[ (size_t) place ] = entry;
    else
        m_profiles.push_back( entry );
    try
    {
        Upload();
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLightProfiles::Upload( void )
{GUCEF_TRACE;

    UInt32 rowCount = 1;
    for ( size_t i=0; i<m_profiles.size(); ++i )
        rowCount += m_profiles[ i ].columns + 1;
    // the place of a light in the list of the records goes through the height of the texture
    UInt32 height = 2 * MaxLights;
    while ( height < rowCount )
        height *= 2;
    if ( GUCEF_NULL == m_texture || m_texture->getHeight() != height )
    {
        DestroyTexture();
        static UInt32 counter = 0;
        const CORE::CString name = "GucefLightProfiles" + CORE::ToString( ++counter );
        m_texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
        m_texture->setResolution( SampleCount, height );
        m_texture->setPixelFormat( Ogre::PFG_R32_FLOAT );
        m_texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        m_texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
        m_hlms->setLightProfilesTexture( m_texture );
        Ogre::Root::getSingleton()._setLightProfilesInvHeight( 1.0f / (Ogre::Real) height );
    }

    Ogre::Image2 image;
    image.createEmptyImage( SampleCount, height, 1, Ogre::TextureTypes::Type2D, Ogre::PFG_R32_FLOAT );
    const Ogre::TextureBox box = image.getData( 0 );
    UInt32 y = 0;
    for ( UInt32 x=0; x<SampleCount; ++x )
        static_cast< Float32* >( box.at( 0, 0, 0 ) )[ x ] = 1.0f;
    ++y;
    for ( size_t i=0; i<m_profiles.size(); ++i )
        for ( UInt32 r=0; r<=m_profiles[ i ].columns; ++r, ++y )
            memcpy( box.at( 0, y, 0 ), &m_profiles[ i ].rows[ (size_t) r * SampleCount ], SampleCount * sizeof( Float32 ) );
    for ( ; y<height; ++y )
        memset( box.at( 0, y, 0 ), 0, SampleCount * sizeof( Float32 ) );
    image.uploadTo( m_texture, 0, 0 );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLightProfiles::Load( const CORE::CString& name, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        const Ogre::String group = resourceGroup.IsNULLOrEmpty() ? Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME : resourceGroup.STL_String();
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( name.STL_String(), group );
        const Ogre::String text = stream->getAsString();
        CORE::CDynamicBuffer buffer( text.c_str(), (UInt32) text.size(), true );
        CORE::CDynamicBufferAccess access( buffer );
        const CORE::CString codecName = CORE::ExtractFileExtention( name );
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        if ( codecName.IsNULLOrEmpty() || !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        {
            problem = "there is no data store codec '" + codecName + "' for the light profile " + name;
            return false;
        }
        CORE::CDataNode document;
        MATERIAL::CLightProfile profile;
        bool isRead = codec->BuildDataTree( &document, &access );
        if ( isRead )
        {
            // the codec gives the document as the root, or the root as the only child of an unnamed node
            const CORE::CDataNode* root = &document;
            if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
                root = root->GetFirstChild();
            isRead = profile.Deserialize( *root );
        }
        if ( isRead )
            return Add( name, profile, problem );
        problem = name + " is no light profile";
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

COgreNextLightProfiles::CRecord*
COgreNextLightProfiles::GetRecord( Ogre::Light& light )
{GUCEF_TRACE;

    if ( Ogre::Light::LT_SPOTLIGHT != light.getType() && Ogre::Light::LT_POINT != light.getType() )
        return GUCEF_NULL;
    size_t place = m_records.size();
    for ( size_t i=0; i<m_records.size(); ++i )
    {
        if ( m_records[ i ].light == &light )
            return &m_records[ i ];
        if ( GUCEF_NULL == m_records[ i ].light && place == m_records.size() )
            place = i;
    }
    if ( place == m_records.size() )
    {
        if ( place >= MaxLights )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextLightProfiles: the light " << light.getName().c_str() << " gets no profile or mask, " << MaxLights << " others have one" );
            return GUCEF_NULL;
        }
        m_records.push_back( CRecord() );
    }
    if ( GUCEF_NULL == m_texture )
        Upload();
    m_records[ place ].light = &light;
    light._setLightProfileIdx( (Ogre::uint16) ( place + 1 ) );
    return &m_records[ place ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextLightProfiles::Tidy( CRecord& record )
{GUCEF_TRACE;

    if ( record.profile >= 0 || record.channel >= 0 )
        return;
    record.light->_setLightProfileIdx( 0 );
    record = CRecord();
    while ( !m_records.empty() && GUCEF_NULL == m_records.back().light )
        m_records.pop_back();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLightProfiles::Assign( Ogre::Light& light, const CORE::CString& name )
{GUCEF_TRACE;

    const Int32 profile = FindProfile( name );
    if ( profile < 0 && !name.IsNULLOrEmpty() )
        return false;
    CRecord* record = GetRecord( light );
    if ( GUCEF_NULL == record )
        return name.IsNULLOrEmpty();
    record->profile = profile;
    Tidy( *record );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLightProfiles::SetMaskChannel( Ogre::Light& light, Int32 channel )
{GUCEF_TRACE;

    CRecord* record = GetRecord( light );
    if ( GUCEF_NULL == record )
        return channel < 0;
    record->channel = channel < 4 ? channel : -1;
    Tidy( *record );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextLightProfiles::GetLightCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_records.size(); ++i )
        count += GUCEF_NULL != m_records[ i ].light ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextLightProfiles::GetCapacity( void ) const
{GUCEF_TRACE;

    UInt32 capacity = m_records.empty() ? 0 : 8;
    while ( capacity < m_records.size() )
        capacity *= 2;
    return capacity;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLightProfiles::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || m_records.empty() )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_light_records", (Ogre::int32) GetCapacity() );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextLightProfiles::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || m_records.empty() ? 0 : ( 1 + 2 * GetCapacity() ) * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLightProfiles::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    const UInt32 capacity = GetCapacity();
    memset( data, 0, ( 1 + 2 * capacity ) * 4 * sizeof( Float32 ) );
    data[ 0 ] = (Float32) m_texture->getHeight();
    data[ 1 ] = 1.0f / data[ 0 ];
    const Ogre::Quaternion view = sceneManager.getCamerasInProgress().renderingCamera->getViewMatrix( true ).extractQuaternion();
    for ( size_t i=0; i<m_records.size(); ++i )
    {
        const CRecord& record = m_records[ i ];
        if ( GUCEF_NULL == record.light )
            continue;
        UInt32 firstRow = record.profile >= 0 ? 1 : 0;
        for ( Int32 p=0; p<record.profile; ++p )
            firstRow += m_profiles[ (size_t) p ].columns + 1;
        const Ogre::Node* node = record.light->getParentNode();
        const Ogre::Vector3 forward = view * record.light->getDerivedDirection();
        const Ogre::Vector3 right = GUCEF_NULL != node ? view * ( node->_getDerivedOrientation() * Ogre::Vector3::UNIT_X ) : Ogre::Vector3::UNIT_X;
        const Ogre::Vector3 up = right.crossProduct( forward );
        Float32* values = data + 4 + 8 * i;
        values[ 0 ] = (Float32) right.x;
        values[ 1 ] = (Float32) right.y;
        values[ 2 ] = (Float32) right.z;
        values[ 3 ] = (Float32) ( firstRow * 8 + (UInt32) ( record.channel + 1 ) );
        values[ 4 ] = (Float32) up.x;
        values[ 5 ] = (Float32) up.y;
        values[ 6 ] = (Float32) up.z;
        values[ 7 ] = record.profile >= 0 ? (Float32) m_profiles[ (size_t) record.profile ].columns : 0.0f;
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
