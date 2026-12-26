/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include <algorithm>

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#include "assetcookerOGRENEXT_CMaterialPlan.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H ? */

#include "assetcookerOGRENEXT_CMaterialTextureDeriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialTextureDeriver::CMaterialTextureDeriver( const ASSETCONVERTER::CAssetScene& scene         ,
                                                  ASSETCONVERTER::CTextureCooker& textures         ,
                                                  ASSETCONVERTER::CConversionReport& report        )
    : m_scene( scene )
    , m_textures( textures )
    , m_report( report )
    , m_references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaterialTextureDeriver::AddReference( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString path = m_textures.ToVfsPath( name );
    if ( m_references.end() == std::find( m_references.begin(), m_references.end(), path ) )
        m_references.push_back( path );
}

/*-------------------------------------------------------------------------*/

void
CMaterialTextureDeriver::AdaptFormats( ASSETCONVERTER::CCookProfile& profile )
{GUCEF_TRACE;

    // the PBS takes the x of a BC3 normal from the alpha channel
    CORE::CString& normals = profile.m_textureFormats[ ASSETCONVERTER::TEXTUREUSAGE_NORMAL ];
    if ( normals == "BC1" || normals == "BC3" )
        normals = "BC5";
    CORE::CString& masks = profile.m_textureFormats[ ASSETCONVERTER::TEXTUREUSAGE_MASK ];
    if ( masks == "BC1" )
        masks = "BC4";
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::Cook( const ASSETCONVERTER::CAssetTextureReference& reference, ASSETCONVERTER::CTextureCooker::TReader reader, CORE::CString& name, Float32 alphaCutoff )
{GUCEF_TRACE;

    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= m_scene.m_textures.size() )
        return false;
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.m_textures[ reference.textureIndex ];
    if ( !m_textures.Cook( texture, name, m_report, reader, alphaCutoff ) )
        return false;
    if ( !texture.IsCube() )
    {
        AddReference( name );
        return true;
    }
    CORE::CString::StringVector faces;
    ASSETCONVERTER::CTextureCooker::GetCubeFaceNames( name, faces );
    for ( size_t f=0; f<faces.size(); ++f )
        AddReference( faces[ f ] );
    return true;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetTexture
CMaterialTextureDeriver::MakeDerived( const ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& suffix, ASSETCONVERTER::TTextureUsage usage ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetTexture& source = m_scene.m_textures[ reference.textureIndex ];
    ASSETCONVERTER::CAssetTexture derived;
    derived.m_name = source.m_name + "_" + suffix;
    derived.m_usage = usage;
    derived.m_wrapS = source.m_wrapS;
    derived.m_wrapT = source.m_wrapT;
    derived.m_maxSize = source.m_maxSize;
    if ( !source.m_sources.empty() )
        derived.m_sources.push_back( source.m_sources[ 0 ] );
    return derived;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::CookDerived( const ASSETCONVERTER::CAssetTexture& derived, ASSETCONVERTER::CTextureCooker::TReader reader, CORE::CString& name )
{GUCEF_TRACE;

    if ( derived.m_sources.empty() || !m_textures.CookDerived( derived, name, m_report, reader ) )
        return false;
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::CookChannel( const ASSETCONVERTER::CAssetTextureReference& reference, TChannel channel, const CORE::CString& suffix, CORE::CString& name, ASSETCONVERTER::CTextureCooker::TReader reader )
{GUCEF_TRACE;

    if ( !CMaterialPlan::IsPicture( m_scene, reference ) )
        return false;
    ASSETCONVERTER::CAssetTexture derived = MakeDerived( reference, suffix, ASSETCONVERTER::TEXTUREUSAGE_MASK );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ExtractChannel( (UInt32) channel ) );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
    return CookDerived( derived, reader, name );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::CookRoughness( const ASSETCONVERTER::CAssetTextureReference& metalRoughness, Float32 factor, const ASSETCONVERTER::CAssetTextureReference& normal, CORE::CString& name )
{GUCEF_TRACE;

    if ( !CMaterialPlan::IsPicture( m_scene, normal ) )
        return false;
    const ASSETCONVERTER::CAssetTexture& normals = m_scene.m_textures[ normal.textureIndex ];
    const bool isPicture = CMaterialPlan::IsPicture( m_scene, metalRoughness );
    const Float32 flatValues[ 4 ] = { factor, factor, factor, 1.0f };
    ASSETCONVERTER::CAssetTexture surface = MakeDerived( isPicture ? metalRoughness : normal, "roughness", ASSETCONVERTER::TEXTUREUSAGE_MASK );
    if ( isPicture )
    {
        surface.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ExtractChannel( (UInt32) CHANNEL_GREEN ) );
        if ( 1.0f != factor )
            surface.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x1, factor, 0.0f ) );
    }
    else
        surface.m_sources.clear();
    surface.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
    if ( !m_textures.CookRoughness( surface, isPicture ? GUCEF_NULL : flatValues, 0, normals, normal.scale, ASSETCONVERTER::CTextureCooker::READER_ROUGHNESS, name, m_report ) )
        return false;
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::IsFlatChannel( const ASSETCONVERTER::CAssetTextureReference& reference, TChannel channel, Float32& value )
{GUCEF_TRACE;

    return CMaterialPlan::IsPicture( m_scene, reference ) && m_textures.IsFlatChannel( m_scene.m_textures[ reference.textureIndex ], (UInt32) channel, value );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::CookPremultiplied( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name )
{GUCEF_TRACE;

    if ( !CMaterialPlan::IsPicture( m_scene, reference ) )
        return false;
    if ( HasOpaqueAlpha( reference ) )
        return Cook( reference, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, name );
    ASSETCONVERTER::CAssetTexture derived = MakeDerived( reference, "premultiplied", ASSETCONVERTER::TEXTUREUSAGE_COLOUR );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::PremultiplyAlpha( IMAGE::COLOURSPACE_SRGB ) );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
    return CookDerived( derived, ASSETCONVERTER::CTextureCooker::READER_OPACITY, name );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::CookMask( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name )
{GUCEF_TRACE;

    if ( !CMaterialPlan::IsPicture( m_scene, reference ) )
        return false;
    ASSETCONVERTER::CAssetTexture derived = MakeDerived( reference, "mask", ASSETCONVERTER::TEXTUREUSAGE_COLOUR );
    const Int32 sources[ 4 ] = { 0, 0, 0, 0 };
    const UInt32 channels[ 4 ] = { 0, 0, 0, 0 };     // grey masks: also those with a single channel
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
    return CookDerived( derived, ASSETCONVERTER::CTextureCooker::READER_OPACITY, name );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::CookSoftDot( CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_textures.CookSoftDot( name, m_report ) )
        return false;
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTextureDeriver::HasOpaqueAlpha( const ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    return !CMaterialPlan::IsPicture( m_scene, reference ) || m_textures.HasOpaqueAlpha( m_scene.m_textures[ reference.textureIndex ] );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialTextureDeriver::GetReferences( void ) const
{GUCEF_TRACE;

    return m_references;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
