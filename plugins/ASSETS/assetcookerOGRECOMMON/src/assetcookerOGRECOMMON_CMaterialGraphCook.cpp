/*
 *  assetcookerOGRECOMMON: Cooks the material graph of a material into a .gupmatgraph file and the data the script of the material needs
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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#include "AssetConverterLib_CMaterialGraphTemplateBuilder.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H ? */

#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const ExtensionName = "GUCEF_material_graph";
static const char* const WindCollection = "gucef:wind";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphCook::STexture::STexture( void )
    : unitName()
    , cookedName()
    , isCube( false )
    , isArray( false )
    , wrapS( IMAGE::WRAPMODE_REPEAT )
    , wrapT( IMAGE::WRAPMODE_REPEAT )
    , filter()
    , anisotropy( 0 )
    , files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphCook::SCookedGraph::SCookedGraph( void )
    : resource()
    , graph()
    , hasVertexStage( false )
    , hasPixelStage( false )
    , shadingModel( "defaultLit" )
    , subsurfaceProfile()
    , blend( "opaque" )
    , isTwoSided( false )
    , opacityMaskClip( 0.5f )
    , textures()
    , vertexTextures()
    , parameters()
    , windDisableDistance( 0.0f )
    , isLodDithered( false )
    , isTemplate( false )
    , files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphCook::CMaterialGraphCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                        COutputNames& names                          ,
                                        ASSETCONVERTER::CTextureCooker& textures                     ,
                                        ASSETCONVERTER::CConversionReport& report ,
                                        const CORE::CString& sourceName            ,
                                        const CIMaterialGraphChecker& checker         )
    : m_scene( scene )
    , m_names( names )
    , m_textures( textures )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_checker( checker )
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_addFile( GUCEF_NULL )
    , m_context( GUCEF_NULL )
    , m_collections( scene.m_parameterCollections )
    , m_profiles( scene.m_subsurfaceProfiles )
    , m_written()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::SetParameterCollections( const GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection >& collections )
{GUCEF_TRACE;

    m_collections = collections;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::SetSubsurfaceProfiles( const GUCEF::vector< ASSETCONVERTER::CAssetSubsurfaceProfile >& profiles )
{GUCEF_TRACE;

    m_profiles = profiles;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::SetFileSink( TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_addFile = addFile;
    m_context = context;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::HasGraph( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    return GUCEF_NULL != material.m_extensions.FindChild( ExtensionName );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::HasValue( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& extensionName, const CORE::CString& member, Float32 neutral )
{GUCEF_TRACE;

    const CORE::CDataNode* extension = material.m_extensions.FindChild( extensionName );
    return GUCEF_NULL != extension && extension->GetAttributeValueOrChildValueByName( member ).AsFloat32( neutral ) != neutral;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::HasColour( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& extensionName, const CORE::CString& member, Float32 neutral )
{GUCEF_TRACE;

    const CORE::CDataNode* extension = material.m_extensions.FindChild( extensionName );
    CORE::CDataNode::TVariantVector values;
    if ( GUCEF_NULL == extension || !extension->GetValuesOfChildByName( member, values ) )
        return false;
    for ( size_t v=0; v<values.size(); ++v )
        if ( values[ v ].AsFloat32( neutral ) != neutral )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::HasMember( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& extensionName, const CORE::CString& member )
{GUCEF_TRACE;

    const CORE::CDataNode* extension = material.m_extensions.FindChild( extensionName );
    return GUCEF_NULL != extension && ( GUCEF_NULL != extension->FindChild( member ) || extension->GetAttributeValueOrChildValueByName( member ).IsInitialized() );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::LoadGraph( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString hash = extension.GetAttributeValueOrChildValueByName( "hash" ).AsString();
    for ( size_t g=0; g<scene.m_materialGraphs.size(); ++g )
    {
        if ( scene.m_materialGraphs[ g ].GetHash() == hash )
        {
            graph = scene.m_materialGraphs[ g ];
            return true;
        }
    }
    const CORE::CString path = extension.GetAttributeValueOrChildValueByName( "graph" ).AsString();
    if ( path.IsNULLOrEmpty() || path == hash )
    {
        problem = "the material graph " + hash + " is not in the asset and the extension names no file";
        return false;
    }
    CORE::CDataNode document;
    if ( !ASSETCONVERTER::CDataFileCodec::Load( path, document ) )
    {
        problem = "the material graph file " + path + " cannot be read";
        return false;
    }
    if ( !graph.Deserialize( document ) )
    {
        problem = "the file " + path + " is not a material graph";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::ReadFilter( const CORE::CString& materialName, const CORE::CDataNode& texture, STexture& entry )
{GUCEF_TRACE;

    const CORE::CString name = entry.unitName;
    CORE::CString filter = texture.GetAttributeValueOrChildValueByName( "filter" ).AsString();
    filter = filter.Lowercase();
    const Int32 anisotropy = texture.GetAttributeValueOrChildValueByName( "anisotropy" ).AsInt32( 0 );
    if ( "bilinear" == filter )
        filter = "linear";
    if ( !filter.IsNULLOrEmpty() && "point" != filter && "linear" != filter && "trilinear" != filter )
    {
        m_report.AddWarning( m_sourceName, materialName, "the filter " + filter + " of the texture " + name + " of the material graph is not point, linear, bilinear or trilinear: the filter of the unit is not set" );
        return;
    }
    if ( 0 != anisotropy )
    {
        if ( 2 != anisotropy && 4 != anisotropy && 8 != anisotropy && 16 != anisotropy )
        {
            m_report.AddWarning( m_sourceName, materialName, "the anisotropy " + CORE::Int32ToString( anisotropy ) + " of the texture " + name + " of the material graph is not 2, 4, 8 or 16: the anisotropy is left out" );
        }
        else
        if ( "point" == filter )
        {
            m_report.AddWarning( m_sourceName, materialName, "the texture " + name + " of the material graph has an anisotropy and a point filter: the anisotropy is left out" );
        }
        else
        {
            entry.filter = "anisotropic";
            entry.anisotropy = (UInt32) anisotropy;
            return;
        }
    }
    entry.filter = filter;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::CookTextures( const CORE::CString& materialName, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked )
{GUCEF_TRACE;

    const CORE::CDataNode* bindings = extension.FindChild( "textureBindings" );
    for ( CORE::CDataNode* texture = graph.textures.GetFirstChild(); GUCEF_NULL != texture; texture = texture->GetNext() )
    {
        const CORE::CString name = texture->GetAttributeValueOrChildValueByName( "name" ).AsString();
        if ( !cooked.hasPixelStage )
        {
            // only the vertex stage runs: the textures it samples are the only ones the pass needs
            bool isSampled = false;
            for ( size_t v=0; v<cooked.vertexTextures.size() && !isSampled; ++v )
                isSampled = cooked.vertexTextures[ v ] == name;
            if ( !isSampled )
                continue;
        }
        Int32 index = -1;
        for ( const CORE::CDataNode* b = GUCEF_NULL != bindings ? bindings->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != b && index < 0; b = b->GetNext() )
            if ( b->GetAttributeValueOrChildValueByName( "name" ).AsString() == name )
                index = b->GetAttributeValueOrChildValueByName( "texture" ).AsInt32( -1 );
        if ( index < 0 || (size_t) index >= m_scene.m_textures.size() )
        {
            m_report.AddApproximation( m_sourceName, materialName, "the texture " + name + " of the material graph is bound to no texture of the asset: it stays unbound" );
            continue;
        }
        const ASSETCONVERTER::CAssetTexture& source = m_scene.m_textures[ (size_t) index ];
        STexture entry;
        if ( !m_textures.Cook( source, entry.cookedName, m_report, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS ) )
        {
            m_report.AddApproximation( m_sourceName, materialName, "the texture " + name + " of the material graph cannot be cooked: it stays unbound" );
            continue;
        }
        entry.unitName = name;
        entry.isCube = source.IsCube();
        entry.isArray = !entry.isCube && "2dArray" == texture->GetAttributeValueOrChildValueByName( "kind" ).AsString();
        entry.wrapS = source.m_wrapS;
        entry.wrapT = source.m_wrapT;
        // the address of the graph texture is the sampler of the graph (fixed by the material): it wins over the address of the texture
        CORE::CString::StringVector address;
        texture->GetValuesOfChildByName( "address", address );
        if ( 2 == address.size() )
        {
            IMAGE::TWrapMode modes[ 2 ] = { entry.wrapS, entry.wrapT };
            for ( UInt32 a=0; a<2; ++a )
            {
                const CORE::CString& mode = address[ a ];
                if ( "wrap" == mode )
                    modes[ a ] = IMAGE::WRAPMODE_REPEAT;
                else
                if ( "clamp" == mode )
                    modes[ a ] = IMAGE::WRAPMODE_CLAMP;
                else
                if ( "mirror" == mode )
                    modes[ a ] = IMAGE::WRAPMODE_MIRROR;
                else
                    m_report.AddWarning( m_sourceName, materialName, "the address " + mode + " of the texture " + name + " of the material graph is not wrap, clamp or mirror: the address of the texture is used" );
            }
            entry.wrapS = modes[ 0 ];
            entry.wrapT = modes[ 1 ];
        }
        else
        if ( !address.empty() )
            m_report.AddWarning( m_sourceName, materialName, "the address of the texture " + name + " of the material graph does not have two modes: the address of the texture is used" );
        ReadFilter( materialName, *texture, entry );
        if ( entry.isCube )
            ASSETCONVERTER::CTextureCooker::GetCubeFaceNames( entry.cookedName, entry.files );
        else
            entry.files.push_back( entry.cookedName );
        texture->SetAttribute( "default", entry.cookedName );
        cooked.textures.push_back( entry );
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::ReadParameters( const CORE::CString& materialName, const CORE::CDataNode& extension, const ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked )
{GUCEF_TRACE;

    const CORE::CDataNode* parameters = extension.FindChild( "parameters" );
    if ( GUCEF_NULL == parameters )
        return;
    for ( const CORE::CDataNode* parameter = parameters->GetFirstChild(); GUCEF_NULL != parameter; parameter = parameter->GetNext() )
    {
        const CORE::CString name = parameter->GetName();
        const UInt32 width = graph.GetParameterWidth( name );
        CORE::CDataNode::TVariantVector values;
        parameters->GetValuesOfChildByName( name, values );
        if ( 0 == width )
        {
            m_report.AddApproximation( m_sourceName, materialName, "the value of the parameter " + name + " is left out: the material graph has no such parameter" );
            continue;
        }
        if ( values.size() != width )
        {
            m_report.AddApproximation( m_sourceName, materialName, "the value of the parameter " + name + " is left out: it has " + CORE::UInt32ToString( (UInt32) values.size() ) +
                                       " values and the parameter of the graph " + CORE::UInt32ToString( width ) );
            continue;
        }
        GUCEF::vector< Float32 >& stored = cooked.parameters[ name ];
        for ( size_t v=0; v<values.size(); ++v )
            stored.push_back( values[ v ].AsFloat32() );
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::CookCollections( const CORE::CString& materialName, ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked )
{GUCEF_TRACE;

    for ( CORE::CDataNode* entry = graph.collections.GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CORE::CString collection = entry->GetAttributeValueOrChildValueByName( "collection" ).AsString();
        if ( WindCollection == collection )
        {
            m_collectionNames[ collection ] = collection;
            continue;
        }
        const ASSETCONVERTER::CAssetParameterCollection* source = GUCEF_NULL;
        for ( size_t c=0; c<m_collections.size() && GUCEF_NULL == source; ++c )
            if ( m_collections[ c ].name == collection )
                source = &m_collections[ c ];
        if ( GUCEF_NULL == source )
        {
            m_report.AddInfo( m_sourceName, materialName, "the parameter collection " + collection + " of the material graph is not in the asset: the graph keeps the defaults of its entries" );
            m_collectionNames[ collection ] = collection;
            continue;
        }
        CORE::CDataNode document;
        CORE::CString resource;
        if ( !source->Serialize( document ) || !WriteDocument( collection, "gupmpc", document, CORE::CString::StringVector(), resource ) )
            continue;
        entry->SetAttribute( "collection", resource );
        m_collectionNames[ collection ] = resource;
        bool known = false;
        for ( size_t f=0; f<cooked.files.size() && !known; ++f )
            known = cooked.files[ f ] == resource;
        if ( !known )
            cooked.files.push_back( resource );
    }
}

/*-------------------------------------------------------------------------*/

/** The name of a subsurface profile resource without folder and without ".gupsss.<codec>" */
static CORE::CString
GetProfileStem( const CORE::CString& reference )
{GUCEF_TRACE;

    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( reference );
    const Int32 codecDot = name.HasChar( '.', false );
    if ( codecDot <= 0 )
        return name;
    const CORE::CString withoutCodec = name.SubstrFromRange( 0, (UInt32) codecDot );
    static const CORE::CString kind = ".gupsss";
    if ( withoutCodec.Length() > kind.Length() && withoutCodec.SubstrFromRange( withoutCodec.Length() - kind.Length(), withoutCodec.Length() ) == kind )
        return withoutCodec.SubstrFromRange( 0, withoutCodec.Length() - kind.Length() );
    return withoutCodec;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::CookSubsurfaceProfile( const CORE::CString& materialName, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked )
{GUCEF_TRACE;

    if ( "subsurfaceProfile" != graph.shadingModel )
        return true;

    const CORE::CString reference = graph.subsurfaceProfile;
    const CORE::CString stem = GetProfileStem( reference );
    MATERIAL::CSubsurfaceProfile profile;
    bool isFound = false;
    CORE::CString problem;

    // a profile of the scene, by its name or by the name of its resource
    for ( size_t p=0; p<m_profiles.size() && !isFound; ++p )
    {
        const CORE::CString& name = m_profiles[ p ].name;
        if ( !name.IsNULLOrEmpty() && ( name == reference || name == stem ) )
        {
            profile = m_profiles[ p ];
            isFound = true;
        }
    }

    // a file of the intermediate: the name as it stands, or next to the file of the graph
    if ( !isFound )
    {
        CORE::CString::StringVector candidates;
        candidates.push_back( reference );
        const CORE::CString graphPath = extension.GetAttributeValueOrChildValueByName( "graph" ).AsString();
        if ( !graphPath.IsNULLOrEmpty() && !ASSETCONVERTER::CVfsPaths::FolderOf( graphPath ).IsNULLOrEmpty() )
            candidates.push_back( ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::FolderOf( graphPath ), reference ) );
        for ( size_t c=0; c<candidates.size() && !isFound; ++c )
        {
            CORE::CDataNode document;
            if ( !ASSETCONVERTER::CDataFileCodec::Load( candidates[ c ], document ) )
                continue;
            // the codec gives the document as the root, or the root as the only child of an unnamed node
            const CORE::CDataNode* root = &document;
            if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
                root = root->GetFirstChild();
            if ( "gupsss" == root->GetAttributeValueOrChildValueByName( "format" ).AsString() && profile.Deserialize( *root ) )
                isFound = true;
            else
                problem = "the file " + candidates[ c ] + " is no subsurface profile (format gupsss)";
        }
    }
    if ( !isFound )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "it is not a profile of the asset and there is no file of that name in the intermediate";
        m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: the subsurface profile " + reference + " of the shading model subsurfaceProfile cannot be used: " + problem );
        return false;
    }
    if ( !profile.IsValid( problem ) )
    {
        m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: the subsurface profile " + reference + " is not valid: " + problem );
        return false;
    }
    const CORE::CString unsupported = profile.GetUnsupportedControls();
    if ( !unsupported.IsNULLOrEmpty() )
    {
        m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: the subsurface profile " + reference + " has the control " + unsupported +
                                   " that the runtime does not have (the runtime refuses such a profile): " + profile.GetUnsupportedControlReasons() );
        return false;
    }
    if ( "thin" != profile.transmissionMode && graph.outputs.end() == graph.outputs.find( "thickness" ) )
        m_report.AddInfo( m_sourceName, materialName, "the subsurface profile " + reference + " has the transmission mode regular and the graph has no output thickness: the surface has no transmission" );

    CORE::CDataNode document;
    CORE::CString resource;
    if ( !profile.Serialize( document ) || !WriteDocument( stem, "gupsss", document, CORE::CString::StringVector(), resource ) )
        return false;
    graph.subsurfaceProfile = resource;
    cooked.subsurfaceProfile = resource;
    bool known = false;
    for ( size_t f=0; f<cooked.files.size() && !known; ++f )
        known = cooked.files[ f ] == resource;
    if ( !known )
        cooked.files.push_back( resource );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphCook::GetWindDisableDistance( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CDataNode& extension ) const
{GUCEF_TRACE;

    Float32 distance = extension.GetAttributeValueOrChildValueByName( "windDisableDistance" ).AsFloat32( 0.0f );
    for ( size_t m=0; m<m_scene.m_materials.size(); ++m )
    {
        if ( m_scene.m_materials[ m ].m_name != material.m_name )
            continue;
        for ( size_t b=0; b<m_scene.m_instanceBatches.size(); ++b )
        {
            const ASSETCONVERTER::CAssetInstanceBatch& batch = m_scene.m_instanceBatches[ b ];
            if ( batch.windDisableDistance <= distance || batch.mesh < 0 || (size_t) batch.mesh >= m_scene.m_meshes.size() )
                continue;
            const ASSETCONVERTER::CAssetMesh& mesh = m_scene.m_meshes[ (size_t) batch.mesh ];
            for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
                if ( mesh.subMeshes[ s ].m_materialIndex == (Int32) m )
                    distance = batch.windDisableDistance;
        }
    }
    return distance;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::WriteDocument( const CORE::CString& stem, const CORE::CString& kindExtension, const CORE::CDataNode& document, const CORE::CString::StringVector& references, CORE::CString& resource )
{GUCEF_TRACE;

    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, stem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the " + kindExtension + " file is not written" );
        return false;
    }
    const CORE::CString key = kindExtension + ":" + ASSETCONVERTER::CCanonicalJson::Hash( document );
    GUCEF::map< CORE::CString, CORE::CString >::const_iterator known = m_written.find( key );
    if ( known != m_written.end() )
    {
        resource = (*known).second;
        return true;
    }
    const CORE::CString fileName = m_names.MakeFileName( stem, kindExtension + "." + m_codec, kindExtension );
    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !ASSETCONVERTER::CDataFileCodec::ToBuffer( document, fileName, bytes ) )
    {
        m_report.AddError( m_sourceName, fileName, "the file cannot be written with the codec \"" + m_codec + "\"" );
        return false;
    }
    if ( GUCEF_NULL == m_addFile || !m_addFile( m_context, fileName, bytes, references ) )
        return false;
    m_written[ key ] = fileName;
    resource = fileName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::IsTerrainLayer( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    const CORE::CDataNode* extension = material.m_extensions.FindChild( ExtensionName );
    return GUCEF_NULL != extension && extension->GetAttributeValueOrChildValueByName( "terrainLayer" ).AsBool( false );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::Cook( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, SCookedGraph& cooked, bool allowTemplate )
{GUCEF_TRACE;

    cooked = SCookedGraph();
    if ( IsTerrainLayer( material ) )
        return false;
    ASSETCONVERTER::CAssetMaterialGraph graph;
    const CORE::CDataNode* extension = material.m_extensions.FindChild( ExtensionName );
    if ( GUCEF_NULL != extension )
        return LoadOwnGraph( materialName, *extension, graph ) && CookGraph( materialName, material, *extension, graph, false, cooked );
    CORE::CDataNode made( ExtensionName, GUCEF_DATATYPE_OBJECT );
    if ( !allowTemplate || !BuildTemplate( materialName, material, graph, made ) || !CookGraph( materialName, material, made, graph, false, cooked ) )
        return false;
    cooked.isTemplate = true;
    m_graphMaterials.erase( materialName );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::LoadOwnGraph( const CORE::CString& materialName, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( LoadGraph( m_scene, extension, graph, problem ) && graph.Validate( problem ) )
        return true;
    m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: " + problem );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::BuildTemplate( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, ASSETCONVERTER::CAssetMaterialGraph& graph, CORE::CDataNode& extension )
{GUCEF_TRACE;

    if ( ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain || !m_checker.NeedsTemplate( material ) )
        return false;

    // what is left out, in this order, of a graph that the runtime does not draw: an extension, or one member of it
    static const char* const parts[][ 2 ] =
    {
        { "KHR_materials_clearcoat", "clearcoatNormalTexture" }, { "KHR_materials_volume", GUCEF_NULL }, { "KHR_materials_anisotropy", GUCEF_NULL },
        { "GUCEF_materials_shading", GUCEF_NULL }, { "KHR_materials_transmission", GUCEF_NULL }, { "GUCEF_materials_blend", GUCEF_NULL }
    };
    const size_t partCount = sizeof( parts ) / sizeof( parts[ 0 ] );
    ASSETCONVERTER::CAssetMaterial reduced( material );
    CORE::CString::StringVector dropped;
    ASSETCONVERTER::CMaterialGraphTemplateBuilder::TTextureBindingVector bindings;
    CORE::CString::StringVector remarks;
    for ( size_t part=0; ; ++part )
    {
        CORE::CString problem;
        remarks.clear();
        if ( ASSETCONVERTER::CMaterialGraphTemplateBuilder::Build( reduced, graph, bindings, remarks ) )
        {
            // light bends in a volume: the wall of a surface without a thickness lets it straight through
            const CORE::CDataNode* volume = reduced.m_extensions.FindChild( "KHR_materials_volume" );
            if ( GUCEF_NULL == volume || volume->GetAttributeValueOrChildValueByName( "thicknessFactor" ).AsFloat32( 0.0f ) <= 0.0f )
                graph.outputs.erase( "refraction" );
            if ( m_checker.CheckGraph( graph, problem ) && m_checker.CheckPixelStage( graph, problem ) )
                break;
        }
        else
        if ( !remarks.empty() )
            problem = remarks.back();
        CORE::CDataNode* holder = GUCEF_NULL;
        for ( ; part<partCount; ++part )
        {
            holder = reduced.m_extensions.FindChild( parts[ part ][ 0 ] );
            if ( GUCEF_NULL != holder && ( GUCEF_NULL == parts[ part ][ 1 ] || GUCEF_NULL != holder->FindChild( parts[ part ][ 1 ] ) ) )
                break;
        }
        if ( part >= partCount )
        {
            m_report.AddApproximation( m_sourceName, materialName, "the material graph of the values of the material is not applied: " + problem );
            return false;
        }
        if ( GUCEF_NULL == parts[ part ][ 1 ] )
            reduced.m_extensions.DelChild( parts[ part ][ 0 ] );
        else
            holder->DelChild( parts[ part ][ 1 ] );
        dropped.push_back( CORE::CString( parts[ part ][ 0 ] ) + ( GUCEF_NULL == parts[ part ][ 1 ] ? CORE::CString::Empty : CORE::CString( "/" ) + parts[ part ][ 1 ] ) + " is left out: " + problem );
        if ( !m_checker.NeedsTemplate( reduced ) )
            return false;
    }
    static const char* const carried[] =
    {
        "KHR_materials_clearcoat", "KHR_materials_anisotropy", "KHR_materials_sheen", "KHR_materials_specular", "KHR_materials_transmission", "KHR_materials_volume",
        "KHR_materials_ior", "KHR_materials_emissive_strength", "KHR_materials_unlit", "KHR_texture_transform", "GUCEF_materials_shading", "GUCEF_materials_blend",
        "GUCEF_materials_parallax", "GUCEF_materials_detail"
    };
    for ( const CORE::CDataNode* e = material.m_extensions.GetFirstChild(); GUCEF_NULL != e; e = e->GetNext() )
    {
        bool isCarried = e->GetName().IsNULLOrEmpty();
        for ( size_t c=0; c<sizeof( carried ) / sizeof( carried[ 0 ] ) && !isCarried; ++c )
            isCarried = e->GetName() == carried[ c ];
        if ( !isCarried )
            m_report.AddApproximation( m_sourceName, materialName, "the extension " + e->GetName() + " has no counterpart in the material graph of the values and is left out" );
    }
    for ( size_t d=0; d<dropped.size(); ++d )
        m_report.AddApproximation( m_sourceName, materialName, dropped[ d ] );
    for ( size_t r=0; r<remarks.size(); ++r )
        m_report.AddApproximation( m_sourceName, materialName, remarks[ r ] );

    CORE::CDataNode* list = extension.AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
    for ( size_t b=0; b<bindings.size(); ++b )
    {
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", bindings[ b ].name );
        entry->SetAttribute( "texture", bindings[ b ].textureIndex );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCook::AddTemplateFactors( const CORE::CString& materialName, Int32 material, const SCookedGraph& cooked, CMaterialFactors& factors )
{GUCEF_TRACE;

    typedef SFX::CLevelSequenceDefinition TDefinition;
    if ( !cooked.isTemplate )
        return;
    factors.Add( material, TDefinition::BaseColourFactor, 0, 4, materialName, "BaseColorFactor", 1.0f );
    if ( cooked.graph.outputs.end() != cooked.graph.outputs.find( "metallic" ) )
        factors.Add( material, TDefinition::MetallicFactor, 0, 1, materialName, "MetallicFactor", 1.0f );
    if ( cooked.graph.outputs.end() != cooked.graph.outputs.find( "roughness" ) )
        factors.Add( material, TDefinition::RoughnessFactor, 0, 1, materialName, "RoughnessFactor", 1.0f );
    // the graph has the strength of the emission as a parameter of its own
    if ( cooked.graph.GetParameterWidth( "EmissiveFactor" ) > 0 )
        factors.Add( material, TDefinition::EmissiveFactor, 0, 3, materialName, "EmissiveFactor", 1.0f );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::CookTerrainLayer( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, SCookedGraph& cooked )
{GUCEF_TRACE;

    cooked = SCookedGraph();
    ASSETCONVERTER::CAssetMaterialGraph graph;
    const CORE::CDataNode* extension = material.m_extensions.FindChild( ExtensionName );
    return GUCEF_NULL != extension && LoadOwnGraph( materialName, *extension, graph ) && CookGraph( materialName, material, *extension, graph, true, cooked );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::CookGraph( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, bool isTerrainLayer, SCookedGraph& cooked )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !graph.domain.IsNULLOrEmpty() && "surface" != graph.domain && ( isTerrainLayer || "decal" != graph.domain ) )
    {
        m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: its domain " + graph.domain + " is not a surface" );
        return false;
    }

    if ( !isTerrainLayer && !m_checker.CheckGraph( graph, problem ) )
    {
        m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: " + problem );
        return false;
    }

    // what the runtime draws of it
    bool hasVertexOutput = false;
    bool hasSurfaceOutput = false;
    for ( GUCEF::map< CORE::CString, Int32 >::const_iterator o = graph.outputs.begin(); o != graph.outputs.end(); ++o )
    {
        if ( ASSETCONVERTER::CAssetMaterialGraph::IsVertexOutput( (*o).first ) )
            hasVertexOutput = hasVertexOutput || "worldPositionOffset" == (*o).first || "positionOS" == (*o).first;
        else
            hasSurfaceOutput = true;
    }
    if ( isTerrainLayer )
    {
        // a terrain layer has rules of its own (outputs, inputs, shading model, blend)
        if ( !m_checker.CheckTerrainLayer( graph, problem ) )
        {
            m_report.AddApproximation( m_sourceName, materialName, "the material graph of the terrain layer is not applied, the layer keeps its pictures: " + problem );
            return false;
        }
        cooked.hasPixelStage = true;
        hasVertexOutput = false;
    }
    if ( hasVertexOutput )
    {
        if ( m_checker.CheckVertexStage( graph, problem ) )
            cooked.hasVertexStage = true;
        else
            m_report.AddApproximation( m_sourceName, materialName, "the vertex outputs of the material graph are not applied: " + problem );
    }
    if ( hasSurfaceOutput && !isTerrainLayer )
    {
        if ( m_checker.CheckPixelStage( graph, problem ) )
            cooked.hasPixelStage = true;
        else
            m_report.AddApproximation( m_sourceName, materialName, "the surface outputs of the material graph are not applied, the material keeps its plain PBR pass: " + problem );
    }
    if ( !cooked.hasVertexStage && !cooked.hasPixelStage )
        return false;

    if ( cooked.hasVertexStage )
        m_checker.GetVertexTextures( graph, cooked.vertexTextures );

    cooked.shadingModel = graph.shadingModel.IsNULLOrEmpty() ? CORE::CString( "defaultLit" ) : graph.shadingModel;
    cooked.blend = graph.blend.IsNULLOrEmpty() ? CORE::CString( "opaque" ) : graph.blend;
    cooked.isTwoSided = graph.twoSided;
    cooked.opacityMaskClip = graph.opacityMaskClip;
    if ( !isTerrainLayer )
    {
        cooked.windDisableDistance = GetWindDisableDistance( material, extension );
        cooked.isLodDithered = extension.GetAttributeValueOrChildValueByName( "ditheredLodTransition" ).AsBool( false );
    }

    if ( cooked.hasPixelStage && !isTerrainLayer && !CookSubsurfaceProfile( materialName, extension, graph, cooked ) )
    {
        cooked = SCookedGraph();
        return false;
    }

    CookTextures( materialName, extension, graph, cooked );
    CORE::CString::StringVector available;
    for ( size_t t=0; t<cooked.textures.size(); ++t )
        available.push_back( cooked.textures[ t ].unitName );
    if ( !m_checker.CheckTextures( graph, available, problem ) )
    {
        m_report.AddApproximation( m_sourceName, materialName, "the material graph is not applied: " + problem );
        cooked = SCookedGraph();
        return false;
    }
    if ( !isTerrainLayer )
        ReadParameters( materialName, extension, graph, cooked );
    CookCollections( materialName, graph, cooked );

    CORE::CString::StringVector references = cooked.files;
    for ( size_t t=0; t<cooked.textures.size(); ++t )
        references.insert( references.end(), cooked.textures[ t ].files.begin(), cooked.textures[ t ].files.end() );
    CORE::CDataNode document;
    if ( !graph.Serialize( document ) || !WriteDocument( materialName, "gupmatgraph", document, references, cooked.resource ) )
    {
        cooked = SCookedGraph();
        return false;
    }
    cooked.graph = graph;
    cooked.files.push_back( cooked.resource );
    if ( !isTerrainLayer )
        m_graphMaterials.insert( materialName );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CMaterialGraphCook::GetGraphMaterials( void ) const
{GUCEF_TRACE;

    return m_graphMaterials;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CMaterialGraphCook::GetCollectionNames( void ) const
{GUCEF_TRACE;

    return m_collectionNames;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
