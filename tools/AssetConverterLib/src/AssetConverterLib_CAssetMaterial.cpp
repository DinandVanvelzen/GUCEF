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
    : name()
    , baseColorTexture()
    , metallicFactor( 1.0f )
    , roughnessFactor( 1.0f )
    , metallicRoughnessTexture()
    , normalTexture()
    , normalisedNormalTexture()
    , occlusionTexture()
    , emissiveTexture()
    , masks()
    , emissiveStrength( 1.0f )
    , alphaMode( ALPHAMODE_OPAQUE )
    , alphaCutoff( 0.5f )
    , doubleSided( false )
    , unlit( false )
    , domain( DOMAIN_SURFACE )
    , decalBlend( DECALBLEND_TRANSLUCENT )
    , decalAffects( CAssetDecal::AffectsDefault )
    , emissiveExposureWeight( 1.0f )
    , extensions( "extensions", GUCEF_DATATYPE_OBJECT )
    , source()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        baseColorFactor[ i ] = 1.0f;
    for ( UInt32 i=0; i<3; ++i )
        emissiveFactor[ i ] = 0.0f;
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
        if ( baseColorFactor[ i ] != other.baseColorFactor[ i ] )
            return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( emissiveFactor[ i ] != other.emissiveFactor[ i ] )
            return false;
    if ( metallicFactor != other.metallicFactor || roughnessFactor != other.roughnessFactor || emissiveStrength != other.emissiveStrength ||
         alphaMode != other.alphaMode || doubleSided != other.doubleSided || unlit != other.unlit )
        return false;
    if ( domain != other.domain || decalBlend != other.decalBlend || decalAffects != other.decalAffects || emissiveExposureWeight != other.emissiveExposureWeight )
        return false;
    if ( ALPHAMODE_MASK == alphaMode && alphaCutoff != other.alphaCutoff )
        return false;
    if ( baseColorTexture != other.baseColorTexture || metallicRoughnessTexture != other.metallicRoughnessTexture ||
         normalTexture != other.normalTexture || normalisedNormalTexture != other.normalisedNormalTexture || occlusionTexture != other.occlusionTexture || emissiveTexture != other.emissiveTexture )
        return false;
    if ( masks != other.masks )
        return false;
    return CCanonicalJson::ToJson( extensions ) == CCanonicalJson::ToJson( other.extensions );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::SelectTangentFrame( bool isNormalised )
{GUCEF_TRACE;

    if ( !normalisedNormalTexture.IsUsed() )
        return false;
    if ( isNormalised )
        normalTexture = normalisedNormalTexture;
    normalisedNormalTexture = CAssetTextureReference();
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetMaterialMask*
CAssetMaterial::FindMask( const CORE::CString& maskName ) const
{GUCEF_TRACE;

    for ( size_t m=0; m<masks.size(); ++m )
        if ( masks[ m ].name == maskName )
            return &masks[ m ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::GetTextureReferences( GUCEF::vector< const CAssetTextureReference* >& references ) const
{GUCEF_TRACE;

    references.clear();
    references.push_back( &baseColorTexture );
    references.push_back( &metallicRoughnessTexture );
    references.push_back( &normalTexture );
    references.push_back( &occlusionTexture );
    references.push_back( &emissiveTexture );
    references.push_back( &normalisedNormalTexture );
    for ( size_t m=0; m<masks.size(); ++m )
        references.push_back( &masks[ m ].texture );
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::GetTextureReferences( GUCEF::vector< CAssetTextureReference* >& references )
{GUCEF_TRACE;

    references.clear();
    references.push_back( &baseColorTexture );
    references.push_back( &metallicRoughnessTexture );
    references.push_back( &normalTexture );
    references.push_back( &occlusionTexture );
    references.push_back( &emissiveTexture );
    references.push_back( &normalisedNormalTexture );
    for ( size_t m=0; m<masks.size(); ++m )
        references.push_back( &masks[ m ].texture );
}

/*-------------------------------------------------------------------------*/

void
CAssetMaterial::GetGraphTextureIndices( GUCEF::vector< Int32 >& indices ) const
{GUCEF_TRACE;

    indices.clear();
    const CORE::CDataNode* extension = extensions.FindChild( "GUCEF_material_graph" );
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

    CORE::CDataNode* extension = extensions.FindChild( "GUCEF_material_graph" );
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

    node.SetAttribute( "name", name );
    SetFloats( node, "baseColorFactor", baseColorFactor, 4 );
    SetReference( node, "baseColorTexture", baseColorTexture );
    node.SetAttribute( "metallicFactor", metallicFactor );
    node.SetAttribute( "roughnessFactor", roughnessFactor );
    SetReference( node, "metallicRoughnessTexture", metallicRoughnessTexture );
    SetReference( node, "normalTexture", normalTexture );
    SetReference( node, "normalisedNormalTexture", normalisedNormalTexture );
    SetReference( node, "occlusionTexture", occlusionTexture );
    SetFloats( node, "emissiveFactor", emissiveFactor, 3 );
    SetReference( node, "emissiveTexture", emissiveTexture );
    if ( !masks.empty() )
    {
        CORE::CDataNode* const list = node.AddChild( "masks", GUCEF_DATATYPE_ARRAY );
        for ( size_t m=0; m<masks.size(); ++m )
        {
            CORE::CDataNode* const mask = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            mask->SetAttribute( "name", masks[ m ].name );
            SetReference( *mask, "texture", masks[ m ].texture );
        }
    }
    node.SetAttribute( "emissiveStrength", emissiveStrength );
    node.SetAttribute( "alphaMode", ToString( alphaMode ) );
    node.SetAttribute( "alphaCutoff", alphaCutoff );
    node.SetAttribute( "doubleSided", doubleSided );
    node.SetAttribute( "unlit", unlit );
    if ( DOMAIN_DECAL == domain )
    {
        node.SetAttribute( "domain", "decal" );
        node.SetAttribute( "decalBlend", GetDecalBlendName( decalBlend ) );
        node.SetAttribute( "decalAffects", decalAffects );
    }
    if ( 1.0f != emissiveExposureWeight )
        node.SetAttribute( "emissiveExposureWeight", emissiveExposureWeight );
    if ( 0 != extensions.GetAttCount() || extensions.HasChildren() )
    {
        CORE::CDataNode* ext = node.AddChild( extensions );
        ext->SetName( "extensions" );
    }
    if ( !source.IsEmpty() )
    {
        CORE::CDataNode* src = node.AddChild( "source", GUCEF_DATATYPE_OBJECT );
        source.Serialize( *src );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterial::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetMaterial material;
    material.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    GetFloats( node, "baseColorFactor", material.baseColorFactor, 4 );
    GetReference( node, "baseColorTexture", material.baseColorTexture );
    material.metallicFactor = node.GetAttributeValueOrChildValueByName( "metallicFactor" ).AsFloat32( 1.0f );
    material.roughnessFactor = node.GetAttributeValueOrChildValueByName( "roughnessFactor" ).AsFloat32( 1.0f );
    GetReference( node, "metallicRoughnessTexture", material.metallicRoughnessTexture );
    GetReference( node, "normalTexture", material.normalTexture );
    GetReference( node, "normalisedNormalTexture", material.normalisedNormalTexture );
    GetReference( node, "occlusionTexture", material.occlusionTexture );
    GetFloats( node, "emissiveFactor", material.emissiveFactor, 3 );
    GetReference( node, "emissiveTexture", material.emissiveTexture );
    const CORE::CDataNode* const list = node.FindChild( "masks" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetMaterialMask mask;
        mask.name = entry->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        GetReference( *entry, "texture", mask.texture );
        material.masks.push_back( mask );
    }
    material.emissiveStrength = node.GetAttributeValueOrChildValueByName( "emissiveStrength" ).AsFloat32( 1.0f );
    FromString( node.GetAttributeValueOrChildValueByName( "alphaMode" ).AsString(), material.alphaMode );
    material.alphaCutoff = node.GetAttributeValueOrChildValueByName( "alphaCutoff" ).AsFloat32( 0.5f );
    material.doubleSided = node.GetAttributeValueOrChildValueByName( "doubleSided" ).AsBool( false );
    material.unlit = node.GetAttributeValueOrChildValueByName( "unlit" ).AsBool( false );
    if ( node.GetAttributeValueOrChildValueByName( "domain" ).AsString() == "decal" )
    {
        material.domain = DOMAIN_DECAL;
        FindDecalBlend( node.GetAttributeValueOrChildValueByName( "decalBlend" ).AsString(), material.decalBlend );
        material.decalAffects = node.GetAttributeValueOrChildValueByName( "decalAffects" ).AsUInt32( CAssetDecal::AffectsDefault );
    }
    material.emissiveExposureWeight = node.GetAttributeValueOrChildValueByName( "emissiveExposureWeight" ).AsFloat32( 1.0f );
    const CORE::CDataNode* ext = node.FindChild( "extensions" );
    if ( GUCEF_NULL != ext )
        material.extensions = *ext;
    const CORE::CDataNode* src = node.FindChild( "source" );
    if ( GUCEF_NULL != src )
        material.source.Deserialize( *src );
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
