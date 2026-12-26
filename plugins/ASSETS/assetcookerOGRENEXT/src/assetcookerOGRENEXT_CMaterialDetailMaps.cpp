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

#include "assetcookerOGRENEXT_CMaterialDetailMaps.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const ExtensionName = "GUCEF_materials_detail";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
ReadTexture( const CORE::CDataNode& extension, const char* name, ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    const CORE::CDataNode* texture = extension.FindChild( name );
    if ( GUCEF_NULL == texture )
        return;
    reference.textureIndex = texture->GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 );
    reference.texCoord = texture->GetAttributeValueOrChildValueByName( "texCoord" ).AsUInt32( 0 );
}

/*-------------------------------------------------------------------------*/

static void
ReadPair( const CORE::CDataNode& extension, const char* name, Float32 values[ 2 ] )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector pair;
    if ( !extension.GetValuesOfChildByName( name, pair ) || pair.size() < 2 )
        return;
    for ( size_t i=0; i<2; ++i )
        values[ i ] = pair[ i ].AsFloat32( values[ i ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialDetailMaps::CMaterialDetailMaps( void )
    : m_albedo()
    , m_normal()
    , m_mask()
    , m_albedoScale( 1.0f )
    , m_normalScale( 1.0f )
{GUCEF_TRACE;

    m_tiling[ 0 ] = 1.0f;
    m_tiling[ 1 ] = 1.0f;
    m_offset[ 0 ] = 0.0f;
    m_offset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialDetailMaps::Read( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    *this = CMaterialDetailMaps();
    const CORE::CDataNode* extension = material.m_extensions.FindChild( ExtensionName );
    if ( GUCEF_NULL == extension )
        return false;
    ReadTexture( *extension, "albedoTexture", m_albedo );
    ReadTexture( *extension, "normalTexture", m_normal );
    ReadTexture( *extension, "maskTexture", m_mask );
    ReadPair( *extension, "tiling", m_tiling );
    ReadPair( *extension, "offset", m_offset );
    m_albedoScale = extension->GetAttributeValueOrChildValueByName( "albedoScale" ).AsFloat32( 1.0f );
    m_normalScale = extension->GetAttributeValueOrChildValueByName( "normalScale" ).AsFloat32( 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetTextureReference&
CMaterialDetailMaps::GetAlbedo( void ) const
{GUCEF_TRACE;

    return m_albedo;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetTextureReference&
CMaterialDetailMaps::GetNormal( void ) const
{GUCEF_TRACE;

    return m_normal;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetTextureReference&
CMaterialDetailMaps::GetMask( void ) const
{GUCEF_TRACE;

    return m_mask;
}

/*-------------------------------------------------------------------------*/

const Float32*
CMaterialDetailMaps::GetTiling( void ) const
{GUCEF_TRACE;

    return m_tiling;
}

/*-------------------------------------------------------------------------*/

const Float32*
CMaterialDetailMaps::GetOffset( void ) const
{GUCEF_TRACE;

    return m_offset;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialDetailMaps::GetAlbedoScale( void ) const
{GUCEF_TRACE;

    return m_albedoScale;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialDetailMaps::GetNormalScale( void ) const
{GUCEF_TRACE;

    return m_normalScale;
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
