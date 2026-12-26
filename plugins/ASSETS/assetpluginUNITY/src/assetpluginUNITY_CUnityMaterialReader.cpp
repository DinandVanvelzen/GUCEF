/*
 *  assetpluginUNITY: the reader of Unity materials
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMODEL_H
#include "assetpluginUNITY_CUnityModel.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMODEL_H ? */

#include "AssetConverterLib_CAssetMaterialGraph.h"
#include "assetpluginUNITY_CUnityShaderGraphLowering.h"
#include "assetpluginUNITY_CUnityMaterialReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

using ASSETCONVERTER::CAssetDecal;
using ASSETCONVERTER::CAssetMaterial;
using ASSETCONVERTER::CAssetTexture;
using ASSETCONVERTER::CAssetTextureReference;
using ASSETCONVERTER::CTextureOperation;

/** A property a heuristic can map: its name and its type ("2D", "Color", "Float") */
struct SCandidate
{
    CORE::CString name;
    CORE::CString lower;
    CORE::CString type;
    bool used;
};
typedef GUCEF::vector< SCandidate > TCandidateVector;

bool Contains( const CORE::CString& text, const char* part ) { return text.HasSubstr( part ) >= 0; }

/** The matching key of a property name: lower case without underscores ("_Albedo_Map" is "albedomap") */
CORE::CString KeyOf( const CORE::CString& name ) { return name.Lowercase().RemoveChar( '_' ); }

/** Words in a texture name that show it is not the base colour */
bool IsOtherMapName( const CORE::CString& lower )
{
    static const char* const others[] = { "normal", "bump", "emiss", "overlay", "mask", "detail", "metal", "rough", "smooth", "gloss", "occlusion",
                                          "height", "parallax", "noise", "spec", "flow", "dissolve", "cube", "reflect", "light", "ambient" };
    for ( size_t i=0; i<sizeof( others ) / sizeof( others[ 0 ] ); ++i )
        if ( Contains( lower, others[ i ] ) )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityMaterialReader::CUnityMaterialReader( CUnityProject& project )
    : m_project( project )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CUnityMaterialReader::SrgbToLinear( Float32 value )
{GUCEF_TRACE;

    const Float32 magnitude = value < 0.0f ? -value : value;
    const Float32 linear = magnitude <= 0.04045f ? magnitude / 12.92f : (Float32) pow( ( magnitude + 0.055 ) / 1.055, 2.4 );
    return value < 0.0f ? -linear : linear;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityMaterialReader::GetDefaultMaterial( void )
{GUCEF_TRACE;

    Int32 index = -1;
    if ( m_project.TryGetCached( "material|default", index ) )
        return index;
    CAssetMaterial material;
    CUnityBuiltins::MakeDefaultMaterial( material );
    m_project.GetScene().m_materials.push_back( material );
    index = (Int32) m_project.GetScene().m_materials.size() - 1;
    m_project.SetCached( "material|default", index );
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityMaterialReader::GetDefaultParticleMaterial( void )
{GUCEF_TRACE;

    Int32 index = -1;
    if ( m_project.TryGetCached( "material|defaultParticle", index ) )
        return index;
    CAssetMaterial material;
    CUnityBuiltins::MakeDefaultParticleMaterial( material );
    m_project.GetScene().m_materials.push_back( material );
    index = (Int32) m_project.GetScene().m_materials.size() - 1;
    m_project.SetCached( "material|defaultParticle", index );
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityMaterialReader::GetModelMaterial( const CUnityModel& model, UInt32 materialIndex )
{GUCEF_TRACE;

    const CORE::CString key = "modelMaterial|" + model.vfsPath + "|" + CORE::UInt32ToString( materialIndex );
    Int32 index = -1;
    if ( m_project.TryGetCached( key, index ) )
        return index;
    const CORE::CString subject = m_project.Describe( model.vfsPath );
    if ( materialIndex >= model.scene.m_materials.size() || ( model.hasMeta && !model.meta.importMaterials ) )
    {
        index = GetDefaultMaterial();
        m_project.SetCached( key, index );
        return index;
    }
    const CAssetMaterial& source = model.scene.m_materials[ materialIndex ];
    CUnityMeta::TReferenceMap::const_iterator remap = model.meta.externalObjects.find( source.m_name );
    if ( remap != model.meta.externalObjects.end() )
    {
        index = GetMaterial( (*remap).second, subject );
    }
    else
    {
        // Unity's search: by texture or material name, in Materials folders up from the model, or everywhere
        CORE::CString searchName = source.m_name;
        const CAssetTextureReference& base = source.m_baseColorTexture;
        const CORE::CString textureName = base.IsUsed() && (size_t) base.textureIndex < model.scene.m_textures.size() && !model.scene.m_textures[ base.textureIndex ].m_sources.empty() ?
                                          ASSETCONVERTER::CVfsPaths::StemOf( model.scene.m_textures[ base.textureIndex ].m_sources[ 0 ] ) : CORE::CString::Empty;
        if ( 0 == model.meta.materialName || 3 == model.meta.materialName )
            searchName = textureName.IsNULLOrEmpty() ? source.m_name : textureName;
        else
        if ( 2 == model.meta.materialName )
            searchName = ASSETCONVERTER::CVfsPaths::StemOf( model.vfsPath ) + "-" + source.m_name;
        CORE::CString found;
        CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( model.vfsPath );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        while ( found.IsNULLOrEmpty() )
        {
            const CORE::CString candidate = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( folder, "Materials" ), searchName + ".mat" );
            if ( vfs.FileExists( candidate ) )
                found = candidate;
            if ( 0 == model.meta.materialSearch || folder.IsNULLOrEmpty() || !folder.HasChar( '/' ) )
                break;
            folder = ASSETCONVERTER::CVfsPaths::FolderOf( folder );
        }
        if ( found.IsNULLOrEmpty() && 2 == model.meta.materialSearch )
            m_project.GetContext().TryResolve( "unity.materialName", searchName.Lowercase(), found );
        if ( !found.IsNULLOrEmpty() )
            index = ReadMaterialFile( found, 0 );
    }
    if ( index < 0 )
    {
        // the material of the file with its factors; its textures are linked only through .mat files
        CAssetMaterial copy = source;
        GUCEF::vector< CAssetTextureReference* > references;
        copy.GetTextureReferences( references );
        bool stripped = false;
        for ( size_t r=0; r<references.size(); ++r )
        {
            stripped = stripped || references[ r ]->IsUsed();
            *references[ r ] = CAssetTextureReference();
        }
        if ( stripped )
            m_project.Info( subject, "the material " + source.m_name + " of the model file has no .mat in the project: its factors are used, the texture paths of the model file are ignored" );
        copy.m_source.properties.SetAttribute( "shaderKind", "modelFile" );
        m_project.GetScene().m_materials.push_back( copy );
        index = (Int32) m_project.GetScene().m_materials.size() - 1;
    }
    m_project.SetCached( key, index );
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityMaterialReader::GetMaterial( const CUnityReference& reference, const CORE::CString& user )
{GUCEF_TRACE;

    if ( reference.IsNull() )
        return -1;
    const CORE::CString key = "material|" + reference.ToString();
    Int32 index = -1;
    if ( m_project.TryGetCached( key, index ) )
        return index;

    CORE::CString pipelineMaterial;
    if ( CUnityBuiltins::IsDefaultParticleMaterial( reference.guid, reference.fileId ) && ( reference.IsBuiltin() || !m_project.ResolveGuid( reference.guid, pipelineMaterial ) ) )
    {
        m_project.Info( user, "uses Unity's default particle material (" + reference.ToString() + "): white, unlit and alpha blended, drawn with the soft round dot of Default-Particle" );
        index = GetDefaultParticleMaterial();
    }
    else
    if ( !reference.IsBuiltin() && CUnityBuiltins::IsPipelineDefaultMaterial( reference.guid, pipelineMaterial ) && !m_project.ResolveGuid( reference.guid, pipelineMaterial ) )
    {
        CUnityBuiltins::IsPipelineDefaultMaterial( reference.guid, pipelineMaterial );
        m_project.Info( user, "uses " + pipelineMaterial + " (" + reference.ToString() + "), which is in the render pipeline package: the default material, white with smoothness 0.5 as that material, is used" );
        index = GetDefaultMaterial();
    }
    else
    if ( reference.IsBuiltin() )
    {
        if ( CUnityBuiltins::DefaultMaterialId == reference.fileId )
            m_project.Warn( user, "uses the built-in default material of the editor (" + reference.ToString() + "): the default material is used" );
        else
            m_project.Warn( user, "uses the built-in material " + reference.ToString() + ", which is not in the package: the default material is used" );
        index = GetDefaultMaterial();
    }
    else
    {
        CORE::CString path;
        if ( !m_project.ResolveGuid( reference.guid, path ) )
        {
            m_project.Warn( user, "uses the material " + reference.ToString() + ", which is not in the package: the default material is used" );
            m_project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesMaterial, reference.guid );
            index = GetDefaultMaterial();
        }
        else
        {
            const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path );
            m_project.AddReference( "mat" == extension ? ASSETCONVERTER::CAssetReference::KindUsesMaterial : ASSETCONVERTER::CAssetReference::KindDependsOn, path, reference.guid );
            if ( "mat" == extension )
            {
                index = ReadMaterialFile( path, reference.fileId );
            }
            else
            {
                m_project.Warn( user, "uses a material inside " + m_project.Describe( path ) + " (" + reference.ToString() + "), which is not read: the default material is used" );
            }
            if ( index < 0 )
                index = GetDefaultMaterial();
        }
    }
    m_project.SetCached( key, index );
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityMaterialReader::ReadMaterialFile( const CORE::CString& vfsPath, Int64 fileId )
{GUCEF_TRACE;

    const CUnityYamlFile* file = m_project.GetYaml( vfsPath );
    if ( GUCEF_NULL == file )
        return -1;
    const CUnityYamlDocument* document = GUCEF_NULL;
    if ( 0 != fileId )
        document = file->FindDocument( fileId );
    if ( GUCEF_NULL == document || 21 != document->classId )
        document = file->FindFirstOfClass( 21 );
    if ( GUCEF_NULL == document )
    {
        m_project.Warn( m_project.Describe( vfsPath ), "the file holds no Material object" );
        return -1;
    }
    CAssetMaterial material;
    if ( !MapMaterial( document->body, vfsPath, material ) )
        return -1;
    m_project.GetScene().m_materials.push_back( material );
    return (Int32) m_project.GetScene().m_materials.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::ReadValues( const CORE::CDataNode& materialObject, SValues& values )
{GUCEF_TRACE;

    // the keywords: a text of words (m_ShaderKeywords) or a list (m_ValidKeywords of newer files)
    const CORE::CString keywords = CUnityYamlReader::GetString( materialObject, "m_ShaderKeywords" );
    CORE::CString::StringVector words = keywords.ParseElements( ' ', false );
    for ( size_t w=0; w<words.size(); ++w )
        values.keywords.insert( words[ w ] );
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( materialObject.FindChild( "m_ValidKeywords" ), items );
    for ( size_t i=0; i<items.size(); ++i )
        values.keywords.insert( CUnityYamlReader::GetItemText( *items[ i ] ) );

    const CORE::CDataNode* saved = materialObject.FindChild( "m_SavedProperties" );
    if ( GUCEF_NULL == saved )
        return;
    CORE::CString::StringMap scalars;
    GUCEF::vector< std::pair< CORE::CString, const CORE::CDataNode* > > nodes;

    CUnityYamlReader::GetKeyedEntries( saved->FindChild( "m_TexEnvs" ), scalars, nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        STexEnv env;
        env.texture = CUnityReference::Get( *nodes[ n ].second, "m_Texture" );
        env.scale[ 0 ] = env.scale[ 1 ] = 1.0f;
        env.offset[ 0 ] = env.offset[ 1 ] = 0.0f;
        CUnityYamlReader::GetComponents( *nodes[ n ].second, "m_Scale", "xy", env.scale );
        CUnityYamlReader::GetComponents( *nodes[ n ].second, "m_Offset", "xy", env.offset );
        values.textures[ nodes[ n ].first ] = env;
    }

    const char* const numberLists[] = { "m_Floats", "m_Ints" };
    for ( UInt32 l=0; l<2; ++l )
    {
        CUnityYamlReader::GetKeyedEntries( saved->FindChild( numberLists[ l ] ), scalars, nodes );
        for ( CORE::CString::StringMap::const_iterator s = scalars.begin(); s != scalars.end(); ++s )
        {
            Float64 value = 0.0;
            if ( CUnityYamlReader::ParseFloat( (*s).second, value ) )
                values.floats[ (*s).first ] = (Float32) value;
        }
    }

    CUnityYamlReader::GetKeyedEntries( saved->FindChild( "m_Colors" ), scalars, nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        GUCEF::vector< Float32 > colour( 4, 0.0f );
        colour[ 3 ] = 1.0f;
        CUnityYamlReader::GetComponents( nodes[ n ].second, "rgba", &colour[ 0 ] );
        values.colours[ nodes[ n ].first ] = colour;
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::RecordSource( const SValues& values, const CUnityReference& shaderReference, CAssetMaterial& material )
{GUCEF_TRACE;

    ASSETCONVERTER::CSourceMaterial& source = material.m_source;
    source.shaderName = values.shaderName;
    source.properties = CORE::CDataNode( "properties", GUCEF_DATATYPE_OBJECT );
    source.textures = CORE::CDataNode( "textures", GUCEF_DATATYPE_OBJECT );
    source.properties.SetAttribute( "shaderKind", CORE::CString( CUnityBuiltins::GetShaderKindName( values.kind ) ) );
    source.properties.SetAttribute( "shaderReference", shaderReference.ToString() );
    CORE::CString::StringVector keywords( values.keywords.begin(), values.keywords.end() );
    source.properties.SetValuesOfChildByName( "keywords", keywords );

    CORE::CDataNode* floats = source.properties.AddChild( "floats", GUCEF_DATATYPE_OBJECT );
    for ( TFloatMap::const_iterator f = values.floats.begin(); f != values.floats.end(); ++f )
        floats->SetAttribute( (*f).first, (*f).second );
    CORE::CDataNode* colours = source.properties.AddChild( "colors", GUCEF_DATATYPE_OBJECT );
    for ( TColourMap::const_iterator c = values.colours.begin(); c != values.colours.end(); ++c )
    {
        CORE::CDataNode* colour = colours->AddChild( (*c).first, GUCEF_DATATYPE_OBJECT );
        colour->SetAttribute( "r", (*c).second[ 0 ] );
        colour->SetAttribute( "g", (*c).second[ 1 ] );
        colour->SetAttribute( "b", (*c).second[ 2 ] );
        colour->SetAttribute( "a", (*c).second[ 3 ] );
    }
    CORE::CDataNode* texEnvs = source.properties.AddChild( "texEnvs", GUCEF_DATATYPE_OBJECT );
    for ( TTexEnvMap::const_iterator t = values.textures.begin(); t != values.textures.end(); ++t )
    {
        CORE::CDataNode* env = texEnvs->AddChild( (*t).first, GUCEF_DATATYPE_OBJECT );
        env->SetAttribute( "texture", (*t).second.texture.ToString() );
        env->SetAttribute( "scaleX", (*t).second.scale[ 0 ] );
        env->SetAttribute( "scaleY", (*t).second.scale[ 1 ] );
        env->SetAttribute( "offsetX", (*t).second.offset[ 0 ] );
        env->SetAttribute( "offsetY", (*t).second.offset[ 1 ] );
        CORE::CString path;
        if ( !(*t).second.texture.IsNull() )
        {
            if ( !(*t).second.texture.IsBuiltin() && m_project.ResolveGuid( (*t).second.texture.guid, path ) )
            {
                source.textures.SetAttribute( (*t).first, path );
                m_project.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path, (*t).second.texture.guid );
            }
            else
                source.textures.SetAttribute( (*t).first, (*t).second.texture.ToString() );
        }
    }
    if ( GUCEF_NULL != values.shader )
    {
        CORE::CString::StringVector declared;
        for ( size_t p=0; p<values.shader->properties.size(); ++p )
            declared.push_back( values.shader->properties[ p ].name + " (" + values.shader->properties[ p ].type + ")" );
        source.properties.SetValuesOfChildByName( "declaredProperties", declared );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityMaterialReader::MapMaterial( const CORE::CDataNode& materialObject, const CORE::CString& vfsPath, CAssetMaterial& material )
{GUCEF_TRACE;

    material = CAssetMaterial();
    SValues values;
    values.name = CUnityYamlReader::GetString( materialObject, "m_Name", ASSETCONVERTER::CVfsPaths::StemOf( vfsPath ) );
    if ( values.name.IsNULLOrEmpty() )
        values.name = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
    values.subject = m_project.Describe( vfsPath );
    values.kind = CUnityBuiltins::SHADERKIND_MISSING;
    values.shader = GUCEF_NULL;
    material.m_name = values.name;
    ReadValues( materialObject, values );

    // the shader, from m_Shader only
    const CUnityReference shader = CUnityReference::Get( materialObject, "m_Shader" );
    if ( shader.IsNull() )
    {
        values.shaderName = "(none)";
        m_project.Warn( values.subject, "the material has no shader: its properties are mapped by name" );
    }
    else
    if ( shader.IsBuiltin() || ( 0 == shader.type && shader.guid.IsNULLOrEmpty() ) )
    {
        values.kind = CUnityBuiltins::ClassifyBuiltinShader( shader.fileId, values.shaderName );
        const CUnityBuiltins::SBuiltinShader* builtin = CUnityBuiltins::FindBuiltinShader( shader.fileId );
        if ( CUnityBuiltins::SHADERKIND_BUILTINSKY == values.kind )
            m_project.Info( values.subject, "the material uses the skybox shader " + values.shaderName + ": the sky is not part of the converted scene, the properties are mapped by name" );
        else
        if ( CUnityBuiltins::SHADERKIND_BUILTINPARTICLE == values.kind || CUnityBuiltins::SHADERKIND_BUILTINSPRITE == values.kind || CUnityBuiltins::SHADERKIND_BUILTINUNKNOWN == values.kind ||
             CUnityBuiltins::SHADERKIND_BUILTINUNLIT == values.kind )
        {
            if ( GUCEF_NULL == builtin )
                m_project.Warn( values.subject, "the material uses the unknown built-in shader " + shader.ToString() + ": its properties are mapped by name" );
            else
            if ( !builtin->mapped )
                m_project.Warn( values.subject, "the material uses the built-in shader " + values.shaderName + " " + shader.ToString() + ", which is mapped by its property names" );
        }
    }
    else
    if ( CUnityBuiltins::SHADERKIND_MISSING != CUnityBuiltins::ClassifyPipelineShader( shader.guid, values.shaderName ) )
    {
        // a shader of the render pipeline packages, which the asset packages do not hold
        values.kind = CUnityBuiltins::ClassifyPipelineShader( shader.guid, values.shaderName );
    }
    else
    {
        CORE::CString shaderPath;
        if ( m_project.ResolveGuid( shader.guid, shaderPath ) )
        {
            m_project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, shaderPath, shader.guid, true );
            values.shader = m_project.GetShader( shaderPath );
            values.shaderPath = shaderPath;
            const bool graph = "shadergraph" == ASSETCONVERTER::CVfsPaths::ExtensionOf( shaderPath );
            values.kind = graph ? CUnityBuiltins::SHADERKIND_SHADERGRAPH : CUnityBuiltins::SHADERKIND_CUSTOM;
            values.shaderName = GUCEF_NULL != values.shader ? values.shader->name : ASSETCONVERTER::CVfsPaths::StemOf( shaderPath );
        }
        else
        {
            values.shaderName = "shader " + shader.ToString();
            const bool hdrp = values.textures.find( "_BaseColorMap" ) != values.textures.end() && values.textures.find( "_MaskMap" ) != values.textures.end();
            if ( hdrp )
            {
                values.kind = CUnityBuiltins::SHADERKIND_HDRPLIT;
                values.shaderName = "HDRP/Lit";
                m_project.Approximate( values.subject, "the shader " + shader.ToString() + " is not in the package: its property set is that of HDRP Lit, which is assumed" );
            }
            else
            {
                m_project.Warn( values.subject, "the shader " + shader.ToString() + " is not in the package: the properties of the material are mapped by name" );
            }
        }
    }

    RecordSource( values, shader, material );
    if ( shader.IsBuiltin() || ( 0 == shader.type && shader.guid.IsNULLOrEmpty() && !shader.IsNull() ) )
        material.m_source.properties.SetAttribute( "builtinShader", (Int64) shader.fileId );
    values.mapping = material.m_source.properties.AddChild( "mapping", GUCEF_DATATYPE_OBJECT );
    values.mapping->SetAttribute( "colours", "sRGB to linear" );
    values.mapping->SetAttribute( "colourSpaceOfTextures", "by slot" );

    // the manifest rules override the mapping of the shader
    const CORE::CDataNode* rules = m_project.GetSettings().FindChild( "shaderPropertyMaps" );
    const bool ruled = GUCEF_NULL != rules && GUCEF_NULL != rules->FindChild( values.shaderName );

    switch ( ruled ? CUnityBuiltins::SHADERKIND_COUNT : values.kind )
    {
        case CUnityBuiltins::SHADERKIND_STANDARD: MapStandard( values, material, false ); break;
        case CUnityBuiltins::SHADERKIND_STANDARDSPECULAR: MapStandard( values, material, true ); break;
        case CUnityBuiltins::SHADERKIND_LEGACYDIFFUSE: MapLegacyDiffuse( values, material ); break;
        case CUnityBuiltins::SHADERKIND_URPLIT: MapUrpLit( values, material ); break;
        case CUnityBuiltins::SHADERKIND_URPSIMPLELIT: MapUrpSimpleLit( values, material ); break;
        case CUnityBuiltins::SHADERKIND_URPUNLIT: MapUrpUnlit( values, material ); break;
        case CUnityBuiltins::SHADERKIND_URPPARTICLESUNLIT: MapUrpParticles( values, material, false ); break;
        case CUnityBuiltins::SHADERKIND_URPPARTICLESLIT: MapUrpParticles( values, material, true ); break;
        case CUnityBuiltins::SHADERKIND_HDRPLIT: MapHdrpLit( values, material ); break;
        case CUnityBuiltins::SHADERKIND_HDRPUNLIT: MapHdrpUnlit( values, material ); break;
        case CUnityBuiltins::SHADERKIND_BUILTINPARTICLE:
        case CUnityBuiltins::SHADERKIND_BUILTINSPRITE:
        case CUnityBuiltins::SHADERKIND_BUILTINUNLIT:
        {
            const CUnityBuiltins::SBuiltinShader* builtin = CUnityBuiltins::FindBuiltinShader( shader.fileId );
            if ( GUCEF_NULL != builtin && builtin->mapped )
                MapBuiltinShader( values, material, *builtin );
            else
                MapByHeuristic( values, material );
            break;
        }
        default: MapByHeuristic( values, material ); break;
    }
    if ( !ruled && CUnityBuiltins::SHADERKIND_SHADERGRAPH == values.kind && !values.shaderPath.IsNULLOrEmpty() )
        MapShaderGraph( values, material );
    MarkDecalDomain( values, material );
    return true;
}

/*-------------------------------------------------------------------------*/

/** What the lowering of a shader graph takes from the project and from the material that uses it */
class CUnityMaterialReader::CGraphContext : public CUnityShaderGraphLowering::CIContext
{
    public:

    CGraphContext( CUnityMaterialReader& reader, SValues& values ) : m_reader( reader ), m_values( values ), m_paths(), m_srgb() {}

    virtual const CUnityShaderGraph* GetSubGraph( const CORE::CString& guid ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CString path;
        if ( !m_reader.m_project.ResolveGuid( guid, path ) || "shadersubgraph" != ASSETCONVERTER::CVfsPaths::ExtensionOf( path ) )
            return GUCEF_NULL;
        m_reader.m_project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, path, guid, true );
        return m_reader.m_project.GetShaderGraph( path );
    }

    virtual CUnityRenderPipeline::EKind GetRenderPipeline( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_reader.m_project.GetRenderPipeline().kind;
    }

    virtual bool IsKeywordEnabled( const CORE::CString& referenceName ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_values.keywords.find( referenceName ) != m_values.keywords.end();
    }

    virtual bool GetNumbers( const CORE::CString& referenceName, bool isColour, GUCEF::vector< Float32 >& numbers ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        numbers.clear();
        TColourMap::const_iterator colour = m_values.colours.find( referenceName );
        if ( colour != m_values.colours.end() )
        {
            for ( UInt32 c=0; c<4; ++c )
                numbers.push_back( isColour && c < 3 ? SrgbToLinear( (*colour).second[ c ] ) : (*colour).second[ c ] );
            return true;
        }
        TFloatMap::const_iterator number = m_values.floats.find( referenceName );
        if ( number == m_values.floats.end() )
            return false;
        numbers.push_back( (*number).second );
        return true;
    }

    virtual bool HasTexture( const CORE::CString& referenceName, const CORE::CString& defaultGuid, bool& srgb ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CString path;
        TTexEnvMap::const_iterator env = m_values.textures.find( referenceName );
        if ( env != m_values.textures.end() && !(*env).second.texture.IsNull() )
        {
            if ( !m_reader.ResolveTexture( m_values, referenceName, path ) )
                path.Clear();
        }
        else
        if ( !defaultGuid.IsNULLOrEmpty() && m_reader.m_project.ResolveGuid( defaultGuid, path ) && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
        {
            m_reader.m_project.AddDependency( path );
            m_reader.m_project.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path, defaultGuid );
        }
        else
            path.Clear();
        if ( path.IsNULLOrEmpty() )
            return false;
        // the importer of the texture decides: the data of a normal map or a texture that is not sRGB is read as it is
        const CUnityMeta* meta = m_reader.m_project.GetMeta( path );
        srgb = GUCEF_NULL == meta || ( 1 != meta->textureType && ( 1 == meta->sRGBTexture || ( meta->sRGBTexture < 0 && 0 == meta->linearTexture ) ) );
        m_paths[ referenceName ] = path;
        m_srgb[ referenceName ] = srgb;
        return true;
    }

    CORE::CString::StringMap m_paths;
    GUCEF::map< CORE::CString, bool > m_srgb;

    private:

    CUnityMaterialReader& m_reader;
    SValues& m_values;
};

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapShaderGraph( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    const CUnityShaderGraph* source = m_project.GetShaderGraph( values.shaderPath );
    if ( GUCEF_NULL == source )
        return;

    CGraphContext context( *this, values );
    CUnityShaderGraphLowering lowering( *source, context );
    ASSETCONVERTER::CAssetMaterialGraph graph;
    if ( !lowering.Lower( graph ) )
    {
        CORE::CString what;
        for ( CORE::CString::StringSet::const_iterator u = lowering.GetUnsupported().begin(); u != lowering.GetUnsupported().end(); ++u )
            what += ( what.IsNULLOrEmpty() ? "" : ", " ) + *u;
        m_project.Warn( values.subject, "the shader graph " + values.shaderName + " is not lowered to a material graph: " + what + " (the properties are mapped by their names)" );
        return;
    }
    if ( !lowering.GetDropped().empty() )
    {
        CORE::CString what;
        for ( CORE::CString::StringSet::const_iterator d = lowering.GetDropped().begin(); d != lowering.GetDropped().end(); ++d )
            what += ( what.IsNULLOrEmpty() ? "" : ", " ) + *d;
        m_project.Approximate( values.subject, "the shader graph " + values.shaderName + ": " + what + " are not reproduced by the material graph" );
    }

    if ( "decal" == graph.domain )
    {
        // the graph of a decal target: the material is a decal material that changes the properties the target names
        const UInt32 affects = graph.GetDecalAffects();
        material.m_domain = CAssetMaterial::DOMAIN_DECAL;
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        material.m_decalAffects = affects;
        material.m_decalBlend = CAssetDecal::AFFECTS_EMISSIVE == affects ? CAssetMaterial::DECALBLEND_EMISSIVE : CAssetMaterial::DECALBLEND_TRANSLUCENT;
        if ( GUCEF_NULL != values.mapping )
            values.mapping->SetAttribute( "domain", CORE::CString( "decal" ) );
        m_project.Info( values.subject, "the shader graph " + values.shaderName + " is a decal graph: it changes " + CORE::UInt32ToString( affects ) + " (the CAssetDecal affects bits) of the surface under it" );
    }

    const CORE::CString hash = m_project.GetScene().AddMaterialGraph( graph );
    CORE::CDataNode* extension = material.m_extensions.FindChild( "GUCEF_material_graph" );
    if ( GUCEF_NULL == extension )
        extension = material.m_extensions.AddChild( "GUCEF_material_graph", GUCEF_DATATYPE_OBJECT );
    extension->SetAttribute( "graph", hash );
    extension->SetAttribute( "hash", hash );
    CORE::CDataNode* parameters = extension->AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
    for ( CUnityShaderGraphLowering::TValueMap::const_iterator v = lowering.GetParameterValues().begin(); v != lowering.GetParameterValues().end(); ++v )
    {
        CORE::CDataNode::TVariantVector list;
        for ( size_t i=0; i<(*v).second.size(); ++i )
            list.push_back( CORE::CVariant( (*v).second[ i ] ) );
        parameters->SetValuesOfChildByName( (*v).first, list );
    }
    CORE::CDataNode* bindings = extension->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
    for ( CORE::CString::StringMap::const_iterator t = lowering.GetTextures().begin(); t != lowering.GetTextures().end(); ++t )
    {
        // a variant of a texture made by a Sampler State node is bound to the texture it is a variant of
        CORE::CString::StringMap::const_iterator origin = lowering.GetTextureOrigins().find( (*t).first );
        const CORE::CString& reference = origin != lowering.GetTextureOrigins().end() ? (*origin).second : (*t).first;
        CORE::CString::StringMap::const_iterator path = context.m_paths.find( reference );
        if ( path == context.m_paths.end() )
            continue;
        CORE::CString::StringVector sources;
        sources.push_back( (*path).second );
        const bool srgb = context.m_srgb[ reference ];
        const Int32 index = AddTexture( sources, CAssetTexture::TOperationVector(), srgb ? ASSETCONVERTER::TEXTUREUSAGE_COLOUR : ASSETCONVERTER::TEXTUREUSAGE_MASK,
                                        ASSETCONVERTER::CVfsPaths::StemOf( (*path).second ), "graph texture " + (*t).first, values.subject );
        CORE::CDataNode* entry = bindings->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", (*t).first );
        entry->SetAttribute( "texture", index );
    }
    values.mapping->SetAttribute( "materialGraph", hash );
    m_project.Info( values.subject, "the shader graph " + values.shaderName + " is lowered to the material graph " + hash );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MarkDecalDomain( const SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    const bool known = CUnityBuiltins::SHADERKIND_RENDERPIPELINE == values.kind && values.shaderName.HasSubstr( "Decal" ) >= 0;
    const bool marked = values.floats.find( "_DecalMeshBiasType" ) != values.floats.end() || values.floats.find( "_DecalMeshDepthBias" ) != values.floats.end() ||
                        values.floats.find( "_AffectAlbedo" ) != values.floats.end();
    if ( !known && !marked )
        return;

    material.m_domain = CAssetMaterial::DOMAIN_DECAL;
    material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    UInt32 affects = 0;
    if ( GetFloat( values, "_AffectAlbedo", 1.0f ) > 0.5f ) affects |= CAssetDecal::AFFECTS_BASECOLOUR;
    if ( GetFloat( values, "_AffectNormal", 1.0f ) > 0.5f ) affects |= CAssetDecal::AFFECTS_NORMAL;
    if ( GetFloat( values, "_AffectAO", 0.0f ) > 0.5f ) affects |= CAssetDecal::AFFECTS_OCCLUSION;
    if ( GetFloat( values, "_AffectMetal", 1.0f ) > 0.5f ) affects |= CAssetDecal::AFFECTS_METALLIC;
    if ( GetFloat( values, "_AffectSmoothness", 1.0f ) > 0.5f ) affects |= CAssetDecal::AFFECTS_ROUGHNESS;
    if ( GetFloat( values, "_AffectEmission", 0.0f ) > 0.5f ) affects |= CAssetDecal::AFFECTS_EMISSIVE;
    material.m_decalAffects = affects;
    material.m_decalBlend = CAssetDecal::AFFECTS_EMISSIVE == affects ? CAssetMaterial::DECALBLEND_EMISSIVE : CAssetMaterial::DECALBLEND_TRANSLUCENT;
    if ( GUCEF_NULL != values.mapping )
        values.mapping->SetAttribute( "domain", CORE::CString( "decal" ) );
    m_project.Info( values.subject, "the material is a decal material (" + values.shaderName + "): it changes " + CORE::UInt32ToString( affects ) + " (the CAssetDecal affects bits) of the surface under it and is alpha blended" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityMaterialReader::HasTexture( const SValues& values, const CORE::CString& property ) const
{GUCEF_TRACE;

    TTexEnvMap::const_iterator i = values.textures.find( property );
    return i != values.textures.end() && !(*i).second.texture.IsNull();
}

/*-------------------------------------------------------------------------*/

Float32
CUnityMaterialReader::GetFloat( const SValues& values, const CORE::CString& property, Float32 defaultValue ) const
{GUCEF_TRACE;

    TFloatMap::const_iterator i = values.floats.find( property );
    return i == values.floats.end() ? defaultValue : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CUnityMaterialReader::GetColour( const SValues& values, const CORE::CString& property, Float32 linear[ 4 ] ) const
{GUCEF_TRACE;

    TColourMap::const_iterator i = values.colours.find( property );
    if ( i == values.colours.end() )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        linear[ c ] = SrgbToLinear( (*i).second[ c ] );
    linear[ 3 ] = (*i).second[ 3 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityMaterialReader::ResolveTexture( SValues& values, const CORE::CString& property, CORE::CString& vfsPath )
{GUCEF_TRACE;

    TTexEnvMap::const_iterator i = values.textures.find( property );
    if ( i == values.textures.end() || (*i).second.texture.IsNull() )
        return false;
    const CUnityReference& texture = (*i).second.texture;
    if ( texture.IsBuiltin() || texture.guid.IsNULLOrEmpty() )
    {
        m_project.Warn( values.subject, property + " uses the built-in texture " + texture.ToString() + ", which is not in the package: the slot is left empty" );
        return false;
    }
    if ( !m_project.ResolveGuid( texture.guid, vfsPath ) || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) )
    {
        m_project.Warn( values.subject, property + " uses the texture " + texture.ToString() + ", which is not in the package: the slot is left empty" );
        m_project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, texture.guid );
        return false;
    }
    m_project.AddDependency( vfsPath );
    m_project.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, vfsPath, texture.guid );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityMaterialReader::AddTexture( const CORE::CString::StringVector& sources, const CAssetTexture::TOperationVector& operations, ASSETCONVERTER::TTextureUsage usage,
                                  const CORE::CString& name, const CORE::CString& slot, const CORE::CString& subject )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.m_name = name;
    texture.m_sources = sources;
    texture.m_operations = operations;
    texture.m_usage = usage;
    texture.m_wrapS = IMAGE::WRAPMODE_REPEAT;
    texture.m_wrapT = IMAGE::WRAPMODE_REPEAT;

    CORE::CString key = "texture|" + ASSETCONVERTER::ToString( usage );
    for ( size_t s=0; s<sources.size(); ++s )
        key += "|" + sources[ s ];
    key += "|" + texture.GetChainKeyText();
    Int32 index = -1;
    if ( m_project.TryGetCached( key, index ) )
        return index;

    // the sampler from the texture importer of the main source; its colour flag only goes into the report
    const CUnityMeta* meta = m_project.GetMeta( sources[ 0 ] );
    if ( GUCEF_NULL != meta )
    {
        const Int32 wrapU = meta->wrapU >= 0 ? meta->wrapU : meta->wrapMode;
        const Int32 wrapV = meta->wrapV >= 0 ? meta->wrapV : meta->wrapMode;
        texture.m_wrapS = 1 == wrapU ? IMAGE::WRAPMODE_CLAMP : ( 2 == wrapU || 3 == wrapU ? IMAGE::WRAPMODE_MIRROR : IMAGE::WRAPMODE_REPEAT );
        texture.m_wrapT = 1 == wrapV ? IMAGE::WRAPMODE_CLAMP : ( 2 == wrapV || 3 == wrapV ? IMAGE::WRAPMODE_MIRROR : IMAGE::WRAPMODE_REPEAT );
        const bool flaggedSrgb = 1 == meta->sRGBTexture || ( meta->sRGBTexture < 0 && 0 == meta->linearTexture );
        const bool flaggedLinear = 0 == meta->sRGBTexture || 1 == meta->linearTexture;
        const bool slotLinear = ASSETCONVERTER::TEXTUREUSAGE_COLOUR != usage;
        if ( ( slotLinear && flaggedSrgb && 1 != meta->textureType ) || ( !slotLinear && flaggedLinear ) )
            m_project.Info( subject, slot + " uses " + m_project.Describe( sources[ 0 ] ) + ", whose texture importer marks it " + ( flaggedSrgb ? "sRGB" : "linear" ) +
                            ": the slot decides, it is read as " + ( slotLinear ? "linear" : "sRGB" ) );
    }
    m_project.GetScene().m_textures.push_back( texture );
    index = (Int32) m_project.GetScene().m_textures.size() - 1;
    m_project.SetCached( key, index );
    return index;
}

/*-------------------------------------------------------------------------*/

CAssetTextureReference
CUnityMaterialReader::UseTexture( SValues& values, const CORE::CString& property, ASSETCONVERTER::TTextureUsage usage, const CORE::CString& slot,
                                  const CORE::CString& transformProperty )
{GUCEF_TRACE;

    CAssetTextureReference reference;
    CORE::CString path;
    if ( !ResolveTexture( values, property, path ) )
        return reference;
    CORE::CString::StringVector sources;
    sources.push_back( path );
    CAssetTexture::TOperationVector operations;
    CORE::CString name = ASSETCONVERTER::CVfsPaths::StemOf( path );
    if ( "occlusionTexture" == slot )
    {
        // Unity reads occlusion from G, glTF from R
        operations.push_back( CTextureOperation::ExtractChannel( 1 ) );
        name += "_occlusion";
    }
    reference.textureIndex = AddTexture( sources, operations, usage, name, slot, values.subject );

    // tiling and offset: Unity's UV origin is at the bottom, that of the model at the top
    SetTransform( values, values.textures.find( transformProperty ) != values.textures.end() ? transformProperty : property, reference );
    values.mapping->SetAttribute( slot, property );
    return reference;
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::SetTransform( const SValues& values, const CORE::CString& property, CAssetTextureReference& reference ) const
{GUCEF_TRACE;

    TTexEnvMap::const_iterator source = values.textures.find( property );
    if ( source == values.textures.end() || !reference.IsUsed() )
        return;
    const STexEnv& env = (*source).second;
    if ( 1.0f != env.scale[ 0 ] || 1.0f != env.scale[ 1 ] || 0.0f != env.offset[ 0 ] || 0.0f != env.offset[ 1 ] )
    {
        // Unity's UV origin is at the bottom, that of the model at the top
        reference.hasTransform = true;
        reference.tiling[ 0 ] = env.scale[ 0 ];
        reference.tiling[ 1 ] = env.scale[ 1 ];
        reference.offset[ 0 ] = env.offset[ 0 ];
        reference.offset[ 1 ] = 1.0f - env.scale[ 1 ] - env.offset[ 1 ];
    }
}

/*-------------------------------------------------------------------------*/

CAssetTextureReference
CUnityMaterialReader::UseMetallicGloss( SValues& values, const CORE::CString& metallicProperty, const CORE::CString& smoothnessProperty, Float32 smoothnessScale, bool metallicFromRed,
                                        const CORE::CString& transformProperty )
{GUCEF_TRACE;

    CAssetTextureReference reference;
    CORE::CString metallicPath;
    CORE::CString smoothnessPath;
    if ( !ResolveTexture( values, metallicProperty, metallicPath ) )
        return reference;
    if ( smoothnessProperty == metallicProperty )
        smoothnessPath = metallicPath;
    else
    if ( !ResolveTexture( values, smoothnessProperty, smoothnessPath ) )
        smoothnessPath = metallicPath;

    // B = metallic (R of the map), G = 1 - smoothness * scale (A of the map or of the albedo)
    CORE::CString::StringVector sources;
    sources.push_back( metallicPath );
    Int32 smoothnessSource = 0;
    if ( smoothnessPath != metallicPath )
    {
        sources.push_back( smoothnessPath );
        smoothnessSource = 1;
    }
    const Int32 packSources[ 4 ] = { -1, smoothnessSource, metallicFromRed ? 0 : -1, -1 };
    const UInt32 packChannels[ 4 ] = { 0, 3, 0, 0 };
    CAssetTexture::TOperationVector operations;
    operations.push_back( CTextureOperation::Pack( packSources, packChannels ) );
    operations.push_back( CTextureOperation::ScaleBias( 0x2, -smoothnessScale, 1.0f ) );
    reference.textureIndex = AddTexture( sources, operations, ASSETCONVERTER::TEXTUREUSAGE_MASK, ASSETCONVERTER::CVfsPaths::StemOf( metallicPath ) + "_metallicRoughness",
                                         "metallicRoughnessTexture", values.subject );
    values.mapping->SetAttribute( "metallicRoughnessTexture", metallicProperty + ( smoothnessPath != metallicPath ? " + " + smoothnessProperty + " alpha" : CORE::CString( " alpha" ) ) );
    SetTransform( values, values.textures.find( transformProperty ) != values.textures.end() ? transformProperty : metallicProperty, reference );
    return reference;
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::SetEmission( SValues& values, CAssetMaterial& material, const CORE::CString& mapProperty, const CORE::CString& colourProperty, bool needsKeyword,
                                   const CORE::CString& transformProperty )
{GUCEF_TRACE;

    Float32 colour[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const bool hasColour = GetColour( values, colourProperty, colour ) && ( colour[ 0 ] > 0.0f || colour[ 1 ] > 0.0f || colour[ 2 ] > 0.0f );
    const bool hasMap = HasTexture( values, mapProperty );
    if ( !hasColour && !hasMap )
        return;
    if ( needsKeyword && values.keywords.find( "_EMISSION" ) == values.keywords.end() )
    {
        if ( hasColour )
            m_project.Info( values.subject, "has an emission colour without the _EMISSION keyword: Unity does not show it, it is not used" );
        return;
    }
    if ( !hasColour )
        return;     // the map is multiplied by black
    Float32 strength = colour[ 0 ];
    if ( colour[ 1 ] > strength ) strength = colour[ 1 ];
    if ( colour[ 2 ] > strength ) strength = colour[ 2 ];
    if ( strength > 1.0f )
    {
        for ( UInt32 c=0; c<3; ++c )
            material.m_emissiveFactor[ c ] = colour[ c ] / strength;
        material.m_emissiveStrength = strength;
    }
    else
    {
        for ( UInt32 c=0; c<3; ++c )
            material.m_emissiveFactor[ c ] = colour[ c ];
    }
    values.mapping->SetAttribute( "emissiveFactor", colourProperty );
    if ( hasMap )
        material.m_emissiveTexture = UseTexture( values, mapProperty, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "emissiveTexture", transformProperty );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapStandard( SValues& values, CAssetMaterial& material, bool specular )
{GUCEF_TRACE;

    Float32 colour[ 4 ];
    if ( GetColour( values, "_Color", colour ) )
    {
        for ( UInt32 c=0; c<4; ++c )
            material.m_baseColorFactor[ c ] = colour[ c ];
        values.mapping->SetAttribute( "baseColorFactor", "_Color" );
    }
    material.m_baseColorTexture = UseTexture( values, "_MainTex", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );

    // the rendering mode; 3 (Transparent) premultiplies the diffuse colour in the shader and keeps the highlights
    const Int32 mode = (Int32) GetFloat( values, "_Mode", 0.0f );
    if ( 1 == mode )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        material.m_alphaCutoff = GetFloat( values, "_Cutoff", 0.5f );
    }
    else
    if ( 2 == mode || 3 == mode )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        if ( 3 == mode )
            m_project.Approximate( values.subject, "rendering mode Transparent (premultiplied alpha, highlights kept at full strength) is written as alpha blending" );
    }

    if ( HasTexture( values, "_BumpMap" ) )
    {
        if ( values.keywords.find( "_NORMALMAP" ) != values.keywords.end() )
        {
            material.m_normalTexture = UseTexture( values, "_BumpMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture", "_MainTex" );
            material.m_normalTexture.scale = GetFloat( values, "_BumpScale", 1.0f );
        }
        else
        {
            m_project.Info( values.subject, "_BumpMap is set without the _NORMALMAP keyword: Unity does not use it, it is not used" );
        }
    }

    const Float32 smoothness = GetFloat( values, "_Glossiness", 0.5f );
    const Float32 glossMapScale = GetFloat( values, "_GlossMapScale", 1.0f );
    const bool smoothnessFromAlbedo = 1 == (Int32) GetFloat( values, "_SmoothnessTextureChannel", 0.0f );
    const CORE::CString mapProperty = specular ? "_SpecGlossMap" : "_MetallicGlossMap";
    const CORE::CString mapKeyword = specular ? "_SPECGLOSSMAP" : "_METALLICGLOSSMAP";
    const bool useMap = HasTexture( values, mapProperty ) && values.keywords.find( mapKeyword ) != values.keywords.end();
    if ( HasTexture( values, mapProperty ) && !useMap )
        m_project.Info( values.subject, mapProperty + " is set without the " + mapKeyword + " keyword: Unity does not use it, it is not used" );
    if ( useMap )
        material.m_metallicRoughnessTexture = UseMetallicGloss( values, mapProperty, smoothnessFromAlbedo ? "_MainTex" : mapProperty, glossMapScale, !specular, "_MainTex" );
    if ( useMap && material.m_metallicRoughnessTexture.IsUsed() )
    {
        material.m_metallicFactor = specular ? 0.0f : 1.0f;
        material.m_roughnessFactor = 1.0f;
    }
    else
    {
        material.m_metallicFactor = specular ? 0.0f : GetFloat( values, "_Metallic", 0.0f );
        material.m_roughnessFactor = 1.0f - ( smoothnessFromAlbedo && material.m_baseColorTexture.IsUsed() ? glossMapScale : smoothness );
        values.mapping->SetAttribute( "metallicFactor", specular ? "0" : "_Metallic" );
        values.mapping->SetAttribute( "roughnessFactor", smoothnessFromAlbedo ? "1 - _GlossMapScale" : "1 - _Glossiness" );
        if ( smoothnessFromAlbedo && material.m_baseColorTexture.IsUsed() )
            m_project.Approximate( values.subject, "the smoothness comes from the alpha of the albedo, which is not packed without a metallic map: the scale is used as smoothness" );
    }
    m_project.Approximate( values.subject, "roughness is one minus Unity's smoothness" );

    if ( specular )
    {
        Float32 specColour[ 4 ] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GetColour( values, "_SpecColor", specColour );
        CORE::CDataNode* extension = material.m_extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT );
        CORE::CString::StringVector factor;
        for ( UInt32 c=0; c<3; ++c )
            factor.push_back( CORE::FloatToString( specColour[ c ] ) );
        extension->SetAttribute( "specularFactor", 1.0f );
        CORE::CDataNode* colourNode = extension->AddChild( "specularColorFactor", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<3; ++c )
            colourNode->AddValueAsChild( CORE::CVariant( specColour[ c ] ) );
        values.mapping->SetAttribute( "KHR_materials_specular", "_SpecColor" );
        m_project.Approximate( values.subject, "the specular setup is written as metal-roughness (metallic 0) with KHR_materials_specular from _SpecColor; the colours of the specular map stay in the sidecar" );
    }

    if ( HasTexture( values, "_OcclusionMap" ) )
    {
        material.m_occlusionTexture = UseTexture( values, "_OcclusionMap", ASSETCONVERTER::TEXTUREUSAGE_MASK, "occlusionTexture", "_MainTex" );
        material.m_occlusionTexture.scale = GetFloat( values, "_OcclusionStrength", 1.0f );
    }
    SetEmission( values, material, "_EmissionMap", "_EmissionColor", true, "_MainTex" );

    const char* const unsupported[] = { "_ParallaxMap", "_DetailAlbedoMap", "_DetailNormalMap", "_DetailMask" };
    for ( UInt32 u=0; u<4; ++u )
        if ( HasTexture( values, unsupported[ u ] ) )
            m_project.Skip( values.subject, CORE::CString( unsupported[ u ] ) + " is not part of glTF core: it is kept in the sidecar" );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapLegacyDiffuse( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    Float32 colour[ 4 ];
    if ( GetColour( values, "_Color", colour ) )
    {
        for ( UInt32 c=0; c<4; ++c )
            material.m_baseColorFactor[ c ] = colour[ c ];
        values.mapping->SetAttribute( "baseColorFactor", "_Color" );
    }
    material.m_baseColorTexture = UseTexture( values, "_MainTex", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 1.0f;
    m_project.Approximate( values.subject, "the legacy diffuse shader (Lambert) is written as a rough dielectric" );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapUrpSurface( SValues& values, CAssetMaterial& material, bool particles )
{GUCEF_TRACE;

    Float32 colour[ 4 ];
    if ( GetColour( values, "_BaseColor", colour ) )
    {
        for ( UInt32 c=0; c<4; ++c )
            material.m_baseColorFactor[ c ] = colour[ c ];
        values.mapping->SetAttribute( "baseColorFactor", "_BaseColor" );
    }
    material.m_baseColorTexture = UseTexture( values, "_BaseMap", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );

    // surface: opaque or transparent with a blend mode; alpha clipping; culling
    if ( 1 == (Int32) GetFloat( values, "_Surface", 0.0f ) )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        const Int32 blend = (Int32) GetFloat( values, "_Blend", 0.0f );
        if ( 0 != blend && !particles )
            m_project.Approximate( values.subject, "the URP blend mode " + CORE::Int32ToString( blend ) + " (1 premultiply, 2 additive, 3 multiply) is written as alpha blending" );
    }
    else
    if ( 1 == (Int32) GetFloat( values, "_AlphaClip", 0.0f ) )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        material.m_alphaCutoff = GetFloat( values, "_Cutoff", 0.5f );
    }
    material.m_doubleSided = 0 == (Int32) GetFloat( values, "_Cull", 2.0f );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapUrpLit( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    MapUrpSurface( values, material, false );

    if ( HasTexture( values, "_BumpMap" ) && values.keywords.find( "_NORMALMAP" ) != values.keywords.end() )
    {
        material.m_normalTexture = UseTexture( values, "_BumpMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture", "_BaseMap" );
        material.m_normalTexture.scale = GetFloat( values, "_BumpScale", 1.0f );
    }
    else
    if ( HasTexture( values, "_BumpMap" ) )
    {
        m_project.Info( values.subject, "_BumpMap is set without the _NORMALMAP keyword: URP does not use it, it is not used" );
    }

    const bool metallicWorkflow = 1 == (Int32) GetFloat( values, "_WorkflowMode", 1.0f );
    const Float32 smoothness = GetFloat( values, "_Smoothness", 0.5f );
    const bool smoothnessFromAlbedo = 1 == (Int32) GetFloat( values, "_SmoothnessTextureChannel", 0.0f );
    const CORE::CString mapProperty = metallicWorkflow ? "_MetallicGlossMap" : "_SpecGlossMap";
    const bool useMap = HasTexture( values, mapProperty ) && values.keywords.find( "_METALLICSPECGLOSSMAP" ) != values.keywords.end();
    if ( HasTexture( values, mapProperty ) && !useMap )
        m_project.Info( values.subject, mapProperty + " is set without the _METALLICSPECGLOSSMAP keyword: URP does not use it, it is not used" );
    if ( useMap )
        material.m_metallicRoughnessTexture = UseMetallicGloss( values, mapProperty, smoothnessFromAlbedo ? "_BaseMap" : mapProperty, smoothness, metallicWorkflow, "_BaseMap" );
    if ( useMap && material.m_metallicRoughnessTexture.IsUsed() )
    {
        material.m_metallicFactor = metallicWorkflow ? 1.0f : 0.0f;
        material.m_roughnessFactor = 1.0f;
    }
    else
    {
        material.m_metallicFactor = metallicWorkflow ? GetFloat( values, "_Metallic", 0.0f ) : 0.0f;
        material.m_roughnessFactor = 1.0f - smoothness;
        values.mapping->SetAttribute( "metallicFactor", metallicWorkflow ? "_Metallic" : "0" );
        values.mapping->SetAttribute( "roughnessFactor", "1 - _Smoothness" );
    }
    m_project.Approximate( values.subject, "roughness is one minus Unity's smoothness" );
    if ( !metallicWorkflow )
    {
        Float32 specColour[ 4 ] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GetColour( values, "_SpecColor", specColour );
        CORE::CDataNode* extension = material.m_extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT );
        extension->SetAttribute( "specularFactor", 1.0f );
        CORE::CDataNode* colourNode = extension->AddChild( "specularColorFactor", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<3; ++c )
            colourNode->AddValueAsChild( CORE::CVariant( specColour[ c ] ) );
        m_project.Approximate( values.subject, "the specular workflow is written as metal-roughness (metallic 0) with KHR_materials_specular from _SpecColor" );
    }

    if ( HasTexture( values, "_OcclusionMap" ) )
    {
        material.m_occlusionTexture = UseTexture( values, "_OcclusionMap", ASSETCONVERTER::TEXTUREUSAGE_MASK, "occlusionTexture", "_BaseMap" );
        material.m_occlusionTexture.scale = GetFloat( values, "_OcclusionStrength", 1.0f );
    }
    SetEmission( values, material, "_EmissionMap", "_EmissionColor", true, "_BaseMap" );

    if ( values.keywords.find( "_CLEARCOAT" ) != values.keywords.end() || values.keywords.find( "_CLEARCOATMAP" ) != values.keywords.end() )
    {
        CORE::CDataNode* clearcoat = material.m_extensions.AddChild( "KHR_materials_clearcoat", GUCEF_DATATYPE_OBJECT );
        clearcoat->SetAttribute( "clearcoatFactor", GetFloat( values, "_ClearCoatMask", 0.0f ) );
        clearcoat->SetAttribute( "clearcoatRoughnessFactor", 1.0f - GetFloat( values, "_ClearCoatSmoothness", 0.0f ) );
        values.mapping->SetAttribute( "KHR_materials_clearcoat", "_ClearCoatMask, 1 - _ClearCoatSmoothness" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapUrpSimpleLit( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    MapUrpSurface( values, material, false );
    if ( HasTexture( values, "_BumpMap" ) && values.keywords.find( "_NORMALMAP" ) != values.keywords.end() )
    {
        material.m_normalTexture = UseTexture( values, "_BumpMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture", "_BaseMap" );
        material.m_normalTexture.scale = GetFloat( values, "_BumpScale", 1.0f );
    }

    // Blinn-Phong: a specular colour (or map) and a smoothness, from the map's alpha or the base map's (_SmoothnessSource 1)
    const Float32 smoothness = GetFloat( values, "_Smoothness", 0.5f );
    const bool smoothnessFromBase = 1 == (Int32) GetFloat( values, "_SmoothnessSource", 0.0f );
    const bool useMap = HasTexture( values, "_SpecGlossMap" ) && values.keywords.find( "_SPECGLOSSMAP" ) != values.keywords.end();
    material.m_metallicFactor = 0.0f;
    if ( useMap )
        material.m_metallicRoughnessTexture = UseMetallicGloss( values, "_SpecGlossMap", smoothnessFromBase ? "_BaseMap" : "_SpecGlossMap", smoothness, false, "_BaseMap" );
    if ( useMap && material.m_metallicRoughnessTexture.IsUsed() )
    {
        material.m_roughnessFactor = 1.0f;
    }
    else
    {
        material.m_roughnessFactor = 1.0f - smoothness;
        values.mapping->SetAttribute( "roughnessFactor", "1 - _Smoothness" );
    }
    const bool highlights = values.keywords.find( "_SPECULAR_COLOR" ) != values.keywords.end() || useMap;
    if ( highlights )
    {
        Float32 specColour[ 4 ] = { 0.5f, 0.5f, 0.5f, 1.0f };
        GetColour( values, "_SpecColor", specColour );
        CORE::CDataNode* extension = material.m_extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT );
        extension->SetAttribute( "specularFactor", 1.0f );
        CORE::CDataNode* colourNode = extension->AddChild( "specularColorFactor", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<3; ++c )
            colourNode->AddValueAsChild( CORE::CVariant( specColour[ c ] ) );
        values.mapping->SetAttribute( "KHR_materials_specular", "_SpecColor" );
    }
    else
    {
        CORE::CDataNode* extension = material.m_extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT );
        extension->SetAttribute( "specularFactor", 0.0f );
        values.mapping->SetAttribute( "KHR_materials_specular", "0: no specular highlights" );
    }
    m_project.Approximate( values.subject, "Simple Lit (Blinn-Phong) is written as metal-roughness with metallic 0, roughness one minus the smoothness and the specular colour as KHR_materials_specular" );
    SetEmission( values, material, "_EmissionMap", "_EmissionColor", true, "_BaseMap" );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapUrpUnlit( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    MapUrpSurface( values, material, false );
    material.m_unlit = true;
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 1.0f;
    if ( values.shaderName.HasSubstr( "Baked Lit" ) >= 0 )
    {
        if ( HasTexture( values, "_BumpMap" ) )
            material.m_normalTexture = UseTexture( values, "_BumpMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture", "_BaseMap" );
        m_project.Approximate( values.subject, "Baked Lit is lit by the baked lighting only, which is not carried: it is written unlit" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapUrpParticles( SValues& values, CAssetMaterial& material, bool lit )
{GUCEF_TRACE;

    MapUrpSurface( values, material, true );
    material.m_unlit = !lit;
    material.m_metallicFactor = lit ? GetFloat( values, "_Metallic", 0.0f ) : 0.0f;
    material.m_roughnessFactor = lit ? 1.0f - GetFloat( values, "_Smoothness", 0.5f ) : 1.0f;
    if ( lit && HasTexture( values, "_BumpMap" ) && values.keywords.find( "_NORMALMAP" ) != values.keywords.end() )
    {
        material.m_normalTexture = UseTexture( values, "_BumpMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture", "_BaseMap" );
        material.m_normalTexture.scale = GetFloat( values, "_BumpScale", 1.0f );
    }
    SetEmission( values, material, "_EmissionMap", "_EmissionColor", true, "_BaseMap" );

    // how the particle colour combines with the texture: _ColorMode 0 multiply (what the particle model draws)
    const Int32 colourMode = (Int32) GetFloat( values, "_ColorMode", 0.0f );
    if ( 0 != colourMode )
    {
        static const char* const modes[] = { "multiply", "additive", "subtractive", "overlay", "colour", "difference" };
        const CORE::CString mode = colourMode > 0 && colourMode < 6 ? modes[ colourMode ] : CORE::Int32ToString( colourMode );
        m_project.Approximate( values.subject, "the particle colour combines with the texture by " + mode + " in the source: it is drawn multiplied" );
    }
    if ( values.keywords.find( "_FLIPBOOKBLENDING_ON" ) != values.keywords.end() )
        m_project.Approximate( values.subject, "the blending between the frames of the flipbook is not carried: the frames switch" );
    if ( values.keywords.find( "_FADING_ON" ) != values.keywords.end() )
        m_project.Skip( values.subject, "the fading of the particles near the camera has no counterpart" );
    if ( values.keywords.find( "_DISTORTION_ON" ) != values.keywords.end() )
        m_project.Skip( values.subject, "the distortion of what is behind the particles has no counterpart" );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapHdrpUnlit( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    Float32 colour[ 4 ];
    if ( GetColour( values, "_UnlitColor", colour ) )
    {
        for ( UInt32 c=0; c<4; ++c )
            material.m_baseColorFactor[ c ] = colour[ c ];
        values.mapping->SetAttribute( "baseColorFactor", "_UnlitColor" );
    }
    material.m_baseColorTexture = UseTexture( values, "_UnlitColorMap", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );
    material.m_unlit = true;
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 1.0f;
    if ( 1 == (Int32) GetFloat( values, "_SurfaceType", 0.0f ) )
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    else
    if ( 1 == (Int32) GetFloat( values, "_AlphaCutoffEnable", 0.0f ) )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        material.m_alphaCutoff = GetFloat( values, "_AlphaCutoff", 0.5f );
    }
    material.m_doubleSided = 1 == (Int32) GetFloat( values, "_DoubleSidedEnable", 0.0f );
    SetEmission( values, material, "_EmissiveColorMap", "_EmissiveColor", false );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapHdrpLit( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    Float32 colour[ 4 ];
    if ( GetColour( values, "_BaseColor", colour ) )
    {
        for ( UInt32 c=0; c<4; ++c )
            material.m_baseColorFactor[ c ] = colour[ c ];
        values.mapping->SetAttribute( "baseColorFactor", "_BaseColor" );
    }
    material.m_baseColorTexture = UseTexture( values, "_BaseColorMap", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );
    if ( 1 == (Int32) GetFloat( values, "_SurfaceType", 0.0f ) )
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    else
    if ( 1 == (Int32) GetFloat( values, "_AlphaCutoffEnable", 0.0f ) )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        material.m_alphaCutoff = GetFloat( values, "_AlphaCutoff", 0.5f );
    }
    material.m_doubleSided = 1 == (Int32) GetFloat( values, "_DoubleSidedEnable", 0.0f );
    if ( HasTexture( values, "_NormalMap" ) )
    {
        material.m_normalTexture = UseTexture( values, "_NormalMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture" );
        material.m_normalTexture.scale = GetFloat( values, "_NormalScale", 1.0f );
    }
    if ( HasTexture( values, "_MaskMap" ) )
    {
        // R metallic, G occlusion, B detail mask, A smoothness; the remaps scale the smoothness
        const Float32 smoothnessMax = GetFloat( values, "_SmoothnessRemapMax", 1.0f );
        material.m_metallicRoughnessTexture = UseMetallicGloss( values, "_MaskMap", "_MaskMap", smoothnessMax, true );
        material.m_metallicFactor = 1.0f;
        material.m_roughnessFactor = 1.0f;
        material.m_occlusionTexture = UseTexture( values, "_MaskMap", ASSETCONVERTER::TEXTUREUSAGE_MASK, "occlusionTexture" );
        m_project.Approximate( values.subject, "the HDRP mask map is split into metal-roughness and occlusion; only the maximum of the smoothness remap is applied, the detail mask stays in the sidecar" );
    }
    else
    {
        material.m_metallicFactor = GetFloat( values, "_Metallic", 0.0f );
        material.m_roughnessFactor = 1.0f - GetFloat( values, "_Smoothness", 0.5f );
    }
    SetEmission( values, material, "_EmissiveColorMap", "_EmissiveColor", false );
    if ( material.m_emissiveStrength != 1.0f || material.m_emissiveFactor[ 0 ] > 0.0f || material.m_emissiveFactor[ 1 ] > 0.0f || material.m_emissiveFactor[ 2 ] > 0.0f )
        m_project.Approximate( values.subject, "the HDRP emission is in physical units: its value is used as the emissive strength without a unit conversion" );

    // the features of HDRP Lit that the runtime lighting (CPbrLightingSubRenderState) has no counterpart of: they are named, not approximated
    static const char* const materialIds[ 6 ] = { "Subsurface Scattering (the diffusion profile scattering is a screen space pass that the runtime lighting does not have)", "",
                                                  "Anisotropy", "Iridescence", "Specular Color",
                                                  "Translucent (its transmission takes the thickness and the transmission tint of a diffusion profile, which the runtime lighting does not have)" };
    const Int32 materialId = (Int32) GetFloat( values, "_MaterialID", 1.0f );
    if ( materialId >= 0 && materialId <= 5 && 1 != materialId )
        m_project.Skip( values.subject, CORE::CString( "the HDRP material type " ) + materialIds[ materialId ] + " is not converted: the material is the standard surface" );
    if ( HasTexture( values, "_BentNormalMap" ) )
        m_project.Skip( values.subject, "the bent normal map of the HDRP material is not converted (the runtime lighting has no bent normal)" );
    if ( GetFloat( values, "_CoatMask", 0.0f ) > 0.0f )
        m_project.Skip( values.subject, "the coat mask of the HDRP material is not converted (the clear coat of the runtime lighting has no exact implementation)" );
    if ( HasTexture( values, "_DetailMap" ) )
        m_project.Skip( values.subject, "the detail map of the HDRP material is not converted" );
    if ( HasTexture( values, "_HeightMap" ) && GetFloat( values, "_DisplacementMode", 0.0f ) > 0.0f )
        m_project.Skip( values.subject, "the height map of the HDRP material (its displacement mode) is not converted" );
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapBuiltinShader( SValues& values, CAssetMaterial& material, const CUnityBuiltins::SBuiltinShader& shader )
{GUCEF_TRACE;

    const CORE::CString colourProperty = shader.colourProperty;
    material.m_unlit = !shader.lit;
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 1.0f;
    if ( shader.lit && shader.blendFromMode )
    {
        material.m_metallicFactor = GetFloat( values, "_Metallic", 0.0f );
        material.m_roughnessFactor = 1.0f - GetFloat( values, "_Glossiness", 0.5f );
        if ( HasTexture( values, "_BumpMap" ) && values.keywords.find( "_NORMALMAP" ) != values.keywords.end() )
        {
            material.m_normalTexture = UseTexture( values, "_BumpMap", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture", shader.mainTexture );
            material.m_normalTexture.scale = GetFloat( values, "_BumpScale", 1.0f );
        }
    }

    if ( 0 != shader.mainTexture[ 0 ] )
        material.m_baseColorTexture = UseTexture( values, shader.mainTexture, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );

    // the colour of the shader only: left-over properties of earlier shaders of the material are not read
    for ( UInt32 c=0; c<4; ++c )
        material.m_baseColorFactor[ c ] = 1.0f;
    if ( !colourProperty.IsNULLOrEmpty() )
    {
        TColourMap::const_iterator colour = values.colours.find( colourProperty );
        if ( colour != values.colours.end() )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 scaled = shader.colourScale * (*colour).second[ c ];
                material.m_baseColorFactor[ c ] = SrgbToLinear( scaled > 1.0f ? 1.0f : scaled );
            }
            const Float32 alpha = shader.colourScale * (*colour).second[ 3 ];
            material.m_baseColorFactor[ 3 ] = alpha > 1.0f ? 1.0f : alpha;
            values.mapping->SetAttribute( "baseColorFactor", shader.colourScale > 1.0f ? "2 x " + colourProperty + ", clamped to 1" : colourProperty );
        }
    }

    if ( 0 != shader.emissionProperty[ 0 ] )
    {
        if ( shader.blendFromMode )
        {
            SetEmission( values, material, "_EmissionMap", shader.emissionProperty, true );
        }
        else
        {
            Float32 emission[ 4 ];
            if ( GetColour( values, shader.emissionProperty, emission ) )
            {
                for ( UInt32 c=0; c<3; ++c )
                    material.m_emissiveFactor[ c ] = emission[ c ];
                values.mapping->SetAttribute( "emissiveFactor", shader.emissionProperty );
            }
        }
    }

    // blend and alpha mode
    ASSETCONVERTER::TParticleBlendMode blend = shader.blend;
    ASSETCONVERTER::TAlphaMode alphaMode = shader.alphaMode;
    bool cutout = false;
    if ( shader.blendFromMode )
        blend = CUnityBuiltins::GetStandardParticleBlend( (Int32) GetFloat( values, "_Mode", 0.0f ), alphaMode, cutout );
    material.m_alphaMode = alphaMode;
    if ( ASSETCONVERTER::ALPHAMODE_MASK == alphaMode )
        material.m_alphaCutoff = GetFloat( values, shader.cutoffProperty, 0.5f );
    material.m_doubleSided = shader.blendFromMode ? 0 == (Int32) GetFloat( values, "_Cull", 2.0f ) : shader.cullOff;

    values.mapping->SetAttribute( "blend", ASSETCONVERTER::ToString( blend ) );
    values.mapping->SetAttribute( "table", "built-in shader " + CORE::Int64ToString( shader.fileId ) );

    if ( GUCEF_NULL != shader.approximation )
        m_project.Approximate( values.subject, shader.approximation );
    if ( ASSETCONVERTER::PARTICLEBLEND_ADDITIVE == blend || ASSETCONVERTER::PARTICLEBLEND_SOFTADDITIVE == blend || ASSETCONVERTER::PARTICLEBLEND_MULTIPLY == blend ||
         ASSETCONVERTER::PARTICLEBLEND_SUBTRACT == blend || ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED == blend )
    {
        m_project.Approximate( values.subject, CORE::CString( shader.name ) + " blends " + ASSETCONVERTER::ToString( blend ) + ": particle systems draw it so, a mesh draws the material alpha blended" );
    }
    if ( shader.blendFromMode )
    {
        const Int32 colourMode = (Int32) GetFloat( values, "_ColorMode", 0.0f );
        if ( 0 != colourMode )
        {
            static const char* const modes[] = { "multiply", "additive", "subtractive", "overlay", "colour", "difference" };
            const CORE::CString mode = colourMode > 0 && colourMode < 6 ? modes[ colourMode ] : CORE::Int32ToString( colourMode );
            m_project.Approximate( values.subject, "the particle colour combines with the texture by " + mode + " in the source: it is drawn multiplied" );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityMaterialReader::MapByHeuristic( SValues& values, CAssetMaterial& material )
{GUCEF_TRACE;

    // the candidates: the properties the shader declares, typed by its declaration, or else those of the material
    TCandidateVector candidates;
    if ( GUCEF_NULL != values.shader && !values.shader->properties.empty() )
    {
        for ( size_t p=0; p<values.shader->properties.size(); ++p )
        {
            const CUnityShaderInfo::SProperty& property = values.shader->properties[ p ];
            if ( values.shader->HasAttribute( property, "HideInInspector" ) || "_texcoord" == property.name || "__dirty" == property.name )
                continue;
            SCandidate candidate;
            candidate.name = property.name;
            candidate.lower = KeyOf( property.name );
            candidate.type = CUnityShaderInfo::IsTextureType( property.type ) ? "2D" : ( CUnityShaderInfo::IsColourType( property.type ) ? "Color" : ( CUnityShaderInfo::IsNumberType( property.type ) ? "Float" : property.type ) );
            if ( "2D" == candidate.type && values.shader->HasAttribute( property, "Normal" ) && !Contains( candidate.lower, "normal" ) )
                candidate.lower += "normal";
            candidate.used = false;
            candidates.push_back( candidate );
        }
    }
    else
    {
        for ( TTexEnvMap::const_iterator t = values.textures.begin(); t != values.textures.end(); ++t )
        {
            SCandidate candidate = { (*t).first, KeyOf( (*t).first ), "2D", false };
            candidates.push_back( candidate );
        }
        for ( TColourMap::const_iterator c = values.colours.begin(); c != values.colours.end(); ++c )
        {
            SCandidate candidate = { (*c).first, KeyOf( (*c).first ), "Color", false };
            candidates.push_back( candidate );
        }
        for ( TFloatMap::const_iterator f = values.floats.begin(); f != values.floats.end(); ++f )
        {
            SCandidate candidate = { (*f).first, KeyOf( (*f).first ), "Float", false };
            candidates.push_back( candidate );
        }
    }

    // the slots: from the manifest rules, else by the names
    static const char* const slotNames[] = { "baseColorTexture", "baseColorFactor", "opacity", "normalTexture", "normalScale", "emissiveTexture", "emissiveFactor",
                                             "emissiveStrength", "metallicRoughnessTexture", "metallicFactor", "smoothnessFactor", "roughnessFactor", "occlusionTexture",
                                             "alphaCutoff", "overlay" };
    const UInt32 slotCount = sizeof( slotNames ) / sizeof( slotNames[ 0 ] );
    GUCEF::map< CORE::CString, CORE::CString > slots;
    const CORE::CDataNode* rules = m_project.GetSettings().FindChild( "shaderPropertyMaps" );
    const CORE::CDataNode* rule = GUCEF_NULL != rules ? rules->FindChild( values.shaderName ) : GUCEF_NULL;
    if ( GUCEF_NULL != rule )
    {
        CORE::CDataNode::TAttributeMap::const_iterator a = rule->AttributeBegin();
        while ( a != rule->AttributeEnd() )
        {
            const CORE::CString slot = (*a).second.AsString();
            for ( size_t c=0; c<candidates.size(); ++c )
                if ( candidates[ c ].name == (*a).first )
                    candidates[ c ].used = true;
            if ( "ignore" != slot )
                slots[ slot ] = (*a).first;
            ++a;
        }
        values.mapping->SetAttribute( "rule", "shaderPropertyMaps of the manifest" );
    }
    else
    {
        struct SPattern { const char* slot; const char* type; const char* pattern; bool exact; };
        static const SPattern patterns[] =
        {
            { "baseColorTexture", "2D", "maintex", true }, { "baseColorTexture", "2D", "basemap", true }, { "baseColorTexture", "2D", "basecolormap", true },
            { "baseColorTexture", "2D", "albedo", false }, { "baseColorTexture", "2D", "basecolor", false }, { "baseColorTexture", "2D", "diffuse", false },
            { "baseColorTexture", "2D", "maintex", false }, { "baseColorTexture", "2D", "texture", false }, { "baseColorTexture", "2D", "grid", false },
            { "normalTexture", "2D", "normal", false }, { "normalTexture", "2D", "bump", false },
            { "emissiveTexture", "2D", "emiss", false },
            { "metallicRoughnessTexture", "2D", "metal", false },
            { "occlusionTexture", "2D", "occlusion", false },
            { "overlay", "2D", "overlay", false },
            { "emissiveFactor", "Color", "emiss", false },
            { "baseColorFactor", "Color", "color", true }, { "baseColorFactor", "Color", "basecolor", true }, { "baseColorFactor", "Color", "albedo", false },
            { "baseColorFactor", "Color", "basecolor", false }, { "baseColorFactor", "Color", "maincolor", false }, { "baseColorFactor", "Color", "tint", false },
            { "baseColorFactor", "Color", "diffuse", false },
            { "opacity", "Color", "opacity", false }, { "opacity", "Float", "opacity", false },
            { "normalScale", "Float", "bumpscale", false }, { "normalScale", "Float", "normalscale", false }, { "normalScale", "Float", "normalstrength", false },
            { "normalScale", "Float", "normalamount", false }, { "normalScale", "Float", "normalintensity", false },
            { "emissiveStrength", "Float", "emissionintensity", false }, { "emissiveStrength", "Float", "emissionstrength", false }, { "emissiveStrength", "Float", "emissivepower", false },
            { "metallicFactor", "Float", "metal", false },
            { "smoothnessFactor", "Float", "smooth", false }, { "smoothnessFactor", "Float", "gloss", false },
            { "roughnessFactor", "Float", "rough", false },
            { "alphaCutoff", "Float", "cutoff", false }, { "alphaCutoff", "Float", "clipthreshold", false }
        };
        for ( size_t p=0; p<sizeof( patterns ) / sizeof( patterns[ 0 ] ); ++p )
        {
            if ( slots.find( patterns[ p ].slot ) != slots.end() )
                continue;
            for ( size_t c=0; c<candidates.size(); ++c )
            {
                SCandidate& candidate = candidates[ c ];
                if ( candidate.used || candidate.type != patterns[ p ].type )
                    continue;
                const bool match = patterns[ p ].exact ? candidate.lower == patterns[ p ].pattern : Contains( candidate.lower, patterns[ p ].pattern );
                if ( !match )
                    continue;
                if ( CORE::CString( "baseColorTexture" ) == patterns[ p ].slot && !patterns[ p ].exact && IsOtherMapName( candidate.lower ) )
                    continue;
                if ( CORE::CString( "baseColorFactor" ) == patterns[ p ].slot && Contains( candidate.lower, "emiss" ) )
                    continue;
                // a texture slot needs a texture on the material
                if ( "2D" == candidate.type && !HasTexture( values, candidate.name ) )
                    continue;
                slots[ patterns[ p ].slot ] = candidate.name;
                candidate.used = true;
                break;
            }
        }
    }

    // the material from the slots
    GUCEF::map< CORE::CString, CORE::CString >::const_iterator s;
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 0.5f;
    if ( ( s = slots.find( "baseColorFactor" ) ) != slots.end() )
    {
        Float32 colour[ 4 ];
        if ( GetColour( values, (*s).second, colour ) )
        {
            for ( UInt32 c=0; c<4; ++c )
                material.m_baseColorFactor[ c ] = colour[ c ];
            values.mapping->SetAttribute( "baseColorFactor", (*s).second );
        }
    }
    if ( ( s = slots.find( "baseColorTexture" ) ) != slots.end() )
        material.m_baseColorTexture = UseTexture( values, (*s).second, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "baseColorTexture" );
    if ( ( s = slots.find( "opacity" ) ) != slots.end() )
    {
        Float32 colour[ 4 ];
        if ( GetColour( values, (*s).second, colour ) )
            material.m_baseColorFactor[ 3 ] = ( colour[ 0 ] + colour[ 1 ] + colour[ 2 ] ) / 3.0f;
        else
            material.m_baseColorFactor[ 3 ] = GetFloat( values, (*s).second, 1.0f );
        values.mapping->SetAttribute( "opacity", (*s).second );
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    }
    if ( ( s = slots.find( "normalTexture" ) ) != slots.end() )
    {
        material.m_normalTexture = UseTexture( values, (*s).second, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture" );
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator scale = slots.find( "normalScale" );
        if ( scale != slots.end() )
            material.m_normalTexture.scale = GetFloat( values, (*scale).second, 1.0f );
    }
    // a switch of the emission ("_Enable_Emission" 0) keeps it off
    bool emissionOff = false;
    for ( TFloatMap::const_iterator f = values.floats.begin(); f != values.floats.end(); ++f )
    {
        const CORE::CString key = KeyOf( (*f).first );
        if ( ( Contains( key, "enableemission" ) || Contains( key, "emissionenable" ) || Contains( key, "useemission" ) ) && 0.0f == (*f).second )
            emissionOff = true;
    }
    if ( emissionOff && ( slots.find( "emissiveFactor" ) != slots.end() || slots.find( "emissiveTexture" ) != slots.end() ) )
        m_project.Info( values.subject, "the emission of " + values.shaderName + " is switched off by the material: it is not used" );
    if ( !emissionOff && ( ( s = slots.find( "emissiveFactor" ) ) != slots.end() || slots.find( "emissiveTexture" ) != slots.end() ) )
    {
        const CORE::CString colourProperty = s != slots.end() ? (*s).second : CORE::CString::Empty;
        const GUCEF::map< CORE::CString, CORE::CString >::const_iterator map = slots.find( "emissiveTexture" );
        if ( colourProperty.IsNULLOrEmpty() && map != slots.end() )
        {
            // a map without a colour emits at full strength
            material.m_emissiveFactor[ 0 ] = material.m_emissiveFactor[ 1 ] = material.m_emissiveFactor[ 2 ] = 1.0f;
            material.m_emissiveTexture = UseTexture( values, (*map).second, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "emissiveTexture" );
        }
        else
        {
            SetEmission( values, material, map != slots.end() ? (*map).second : CORE::CString( "-" ), colourProperty, false );
        }
        const GUCEF::map< CORE::CString, CORE::CString >::const_iterator strength = slots.find( "emissiveStrength" );
        if ( strength != slots.end() )
            material.m_emissiveStrength *= GetFloat( values, (*strength).second, 1.0f );
    }
    if ( ( s = slots.find( "metallicRoughnessTexture" ) ) != slots.end() )
    {
        material.m_metallicRoughnessTexture = UseMetallicGloss( values, (*s).second, (*s).second, 1.0f, true );
        material.m_metallicFactor = 1.0f;
        material.m_roughnessFactor = 1.0f;
        m_project.Approximate( values.subject, (*s).second + " is read with the layout of Unity's metallic map (R metallic, A smoothness)" );
    }
    else
    {
        if ( ( s = slots.find( "metallicFactor" ) ) != slots.end() )
        {
            material.m_metallicFactor = GetFloat( values, (*s).second, 0.0f );
            values.mapping->SetAttribute( "metallicFactor", (*s).second );
        }
        if ( ( s = slots.find( "roughnessFactor" ) ) != slots.end() )
        {
            material.m_roughnessFactor = GetFloat( values, (*s).second, 0.5f );
            values.mapping->SetAttribute( "roughnessFactor", (*s).second );
        }
        else
        if ( ( s = slots.find( "smoothnessFactor" ) ) != slots.end() )
        {
            material.m_roughnessFactor = 1.0f - GetFloat( values, (*s).second, 0.5f );
            values.mapping->SetAttribute( "roughnessFactor", "1 - " + (*s).second );
        }
    }
    if ( ( s = slots.find( "occlusionTexture" ) ) != slots.end() )
        material.m_occlusionTexture = UseTexture( values, (*s).second, ASSETCONVERTER::TEXTUREUSAGE_MASK, "occlusionTexture" );
    if ( ( s = slots.find( "overlay" ) ) != slots.end() )
    {
        values.mapping->SetAttribute( "overlay", (*s).second );
        m_project.Skip( values.subject, "the overlay layer " + (*s).second + " has no glTF slot: it is kept in the sidecar" );
    }

    // the blending: the shader, the keywords, the kind of built-in
    const bool alphaTest = ( GUCEF_NULL != values.shader && values.shader->alphaTested ) || values.keywords.find( "_ALPHATEST_ON" ) != values.keywords.end();
    const bool blend = ( GUCEF_NULL != values.shader && values.shader->transparent ) || values.keywords.find( "_ALPHABLEND_ON" ) != values.keywords.end() ||
                       values.keywords.find( "_ALPHAPREMULTIPLY_ON" ) != values.keywords.end();
    // the render state of URP targets of shader graphs and of URP-like shaders
    const bool surfaceTransparent = 1 == (Int32) GetFloat( values, "_Surface", 0.0f ) && ( GUCEF_NULL == values.shader || CUnityBuiltins::SHADERKIND_SHADERGRAPH == values.kind );
    const bool alphaClip = 1 == (Int32) GetFloat( values, "_AlphaClip", 0.0f ) && ( GUCEF_NULL == values.shader || CUnityBuiltins::SHADERKIND_SHADERGRAPH == values.kind );
    if ( values.floats.find( "_Cull" ) != values.floats.end() && ( GUCEF_NULL == values.shader || CUnityBuiltins::SHADERKIND_SHADERGRAPH == values.kind ) )
        material.m_doubleSided = 0 == (Int32) GetFloat( values, "_Cull", 2.0f );
    if ( blend || surfaceTransparent )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    }
    else
    if ( alphaTest || alphaClip )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        material.m_alphaCutoff = ( s = slots.find( "alphaCutoff" ) ) != slots.end() ? GetFloat( values, (*s).second, 0.5f ) : GetFloat( values, "_Cutoff", 0.5f );
    }
    if ( CUnityBuiltins::SHADERKIND_BUILTINPARTICLE == values.kind || CUnityBuiltins::SHADERKIND_BUILTINSPRITE == values.kind )
    {
        material.m_unlit = true;
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        m_project.Approximate( values.subject, "the built-in particle, sprite, UI or sky shader is written as an unlit, alpha blended material" );
    }

    // what the heuristic did, and what it left
    const CORE::CString lowerShader = values.shaderName.Lowercase();
    if ( Contains( lowerShader, "triplanar" ) )
        m_project.Approximate( values.subject, "the triplanar projection of " + values.shaderName + " is approximated with the UV coordinates of the mesh" );
    if ( Contains( lowerShader, "scroll" ) )
        m_project.Approximate( values.subject, "the UV scrolling of " + values.shaderName + " is not converted: the texture is static" );
    if ( GUCEF_NULL == rule )
        m_project.Approximate( values.subject, "the properties of " + values.shaderName + " are mapped by their names" );
    if ( GUCEF_NULL != values.shader )
    {
        CORE::CString::StringVector unmapped;
        for ( size_t c=0; c<candidates.size(); ++c )
            if ( !candidates[ c ].used )
                unmapped.push_back( candidates[ c ].name );
        if ( !unmapped.empty() )
        {
            CORE::CString list;
            for ( size_t u=0; u<unmapped.size(); ++u )
                list += ( 0 == u ? "" : ", " ) + unmapped[ u ];
            m_project.Info( values.subject, "properties of " + values.shaderName + " without a glTF slot, kept in the sidecar: " + list );
        }
    }
    for ( UInt32 i=0; i<slotCount; ++i )
    {
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator used = slots.find( slotNames[ i ] );
        if ( used != slots.end() && values.mapping->GetAttribute( slotNames[ i ] ) == GUCEF_NULL )
            values.mapping->SetAttribute( slotNames[ i ], (*used).second );
    }
}

/*-------------------------------------------------------------------------*/

CUnityMaterialReader::STerrainSurface::STerrainSurface( void )
    : heightBlend( false )
    , heightTransition( 0.1f )
    , shaderName()
    , templateFound( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityMaterialReader::ReadTerrainTemplate( const CUnityReference& materialTemplate, STerrainSurface& surface )
{GUCEF_TRACE;

    surface = STerrainSurface();
    if ( materialTemplate.IsNull() )
        return false;

    const CUnityBuiltins::SDefaultTerrainMaterial* known = CUnityBuiltins::FindDefaultTerrainMaterial( materialTemplate.guid );
    if ( GUCEF_NULL != known )
    {
        surface.heightBlend = known->heightBlend;
        surface.heightTransition = known->heightTransition;
        surface.shaderName = known->name;
        surface.templateFound = true;
        return true;
    }

    CORE::CString path;
    if ( !materialTemplate.IsBuiltin() && m_project.ResolveGuid( materialTemplate.guid, path ) )
    {
        const CUnityYamlFile* file = m_project.GetYaml( path );
        const CUnityYamlDocument* document = GUCEF_NULL;
        if ( GUCEF_NULL != file )
        {
            if ( 0 != materialTemplate.fileId )
                document = file->FindDocument( materialTemplate.fileId );
            if ( GUCEF_NULL == document || 21 != document->classId )
                document = file->FindFirstOfClass( 21 );
        }
        if ( GUCEF_NULL != document )
        {
            SValues values;
            ReadValues( document->body, values );
            surface.heightBlend = 0.0f != GetFloat( values, "_EnableHeightBlend", 0.0f );
            surface.heightTransition = GetFloat( values, "_HeightTransition", 0.1f );
            const CUnityReference shader = CUnityReference::Get( document->body, "m_Shader" );
            CORE::CString shaderName;
            if ( CUnityBuiltins::SHADERKIND_MISSING != CUnityBuiltins::ClassifyPipelineShader( shader.guid, shaderName ) )
                surface.shaderName = shaderName;
            else
                surface.shaderName = shader.ToString();
            surface.templateFound = true;
            m_project.AddDependency( path );
            m_project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, path, materialTemplate.guid, true );
            return true;
        }
    }

    m_project.Info( "the terrain", "the material template " + materialTemplate.ToString() + " of the terrain is not in the package: its layers are blended by weight" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityMaterialReader::MapTerrainLayer( const CORE::CDataNode& layer, bool isLegacySplat, const CORE::CString& vfsPath, const STerrainSurface& surface,
                                       CAssetMaterial& material, ASSETCONVERTER::CAssetTerrainLayer& terrainLayer )
{GUCEF_TRACE;

    material = CAssetMaterial();
    terrainLayer = ASSETCONVERTER::CAssetTerrainLayer();

    const CORE::CString stem = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
    SValues values;
    values.name = CUnityYamlReader::GetString( layer, "m_Name", stem );
    if ( values.name.IsNULLOrEmpty() )
        values.name = stem;
    values.subject = m_project.Describe( vfsPath ) + ", layer " + values.name;
    values.kind = CUnityBuiltins::SHADERKIND_MISSING;
    values.shaderName = "TerrainLayer";
    values.shader = GUCEF_NULL;
    material.m_name = values.name;
    terrainLayer.name = values.name;

    // the members of the two forms of a layer
    const CORE::CString diffuseKey = isLegacySplat ? "texture" : "m_DiffuseTexture";
    const CORE::CString normalKey = isLegacySplat ? "normalMap" : "m_NormalMapTexture";
    const CORE::CString maskKey = "m_MaskMapTexture";
    const CORE::CString sizeKey = isLegacySplat ? "tileSize" : "m_TileSize";
    const CORE::CString offsetKey = isLegacySplat ? "tileOffset" : "m_TileOffset";
    const CORE::CString smoothnessKey = isLegacySplat ? "smoothness" : "m_Smoothness";

    const CORE::CString textureKeys[ 3 ] = { diffuseKey, normalKey, maskKey };
    for ( UInt32 t=0; t<( isLegacySplat ? 2U : 3U ); ++t )
    {
        STexEnv env;
        env.texture = CUnityReference::Get( layer, textureKeys[ t ] );
        env.scale[ 0 ] = env.scale[ 1 ] = 1.0f;
        env.offset[ 0 ] = env.offset[ 1 ] = 0.0f;
        values.textures[ textureKeys[ t ] ] = env;
    }

    Float32 tileSize[ 2 ] = { 2.0f, 2.0f };
    Float32 tileOffset[ 2 ] = { 0.0f, 0.0f };
    CUnityYamlReader::GetComponents( layer, sizeKey, "xy", tileSize );
    CUnityYamlReader::GetComponents( layer, offsetKey, "xy", tileOffset );
    Float32 specularMetallic[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if ( isLegacySplat )
        CUnityYamlReader::GetComponents( layer, "specularMetallic", "xyzw", specularMetallic );
    const Float32 metallic = isLegacySplat ? specularMetallic[ 3 ] : CUnityYamlReader::GetFloat( layer, "m_Metallic", 0.0f );
    const Float32 smoothness = CUnityYamlReader::GetFloat( layer, smoothnessKey, 0.0f );
    const Float32 normalScale = isLegacySplat ? 1.0f : CUnityYamlReader::GetFloat( layer, "m_NormalScale", 1.0f );
    Float32 diffuseMin[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    Float32 diffuseMax[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    Float32 maskMin[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    Float32 maskMax[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    Float32 specular[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    if ( !isLegacySplat )
    {
        CUnityYamlReader::GetComponents( layer, "m_DiffuseRemapMin", "xyzw", diffuseMin );
        CUnityYamlReader::GetComponents( layer, "m_DiffuseRemapMax", "xyzw", diffuseMax );
        CUnityYamlReader::GetComponents( layer, "m_MaskMapRemapMin", "xyzw", maskMin );
        CUnityYamlReader::GetComponents( layer, "m_MaskMapRemapMax", "xyzw", maskMax );
        CUnityYamlReader::GetComponents( layer, "m_Specular", "rgba", specular );
    }
    else
    {
        for ( UInt32 c=0; c<3; ++c )
            specular[ c ] = specularMetallic[ c ];
    }

    // the source: the values of the layer, what the mapping does not use
    ASSETCONVERTER::CSourceMaterial& source = material.m_source;
    source.shaderName = values.shaderName;
    source.properties = CORE::CDataNode( "properties", GUCEF_DATATYPE_OBJECT );
    source.textures = CORE::CDataNode( "textures", GUCEF_DATATYPE_OBJECT );
    source.properties.SetAttribute( "shaderKind", "terrainLayer" );
    source.properties.SetAttribute( "legacySplatPrototype", isLegacySplat );
    CORE::CDataNode* floats = source.properties.AddChild( "floats", GUCEF_DATATYPE_OBJECT );
    floats->SetAttribute( "metallic", metallic );
    floats->SetAttribute( "smoothness", smoothness );
    floats->SetAttribute( "normalScale", normalScale );
    floats->SetAttribute( "diffuseRemapMaxW", diffuseMax[ 3 ] );
    CORE::CDataNode* specularNode = source.properties.AddChild( "specular", GUCEF_DATATYPE_OBJECT );
    specularNode->SetAttribute( "r", specular[ 0 ] );
    specularNode->SetAttribute( "g", specular[ 1 ] );
    specularNode->SetAttribute( "b", specular[ 2 ] );
    specularNode->SetAttribute( "a", specular[ 3 ] );
    values.mapping = source.properties.AddChild( "mapping", GUCEF_DATATYPE_OBJECT );
    values.mapping->SetAttribute( "colourSpaceOfTextures", "by slot" );

    // the colour: the diffuse map with the tint of the remap
    for ( UInt32 c=0; c<3; ++c )
        material.m_baseColorFactor[ c ] = diffuseMax[ c ] - diffuseMin[ c ];
    material.m_baseColorFactor[ 3 ] = 1.0f;
    CORE::CString diffusePath;
    const bool hasDiffuse = ResolveTexture( values, diffuseKey, diffusePath );
    if ( hasDiffuse )
    {
        CORE::CString::StringVector sources;
        sources.push_back( diffusePath );
        material.m_baseColorTexture.textureIndex = AddTexture( sources, CAssetTexture::TOperationVector(), ASSETCONVERTER::TEXTUREUSAGE_COLOUR,
                                                             ASSETCONVERTER::CVfsPaths::StemOf( diffusePath ), "baseColorTexture", values.subject );
        values.mapping->SetAttribute( "baseColorTexture", diffuseKey );
        source.textures.SetAttribute( diffuseKey, diffusePath );
    }
    else
    if ( HasTexture( values, diffuseKey ) )
    {
        m_project.Warn( values.subject, "the diffuse texture of the layer cannot be used: the layer is drawn in its tint" );
    }
    else
    {
        // a layer without diffuse texture is drawn grey
        for ( UInt32 c=0; c<3; ++c )
            material.m_baseColorFactor[ c ] *= 0.5f;
    }

    if ( HasTexture( values, normalKey ) )
    {
        material.m_normalTexture = UseTexture( values, normalKey, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "normalTexture" );
        if ( material.m_normalTexture.IsUsed() )
            material.m_normalTexture.scale = normalScale;
    }

    CORE::CString maskPath;
    const bool hasMask = !isLegacySplat && ResolveTexture( values, maskKey, maskPath );
    bool hasHeight = false;
    if ( hasMask )
    {
        CORE::CString::StringVector sources;
        sources.push_back( maskPath );
        const CORE::CString maskStem = ASSETCONVERTER::CVfsPaths::StemOf( maskPath );
        source.textures.SetAttribute( maskKey, maskPath );

        // R metallic, G occlusion, B height, A smoothness: the metallic goes to B, the smoothness to G as roughness
        {
            const Int32 packSources[ 4 ] = { -1, 0, 0, -1 };
            const UInt32 packChannels[ 4 ] = { 0, 3, 0, 0 };
            CAssetTexture::TOperationVector operations;
            operations.push_back( CTextureOperation::Pack( packSources, packChannels ) );
            if ( 1.0f != maskMax[ 0 ] - maskMin[ 0 ] || 0.0f != maskMin[ 0 ] )
                operations.push_back( CTextureOperation::ScaleBias( 0x4, maskMax[ 0 ] - maskMin[ 0 ], maskMin[ 0 ] ) );
            if ( 1.0f != maskMax[ 3 ] - maskMin[ 3 ] || 0.0f != maskMin[ 3 ] )
                operations.push_back( CTextureOperation::ScaleBias( 0x2, maskMax[ 3 ] - maskMin[ 3 ], maskMin[ 3 ] ) );
            operations.push_back( CTextureOperation::Invert( 0x2 ) );
            material.m_metallicRoughnessTexture.textureIndex = AddTexture( sources, operations, ASSETCONVERTER::TEXTUREUSAGE_MASK, maskStem + "_metallicRoughness",
                                                                         "metallicRoughnessTexture", values.subject );
            values.mapping->SetAttribute( "metallicRoughnessTexture", maskKey + " R metallic, A smoothness" );
        }
        material.m_metallicFactor = 1.0f;
        material.m_roughnessFactor = 1.0f;

        {
            const Int32 packSources[ 4 ] = { 0, -1, -1, -1 };
            const UInt32 packChannels[ 4 ] = { 1, 0, 0, 0 };
            CAssetTexture::TOperationVector operations;
            operations.push_back( CTextureOperation::Pack( packSources, packChannels ) );
            if ( 1.0f != maskMax[ 1 ] - maskMin[ 1 ] || 0.0f != maskMin[ 1 ] )
                operations.push_back( CTextureOperation::ScaleBias( 0x1, maskMax[ 1 ] - maskMin[ 1 ], maskMin[ 1 ] ) );
            material.m_occlusionTexture.textureIndex = AddTexture( sources, operations, ASSETCONVERTER::TEXTUREUSAGE_MASK, maskStem + "_occlusion",
                                                                 "occlusionTexture", values.subject );
            values.mapping->SetAttribute( "occlusionTexture", maskKey + " G" );
        }

        {
            const Int32 packSources[ 4 ] = { 0, -1, -1, -1 };
            const UInt32 packChannels[ 4 ] = { 2, 0, 0, 0 };
            CAssetTexture height;
            height.m_name = values.name + "_height";
            height.m_sources = sources;
            height.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
            height.m_wrapS = IMAGE::WRAPMODE_REPEAT;
            height.m_wrapT = IMAGE::WRAPMODE_REPEAT;
            height.m_operations.push_back( CTextureOperation::Pack( packSources, packChannels ) );
            if ( 1.0f != maskMax[ 2 ] - maskMin[ 2 ] || 0.0f != maskMin[ 2 ] )
                height.m_operations.push_back( CTextureOperation::ScaleBias( 0x1, maskMax[ 2 ] - maskMin[ 2 ], maskMin[ 2 ] ) );
            terrainLayer.height = height;
            hasHeight = true;
            values.mapping->SetAttribute( "height", maskKey + " B" );
        }
    }
    else
    {
        material.m_metallicFactor = metallic;
        if ( hasDiffuse && 0.0f != smoothness )
        {
            // the smoothness is that of the layer times the alpha of the diffuse map
            CORE::CString::StringVector sources;
            sources.push_back( diffusePath );
            const Int32 packSources[ 4 ] = { -1, 0, -1, -1 };
            const UInt32 packChannels[ 4 ] = { 0, 3, 0, 0 };
            CAssetTexture::TOperationVector operations;
            operations.push_back( CTextureOperation::Pack( packSources, packChannels ) );
            if ( 0.0f != metallic )
                operations.push_back( CTextureOperation::ScaleBias( 0x4, 0.0f, 1.0f ) );
            if ( 1.0f != smoothness )
                operations.push_back( CTextureOperation::ScaleBias( 0x2, smoothness, 0.0f ) );
            operations.push_back( CTextureOperation::Invert( 0x2 ) );
            material.m_metallicRoughnessTexture.textureIndex = AddTexture( sources, operations, ASSETCONVERTER::TEXTUREUSAGE_MASK,
                                                                         ASSETCONVERTER::CVfsPaths::StemOf( diffusePath ) + "_metallicRoughness", "metallicRoughnessTexture", values.subject );
            material.m_roughnessFactor = 1.0f;
            values.mapping->SetAttribute( "metallicRoughnessTexture", diffuseKey + " alpha times " + smoothnessKey );
            m_project.Info( values.subject, "the layer has no mask map: the roughness is read from the alpha channel of the diffuse map, which Unity uses as smoothness" );
        }
        else
        {
            material.m_roughnessFactor = 1.0f - smoothness;
            values.mapping->SetAttribute( "roughnessFactor", "1 - " + smoothnessKey );
        }
        values.mapping->SetAttribute( "metallicFactor", isLegacySplat ? "specularMetallic.w" : "m_Metallic" );
    }

    // the texturing of the terrain: repeat and offset in metres, the blend of the template
    terrainLayer.repeatLength[ 0 ] = tileSize[ 0 ];
    terrainLayer.repeatLength[ 1 ] = tileSize[ 1 ];
    terrainLayer.offset[ 0 ] = tileOffset[ 0 ];
    terrainLayer.offset[ 1 ] = tileOffset[ 1 ];
    terrainLayer.heightTransition = surface.heightTransition;
    terrainLayer.blendMode = surface.heightBlend && hasHeight ? ASSETCONVERTER::TERRAINBLEND_HEIGHTTRANSITION : ASSETCONVERTER::TERRAINBLEND_WEIGHT;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
