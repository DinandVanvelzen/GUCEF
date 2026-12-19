/*
 *  pluginglueOGRE: the light profiles (".gupies") of the scene in one float atlas texture for the lighting state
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

#include "OgreRoot.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#include "pluginglueOGRE_CLightProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H ? */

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

/** The number of steps of 'range' degrees by the smallest step between the angles (and 'wrap' when not 0), within 1 .. MaxSamples - 1 */
UInt32
StepCount( const MATERIAL::CLightProfile::TFloatVector& angles, Float32 range, bool wrap )
{GUCEF_TRACE;

    Float32 smallest = range;
    for ( size_t i=1; i<angles.size(); ++i )
    {
        const Float32 step = angles[ i ] - angles[ i - 1 ];
        if ( step > 0.0f && step < smallest )
            smallest = step;
    }
    if ( wrap && !angles.empty() )
    {
        const Float32 step = angles[ 0 ] + 360.0f - angles[ angles.size() - 1 ];
        if ( step > 0.0f && step < smallest )
            smallest = step;
    }
    const Float32 steps = floorf( range / smallest + 0.5f );
    if ( steps < 1.0f )
        return 1;
    if ( steps > (Float32) ( CLightProfileLibrary::MaxSamples - 1 ) )
        return CLightProfileLibrary::MaxSamples - 1;
    return (UInt32) steps;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLightProfileLibrary::CEntry::CEntry( void )
    : profile()
    , firstRow( 0 )
    , columns( 0 )
    , samples( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CLightProfileLibrary::GetAtlasTextureName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefLightProfileAtlas";
    return name;
}

/*-------------------------------------------------------------------------*/

CLightProfileLibrary::CLightProfileLibrary( void )
    : m_entries()
    , m_refused()
    , m_atlas()
    , m_width( 0 )
    , m_height( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLightProfileLibrary::~CLightProfileLibrary()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileLibrary::Load( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group )
{GUCEF_TRACE;

    if ( IsLoaded( resourceName ) )
        return true;
    CORE::CDataNode document;
    if ( !CMaterialGraphLibrary::LoadDocument( resourceName, group, document, problem ) )
        return false;
    // the codec gives the document as the root, or the root as the only child of an unnamed node
    const CORE::CDataNode* root = &document;
    if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
        root = root->GetFirstChild();
    MATERIAL::CLightProfile profile;
    if ( !profile.Deserialize( *root ) )
    {
        problem = "the resource " + resourceName + " is no light profile (format gupies)";
        return false;
    }
    if ( !Add( resourceName, profile, problem ) )
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_refused.insert( resourceName ).second )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLightProfileLibrary: " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileLibrary::Add( const CORE::CString& resourceName, const MATERIAL::CLightProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString validation;
    if ( !profile.IsValid( validation ) )
    {
        problem = "the light profile " + resourceName + " is refused: " + validation;
        return false;
    }
    MT::CScopeMutex lock( m_lock );
    const bool hadProfiles = !m_entries.empty();
    m_entries[ resourceName ].profile = profile;
    Rebuild( hadProfiles );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileLibrary::IsLoaded( const CORE::CString& resourceName ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_entries.end() != m_entries.find( resourceName );
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileLibrary::HasProfiles( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_entries.empty();
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileLibrary::GetProfile( const CORE::CString& resourceName, MATERIAL::CLightProfile& profile ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::const_iterator found = m_entries.find( resourceName );
    if ( found == m_entries.end() )
        return false;
    profile = (*found).second.profile;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileLibrary::GetShaderParameters( const CORE::CString& resourceName, Float32 parameters[ 4 ] ) const
{GUCEF_TRACE;

    parameters[ 0 ] = parameters[ 1 ] = parameters[ 2 ] = parameters[ 3 ] = 0.0f;
    MT::CScopeMutex lock( m_lock );
    TEntryMap::const_iterator found = m_entries.find( resourceName );
    if ( found == m_entries.end() )
        return false;
    const CEntry& entry = (*found).second;
    parameters[ 0 ] = (Float32) entry.firstRow;
    parameters[ 1 ] = (Float32) entry.columns;
    parameters[ 2 ] = (Float32) entry.samples;
    parameters[ 3 ] = 1.0f;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfileLibrary::GetTexel( UInt32 x, UInt32 y ) const
{GUCEF_TRACE;

    if ( x >= m_width || y >= m_height )
        return 0.0f;
    return m_atlas[ (size_t) y * m_width + x ];
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfileLibrary::Sample( const CORE::CString& resourceName, Float32 vertical, Float32 horizontal ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::const_iterator found = m_entries.find( resourceName );
    if ( found == m_entries.end() )
        return 1.0f;
    const CEntry& entry = (*found).second;

    // the steps of GUCEF_PBR_LightProfile in data/GucefPbr.glsl
    const Float32 n = (Float32) entry.samples;
    Float32 v = vertical / 180.0f;
    v = v < 0.0f ? 0.0f : ( v > 1.0f ? 1.0f : v );
    const Float32 x = v * ( n - 1.0f );
    const Float32 x0 = floorf( x );
    const Float32 x1 = x0 + 1.0f < n - 1.0f ? x0 + 1.0f : n - 1.0f;
    const Float32 fx = x - x0;
    Float32 row = (Float32) entry.firstRow;
    Float32 fy = 0.0f;
    if ( entry.columns > 0 )
    {
        Float32 h = fmodf( horizontal, 360.0f );
        if ( h < 0.0f )
            h += 360.0f;
        const Float32 r = h / 360.0f * (Float32) entry.columns;
        Float32 r0 = floorf( r );
        if ( r0 > (Float32) entry.columns - 1.0f )
            r0 = (Float32) entry.columns - 1.0f;
        fy = r - r0;
        row += r0;
    }
    const UInt32 y0 = (UInt32) row;
    const Float32 a = GetTexel( (UInt32) x0, y0 ) + ( GetTexel( (UInt32) x1, y0 ) - GetTexel( (UInt32) x0, y0 ) ) * fx;
    if ( 0 == entry.columns )
        return a;
    const Float32 b = GetTexel( (UInt32) x0, y0 + 1 ) + ( GetTexel( (UInt32) x1, y0 + 1 ) - GetTexel( (UInt32) x0, y0 + 1 ) ) * fx;
    return a + ( b - a ) * fy;
}

/*-------------------------------------------------------------------------*/

void
CLightProfileLibrary::GetAtlasSize( UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    width = m_width;
    height = m_height;
}

/*-------------------------------------------------------------------------*/

void
CLightProfileLibrary::Rebuild( bool hadProfiles )
{GUCEF_TRACE;

    // the layout: the rows of the profiles one after the other, as wide as the widest profile
    m_width = 1;
    m_height = 0;
    for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        CEntry& entry = (*i).second;
        entry.samples = StepCount( entry.profile.GetVerticalAngles(), 180.0f, false ) + 1;
        entry.columns = entry.profile.IsSymmetric() ? 0 : StepCount( entry.profile.GetHorizontalAngles(), 360.0f, true );
        if ( entry.columns > 0 && entry.columns < 2 )
            entry.columns = 2;
        entry.firstRow = m_height;
        m_height += entry.columns > 0 ? entry.columns + 1 : 1;
        m_width = entry.samples > m_width ? entry.samples : m_width;
    }
    if ( 0 == m_height )
        m_height = 1;

    m_atlas.assign( (size_t) m_width * m_height, 0.0f );
    for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        const CEntry& entry = (*i).second;
        const UInt32 rows = entry.columns > 0 ? entry.columns + 1 : 1;
        for ( UInt32 r=0; r<rows; ++r )
        {
            const Float32 horizontal = entry.columns > 0 ? 360.0f * (Float32) ( r % entry.columns ) / (Float32) entry.columns : 0.0f;
            for ( UInt32 s=0; s<entry.samples; ++s )
            {
                const Float32 vertical = 180.0f * (Float32) s / (Float32) ( entry.samples - 1 );
                m_atlas[ (size_t) ( entry.firstRow + r ) * m_width + s ] = entry.profile.Evaluate( vertical, horizontal );
            }
        }
    }
    Ogre::TexturePtr texture = FindTexture();
    if ( texture )
        UpdateTexture( *texture );

    // the lighting state samples the atlas only while there are profiles: its programs are made again
    const bool hasProfiles = !m_entries.empty();
    if ( hadProfiles != hasProfiles && GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
        Ogre::RTShader::ShaderGenerator::getSingleton().invalidateScheme( Ogre::MSN_SHADERGEN );
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CLightProfileLibrary::FindTexture( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
        return Ogre::TexturePtr();
    return Ogre::TextureManager::getSingleton().getByName( GetAtlasTextureName(), Ogre::RGN_INTERNAL );
}

/*-------------------------------------------------------------------------*/

void
CLightProfileLibrary::UpdateTexture( Ogre::Texture& texture )
{GUCEF_TRACE;

    if ( texture.getWidth() != m_width || texture.getHeight() != m_height )
    {
        // the same texture object at the new size: the texture units of the passes keep it
        texture.unload();
        texture.setWidth( m_width );
        texture.setHeight( m_height );
        texture.createInternalResources();
    }
    texture.getBuffer()->blitFromMemory( Ogre::PixelBox( m_width, m_height, 1, Ogre::PF_FLOAT32_R, &m_atlas[ 0 ] ) );
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CLightProfileLibrary::GetAtlasTexture( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    Ogre::TexturePtr texture = FindTexture();
    if ( texture )
        return texture;
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem() ||
         GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
        return texture;
    if ( m_atlas.empty() )
    {
        m_width = 1;
        m_height = 1;
        m_atlas.assign( 1, 0.0f );
    }
    texture = Ogre::TextureManager::getSingleton().createManual( GetAtlasTextureName(), Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D,
                                                                 m_width, m_height, 0, Ogre::PF_FLOAT32_R, Ogre::TU_DEFAULT );
    UpdateTexture( *texture );
    return texture;
}

/*-------------------------------------------------------------------------*/

void
CLightProfileLibrary::Remove( const CORE::CString& resourceName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::iterator found = m_entries.find( resourceName );
    if ( found == m_entries.end() )
        return;
    m_entries.erase( found );
    Rebuild( true );
}

/*-------------------------------------------------------------------------*/

void
CLightProfileLibrary::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const bool hadProfiles = !m_entries.empty();
    m_entries.clear();
    m_refused.clear();
    m_atlas.clear();
    m_width = 0;
    m_height = 0;
    Ogre::TexturePtr texture = FindTexture();
    if ( texture )
        Ogre::TextureManager::getSingleton().remove( texture );
    if ( hadProfiles && GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
        Ogre::RTShader::ShaderGenerator::getSingleton().invalidateScheme( Ogre::MSN_SHADERGEN );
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
