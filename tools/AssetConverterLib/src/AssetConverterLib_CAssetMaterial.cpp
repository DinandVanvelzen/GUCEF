/*
 *  AssetConverterLib: a material of the intermediate model in glTF terms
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "AssetConverterLib_CAssetMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DecalBlendNames[] = { "translucent", "stain", "emissive", "alphaComposite" };

void
SetFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{
    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    node.SetValuesOfChildByName( name, list );
}

void
GetFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{
    CORE::CDataNode::TVariantVector list;
    node.GetValuesOfChildByName( name, list );
    for ( UInt32 i=0; i<count && i<list.size(); ++i )
        values[ i ] = list[ i ].AsFloat32( values[ i ] );
}

void
SetReference( CORE::CDataNode& node, const char* name, const CAssetTextureReference& reference )
{
    if ( !reference.IsUsed() )
        return;
    CORE::CDataNode* child = node.AddChild( name, GUCEF_DATATYPE_OBJECT );
    reference.Serialize( *child );
}

void
GetReference( const CORE::CDataNode& node, const char* name, CAssetTextureReference& reference )
{
    const CORE::CDataNode* child = node.FindChild( name );
    if ( GUCEF_NULL != child )
        reference.Deserialize( *child );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetMaterial::CAssetMaterial( void )
    : m_name()
    , m_baseColorTexture()
    , m_metallicFactor( 1.0f )
    , m_roughnessFactor( 1.0f )
    , m_metallicRoughnessTexture()
    , m_normalTexture()
    , m_normalisedNormalTexture()
    , m_occlusionTexture()
    , m_emissiveTexture()
    , m_masks()
    , m_emissiveStrength( 1.0f )
    , m_alphaMode( ALPHAMODE_OPAQUE )
    , m_alphaCutoff( 0.5f )
    , m_doubleSided( false )
    , m_unlit( false )
    , m_domain( DOMAIN_SURFACE )
    , m_decalBlend( DECALBLEND_TRANSLUCENT )
    , m_decalAffects( CAssetDecal::AffectsDefault )
    , m_emissiveExposureWeight( 1.0f )
    , m_extensions( "extensions", GUCEF_DATATYPE_OBJECT )
    , m_source()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_baseColorFactor[ i ] = 1.0f;
    for ( UInt32 i=0; i<3; ++i )
        m_emissiveFactor[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

const char*
CAssetMaterial::GetDecalBlendName( EDecalBlend blend )
{GUCEF_TRACE;

    return (UInt32) blend < 4 ? DecalBlendNames[ blend ] : DecalBlendNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::FindDecalBlend( const CORE::CString& name, EDecalBlend& blend )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        if ( name == DecalBlendNames[ i ] )
        {
            blend = (EDecalBlend) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::HasSameAppearance( const CAssetMaterial& other ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        if ( m_baseColorFactor[ i ] != other.m_baseColorFactor[ i ] )
            return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( m_emissiveFactor[ i ] != other.m_emissiveFactor[ i ] )
            return false;
    if ( m_metallicFactor != other.m_metallicFactor || m_roughnessFactor != other.m_roughnessFactor || m_emissiveStrength != other.m_emissiveStrength ||
         m_alphaMode != other.m_alphaMode || m_doubleSided != other.m_doubleSided || m_unlit != other.m_unlit )
        return false;
    if ( m_domain != other.m_domain || m_decalBlend != other.m_decalBlend || m_decalAffects != other.m_decalAffects || m_emissiveExposureWeight != other.m_emissiveExposureWeight )
        return false;
    if ( ALPHAMODE_MASK == m_alphaMode && m_alphaCutoff != other.m_alphaCutoff )
        return false;
    if ( m_baseColorTexture != other.m_baseColorTexture || m_metallicRoughnessTexture != other.m_metallicRoughnessTexture ||
         m_normalTexture != other.m_normalTexture || m_normalisedNormalTexture != other.m_normalisedNormalTexture || m_occlusionTexture != other.m_occlusionTexture || m_emissiveTexture != other.m_emissiveTexture )
        return false;
    if ( m_masks != other.m_masks )
        return false;
    return CCanonicalJson::ToJson( m_extensions ) == CCanonicalJson::ToJson( other.m_extensions );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::SelectTangentFrame( bool isNormalised )
{GUCEF_TRACE;

    if ( !m_normalisedNormalTexture.IsUsed() )
        return false;
    if ( isNormalised )
        m_normalTexture = m_normalisedNormalTexture;
    m_normalisedNormalTexture = CAssetTextureReference();
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetMaterialMask*
CAssetMaterial::FindMask( const CORE::CString& maskName ) const
{GUCEF_TRACE;

    for ( size_t m=0; m<m_masks.size(); ++m )
        if ( m_masks[ m ].m_name == maskName )
            return &m_masks[ m ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::GetTextureReferences( GUCEF::vector< const CAssetTextureReference* >& references ) const
{GUCEF_TRACE;

    references.clear();
    references.push_back( &m_baseColorTexture );
    references.push_back( &m_metallicRoughnessTexture );
    references.push_back( &m_normalTexture );
    references.push_back( &m_occlusionTexture );
    references.push_back( &m_emissiveTexture );
    references.push_back( &m_normalisedNormalTexture );
    for ( size_t m=0; m<m_masks.size(); ++m )
        references.push_back( &m_masks[ m ].m_texture );
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::GetTextureReferences( GUCEF::vector< CAssetTextureReference* >& references )
{GUCEF_TRACE;

    references.clear();
    references.push_back( &m_baseColorTexture );
    references.push_back( &m_metallicRoughnessTexture );
    references.push_back( &m_normalTexture );
    references.push_back( &m_occlusionTexture );
    references.push_back( &m_emissiveTexture );
    references.push_back( &m_normalisedNormalTexture );
    for ( size_t m=0; m<m_masks.size(); ++m )
        references.push_back( &m_masks[ m ].m_texture );
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::GetGraphTextureIndices( GUCEF::vector< Int32 >& indices ) const
{GUCEF_TRACE;

    indices.clear();
    const CORE::CDataNode* extension = m_extensions.FindChild( "GUCEF_material_graph" );
    const CORE::CDataNode* bindings = GUCEF_NULL != extension ? extension->FindChild( "textureBindings" ) : GUCEF_NULL;
    if ( GUCEF_NULL == bindings )
        return;
    for ( const CORE::CDataNode* binding = bindings->GetFirstChild(); GUCEF_NULL != binding; binding = binding->GetNext() )
        indices.push_back( binding->GetAttributeValueOrChildValueByName( "texture" ).AsInt32( -1 ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::RemapGraphTextureIndices( const GUCEF::vector< Int32 >& map )
{GUCEF_TRACE;

    CORE::CDataNode* extension = m_extensions.FindChild( "GUCEF_material_graph" );
    CORE::CDataNode* bindings = GUCEF_NULL != extension ? extension->FindChild( "textureBindings" ) : GUCEF_NULL;
    if ( GUCEF_NULL == bindings )
        return;
    CORE::CDataNode::TDataNodeVector removed;
    for ( CORE::CDataNode* binding = bindings->GetFirstChild(); GUCEF_NULL != binding; binding = binding->GetNext() )
    {
        const Int32 index = binding->GetAttributeValueOrChildValueByName( "texture" ).AsInt32( -1 );
        const Int32 mapped = index >= 0 && (size_t) index < map.size() ? map[ (size_t) index ] : -1;
        if ( mapped < 0 )
            removed.push_back( binding );
        else
        {
            binding->DelChild( "texture" );
            binding->SetAttribute( "texture", mapped );
        }
    }
    for ( size_t r=0; r<removed.size(); ++r )
        GUCEF_DELETE removed[ r ];          // the destructor detaches the entry from the list
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", m_name );
    SetFloats( node, "baseColorFactor", m_baseColorFactor, 4 );
    SetReference( node, "baseColorTexture", m_baseColorTexture );
    node.SetAttribute( "metallicFactor", m_metallicFactor );
    node.SetAttribute( "roughnessFactor", m_roughnessFactor );
    SetReference( node, "metallicRoughnessTexture", m_metallicRoughnessTexture );
    SetReference( node, "normalTexture", m_normalTexture );
    SetReference( node, "normalisedNormalTexture", m_normalisedNormalTexture );
    SetReference( node, "occlusionTexture", m_occlusionTexture );
    SetFloats( node, "emissiveFactor", m_emissiveFactor, 3 );
    SetReference( node, "emissiveTexture", m_emissiveTexture );
    if ( !m_masks.empty() )
    {
        CORE::CDataNode* const list = node.AddChild( "masks", GUCEF_DATATYPE_ARRAY );
        for ( size_t m=0; m<m_masks.size(); ++m )
        {
            CORE::CDataNode* const mask = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            mask->SetAttribute( "name", m_masks[ m ].m_name );
            SetReference( *mask, "texture", m_masks[ m ].m_texture );
        }
    }
    node.SetAttribute( "emissiveStrength", m_emissiveStrength );
    node.SetAttribute( "alphaMode", ToString( m_alphaMode ) );
    node.SetAttribute( "alphaCutoff", m_alphaCutoff );
    node.SetAttribute( "doubleSided", m_doubleSided );
    node.SetAttribute( "unlit", m_unlit );
    if ( DOMAIN_DECAL == m_domain )
    {
        node.SetAttribute( "domain", "decal" );
        node.SetAttribute( "decalBlend", GetDecalBlendName( m_decalBlend ) );
        node.SetAttribute( "decalAffects", m_decalAffects );
    }
    if ( 1.0f != m_emissiveExposureWeight )
        node.SetAttribute( "emissiveExposureWeight", m_emissiveExposureWeight );
    if ( 0 != m_extensions.GetAttCount() || m_extensions.HasChildren() )
    {
        CORE::CDataNode* ext = node.AddChild( m_extensions );
        ext->SetName( "extensions" );
    }
    if ( !m_source.IsEmpty() )
    {
        CORE::CDataNode* src = node.AddChild( "source", GUCEF_DATATYPE_OBJECT );
        m_source.Serialize( *src );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetMaterial material;
    material.m_name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    GetFloats( node, "baseColorFactor", material.m_baseColorFactor, 4 );
    GetReference( node, "baseColorTexture", material.m_baseColorTexture );
    material.m_metallicFactor = node.GetAttributeValueOrChildValueByName( "metallicFactor" ).AsFloat32( 1.0f );
    material.m_roughnessFactor = node.GetAttributeValueOrChildValueByName( "roughnessFactor" ).AsFloat32( 1.0f );
    GetReference( node, "metallicRoughnessTexture", material.m_metallicRoughnessTexture );
    GetReference( node, "normalTexture", material.m_normalTexture );
    GetReference( node, "normalisedNormalTexture", material.m_normalisedNormalTexture );
    GetReference( node, "occlusionTexture", material.m_occlusionTexture );
    GetFloats( node, "emissiveFactor", material.m_emissiveFactor, 3 );
    GetReference( node, "emissiveTexture", material.m_emissiveTexture );
    const CORE::CDataNode* const list = node.FindChild( "masks" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetMaterialMask mask;
        mask.m_name = entry->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        GetReference( *entry, "texture", mask.m_texture );
        material.m_masks.push_back( mask );
    }
    material.m_emissiveStrength = node.GetAttributeValueOrChildValueByName( "emissiveStrength" ).AsFloat32( 1.0f );
    FromString( node.GetAttributeValueOrChildValueByName( "alphaMode" ).AsString(), material.m_alphaMode );
    material.m_alphaCutoff = node.GetAttributeValueOrChildValueByName( "alphaCutoff" ).AsFloat32( 0.5f );
    material.m_doubleSided = node.GetAttributeValueOrChildValueByName( "doubleSided" ).AsBool( false );
    material.m_unlit = node.GetAttributeValueOrChildValueByName( "unlit" ).AsBool( false );
    if ( node.GetAttributeValueOrChildValueByName( "domain" ).AsString() == "decal" )
    {
        material.m_domain = DOMAIN_DECAL;
        FindDecalBlend( node.GetAttributeValueOrChildValueByName( "decalBlend" ).AsString(), material.m_decalBlend );
        material.m_decalAffects = node.GetAttributeValueOrChildValueByName( "decalAffects" ).AsUInt32( CAssetDecal::AffectsDefault );
    }
    material.m_emissiveExposureWeight = node.GetAttributeValueOrChildValueByName( "emissiveExposureWeight" ).AsFloat32( 1.0f );
    const CORE::CDataNode* ext = node.FindChild( "extensions" );
    if ( GUCEF_NULL != ext )
        material.m_extensions = *ext;
    const CORE::CDataNode* src = node.FindChild( "source" );
    if ( GUCEF_NULL != src )
        material.m_source.Deserialize( *src );
    *this = material;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
