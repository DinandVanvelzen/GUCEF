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

#include "OgreHlmsSamplerblock.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreTextureGpu.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextSurfaceMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

namespace {

const Ogre::PbsTextureTypes UserSlot = Ogre::PBSM_ROUGHNESS;
const Ogre::Real PictureAnisotropy = 8.0f;

}

/*-------------------------------------------------------------------------*/

COgreNextSurfaceMaterial::COgreNextSurfaceMaterial( const char* codePiece )
    : m_hlms( GUCEF_NULL )
    , m_datablock( GUCEF_NULL )
    , m_codePiece( codePiece )
    , m_offset( 0 )
    , m_values()
    , m_code()
    , m_hasTransition( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSurfaceMaterial::~COgreNextSurfaceMaterial()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSurfaceMaterial::CreateValues( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, UInt32 valueCount, CORE::CString& problem )
{GUCEF_TRACE;

    Release();
    const UInt32 offset = hlms.GetParameterBuffer().Allocate( valueCount );
    if ( 0 == offset )
    {
        problem = "the parameter buffer is full";
        return false;
    }
    m_hlms = &hlms;
    m_datablock = &datablock;
    m_offset = offset;
    m_values.assign( (size_t) valueCount * 4, 0.0f );
    datablock.setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
    datablock.setUserValue( 0, Ogre::Vector4( (Ogre::Real) offset, 0.0f, 0.0f, 0.0f ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hlms )
        return;
    m_hlms->SetMaterialExtension( *m_datablock, COgreNextMaterialExtension() );
    for ( UInt32 t=0; t<Ogre::PBSM_REFLECTION; ++t )
        if ( GUCEF_NULL != m_datablock->getTexture( (Ogre::uint8) t ) )
            m_datablock->setTexture( (Ogre::PbsTextureTypes) t, (Ogre::TextureGpu*) GUCEF_NULL );
    m_datablock->setUserValue( 0, Ogre::Vector4::ZERO );
    m_hlms->GetParameterBuffer().Free( m_offset, (UInt32) ( m_values.size() / 4 ) );
    m_hlms = GUCEF_NULL;
    m_datablock = GUCEF_NULL;
    m_offset = 0;
    m_values.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSurfaceMaterial::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_hlms;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPbsDatablock*
COgreNextSurfaceMaterial::GetDatablock( void ) const
{GUCEF_TRACE;

    return m_datablock;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::WriteValue( UInt32 index )
{GUCEF_TRACE;

    m_hlms->GetParameterBuffer().Write( m_offset + index, &m_values[ (size_t) index * 4 ], 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetValue( UInt32 index, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    if ( (size_t) index * 4 >= m_values.size() )
        return;
    Float32* value = &m_values[ (size_t) index * 4 ];
    value[ 0 ] = x;
    value[ 1 ] = y;
    value[ 2 ] = z;
    value[ 3 ] = w;
    WriteValue( index );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetComponent( UInt32 index, UInt32 component, Float32 value )
{GUCEF_TRACE;

    if ( (size_t) index * 4 >= m_values.size() )
        return;
    m_values[ (size_t) index * 4 + component ] = value;
    WriteValue( index );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetColour( UInt32 index, const Float32 colour[ 3 ] )
{GUCEF_TRACE;

    SetValue( index, colour[ 0 ], colour[ 1 ], colour[ 2 ], GetComponent( index, 3 ) );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSurfaceMaterial::GetComponent( UInt32 index, UInt32 component ) const
{GUCEF_TRACE;

    const size_t place = (size_t) index * 4 + component;
    return place < m_values.size() ? m_values[ place ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetMapArea( Float32 x, Float32 z, Float32 sizeX, Float32 sizeZ )
{GUCEF_TRACE;

    SetValue( 0, x, z, sizeX > 0.0f ? 1.0f / sizeX : 0.0f, sizeZ > 0.0f ? 1.0f / sizeZ : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetTransition( bool isOn )
{GUCEF_TRACE;

    m_hasTransition = isOn;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetCode( const CORE::CString& code )
{GUCEF_TRACE;

    m_code = code;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetUserValue( UInt32 index, const Float32 values[ 4 ] )
{GUCEF_TRACE;

    if ( index < UserValueCount )
        SetValue( GetUserValueIndex() + index, values[ 0 ], values[ 1 ], values[ 2 ], values[ 3 ] );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSurfaceMaterial::SetTextureOfSlot( Ogre::PbsTextureTypes slot, Ogre::TextureGpu* texture, ESampling sampling )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_datablock )
        return false;
    if ( GUCEF_NULL != texture && Ogre::TextureTypes::Type2DArray != texture->getTextureType() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSurfaceMaterial: the texture " << texture->getNameStr().c_str() << " is no array" );
        return false;
    }
    Ogre::HlmsSamplerblock sampler;
    sampler.setAddressingMode( SAMPLING_PICTURE == sampling ? Ogre::TAM_WRAP : Ogre::TAM_CLAMP );
    if ( SAMPLING_PICTURE == sampling )
    {
        sampler.setFiltering( Ogre::TFO_ANISOTROPIC );
        sampler.mMaxAnisotropy = PictureAnisotropy;
    }
    else
        sampler.setFiltering( SAMPLING_MAP == sampling ? Ogre::TFO_BILINEAR : Ogre::TFO_NONE );
    m_datablock->setTextureUvSource( slot, 0 );
    m_datablock->setTexture( slot, texture, &sampler );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextSurfaceMaterial::GetTextureOfSlot( Ogre::PbsTextureTypes slot ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_datablock ? m_datablock->getTexture( (Ogre::uint8) slot ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSurfaceMaterial::IsSigned( const Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    return GUCEF_NULL != texture && Ogre::PixelFormatGpuUtils::isSigned( texture->getPixelFormat() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::SetUserTexture( Ogre::TextureGpu* texture, bool isFiltered )
{GUCEF_TRACE;

    SetTextureOfSlot( UserSlot, texture, isFiltered ? SAMPLING_MAP : SAMPLING_POINT_MAP );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSurfaceMaterial::Apply( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hlms )
        return;
    typedef COgreNextMaterialExtension TExtension;
    TExtension extension;
    extension.SetProperty( "gucef_graph", 1 );
    extension.SetProperty( "gucef_graph_ps", 1, TExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_graph_ps_position", 1, TExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_graph_ps_normal", 1, TExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_graph_ps_parameters", 1, TExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_graph_normal_world", 1, TExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_graph_occlusion", 1, TExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_parameters", 1, TExtension::PASS_COLOUR );
    if ( m_hasTransition )
    {
        extension.SetProperty( "gucef_surface_transition", 1 );
        extension.SetProperty( "gucef_graph_vs", 1 );
        extension.SetProperty( "gucef_graph_vs_uv1", 1 );
        extension.SetProperty( "gucef_graph_offset", 1 );
        extension.SetUsesObjectData( true );
    }
    AddProperties( extension );
    if ( !m_code.IsNULLOrEmpty() )
        extension.SetPiece( Ogre::PixelShader, m_codePiece, m_code, TExtension::PASS_COLOUR );
    m_hlms->SetMaterialExtension( *m_datablock, extension );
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
