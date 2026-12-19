/*
 *  assetcookerOGRE: Cooks the material graph of a material into a .gupmatgraph file and the data the script of the material needs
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CDATAOBJECTCOOK_H
#include "assetcookerOGRE_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "assetcookerOGRE_CMaterialGraphCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";
static const char* const ExtensionName = "GUCEF_material_graph";
static const char* const WindCollection = "gucef:wind";

typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler TCompiler;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphCook::STexture::STexture( void )
    : unitName()
    , cookedName()
    , isCube( false )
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
    , files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphCook::CMaterialGraphCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                        COutputNames& names                          ,
                                        CTextureCooker& textures                     ,
                                        ASSETCONVERTER::CConversionReport& report    )
    : m_scene( scene )
    , m_names( names )
    , m_textures( textures )
    , m_report( report )
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_addFile( GUCEF_NULL )
    , m_context( GUCEF_NULL )
    , m_collections( scene.parameterCollections )
    , m_profiles( scene.subsurfaceProfiles )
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

    return GUCEF_NULL != material.extensions.FindChild( ExtensionName );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::LoadGraph( const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CORE::CString hash = extension.GetAttributeValueOrChildValueByName( "hash" ).AsString();
    for ( size_t g=0; g<m_scene.materialGraphs.size(); ++g )
    {
        if ( m_scene.materialGraphs[ g ].GetHash() == hash )
        {
            graph = m_scene.materialGraphs[ g ];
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
        m_report.AddWarning( SourceName, materialName, "the filter " + filter + " of the texture " + name + " of the material graph is not point, linear, bilinear or trilinear: the filter of the unit is not set" );
        return;
    }
    if ( 0 != anisotropy )
    {
        if ( 2 != anisotropy && 4 != anisotropy && 8 != anisotropy && 16 != anisotropy )
        {
            m_report.AddWarning( SourceName, materialName, "the anisotropy " + CORE::Int32ToString( anisotropy ) + " of the texture " + name + " of the material graph is not 2, 4, 8 or 16: the anisotropy is left out" );
        }
        else
        if ( "point" == filter )
        {
            m_report.AddWarning( SourceName, materialName, "the texture " + name + " of the material graph has an anisotropy and a point filter: the anisotropy is left out" );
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
        if ( index < 0 || (size_t) index >= m_scene.textures.size() )
        {
            m_report.AddApproximation( SourceName, materialName, "the texture " + name + " of the material graph is bound to no texture of the asset: it stays unbound" );
            continue;
        }
        const ASSETCONVERTER::CAssetTexture& source = m_scene.textures[ (size_t) index ];
        STexture entry;
        if ( !m_textures.Cook( source, entry.cookedName, m_report ) )
        {
            m_report.AddApproximation( SourceName, materialName, "the texture " + name + " of the material graph cannot be cooked: it stays unbound" );
            continue;
        }
        entry.unitName = name;
        entry.isCube = source.IsCube();
        entry.wrapS = source.wrapS;
        entry.wrapT = source.wrapT;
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
                    m_report.AddWarning( SourceName, materialName, "the address " + mode + " of the texture " + name + " of the material graph is not wrap, clamp or mirror: the address of the texture is used" );
            }
            entry.wrapS = modes[ 0 ];
            entry.wrapT = modes[ 1 ];
        }
        else
        if ( !address.empty() )
            m_report.AddWarning( SourceName, materialName, "the address of the texture " + name + " of the material graph does not have two modes: the address of the texture is used" );
        ReadFilter( materialName, *texture, entry );
        if ( entry.isCube )
            CTextureCooker::GetCubeFaceNames( entry.cookedName, entry.files );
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
            m_report.AddApproximation( SourceName, materialName, "the value of the parameter " + name + " is left out: the material graph has no such parameter" );
            continue;
        }
        if ( values.size() != width )
        {
            m_report.AddApproximation( SourceName, materialName, "the value of the parameter " + name + " is left out: it has " + CORE::UInt32ToString( (UInt32) values.size() ) +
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
            continue;
        const ASSETCONVERTER::CAssetParameterCollection* source = GUCEF_NULL;
        for ( size_t c=0; c<m_collections.size() && GUCEF_NULL == source; ++c )
            if ( m_collections[ c ].name == collection )
                source = &m_collections[ c ];
        if ( GUCEF_NULL == source )
        {
            m_report.AddInfo( SourceName, materialName, "the parameter collection " + collection + " of the material graph is not in the asset: the graph keeps the defaults of its entries" );
            continue;
        }
        CORE::CDataNode document;
        CORE::CString resource;
        if ( !source->Serialize( document ) || !WriteDocument( collection, "gupmpc", document, CORE::CString::StringVector(), resource ) )
            continue;
        entry->SetAttribute( "collection", resource );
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
        m_report.AddApproximation( SourceName, materialName, "the material graph is not applied: the subsurface profile " + reference + " of the shading model subsurfaceProfile cannot be used: " + problem );
        return false;
    }
    if ( !profile.IsValid( problem ) )
    {
        m_report.AddApproximation( SourceName, materialName, "the material graph is not applied: the subsurface profile " + reference + " is not valid: " + problem );
        return false;
    }
    const CORE::CString unsupported = profile.GetUnsupportedControls();
    if ( !unsupported.IsNULLOrEmpty() )
    {
        m_report.AddApproximation( SourceName, materialName, "the material graph is not applied: the subsurface profile " + reference + " has the control " + unsupported +
                                   " that the runtime does not have (the runtime refuses such a profile): " + profile.GetUnsupportedControlReasons() );
        return false;
    }
    if ( "thin" != profile.transmissionMode && graph.outputs.end() == graph.outputs.find( "thickness" ) )
        m_report.AddInfo( SourceName, materialName, "the subsurface profile " + reference + " has the transmission mode regular and the graph has no output thickness: the surface has no transmission" );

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
    for ( size_t m=0; m<m_scene.materials.size(); ++m )
    {
        if ( m_scene.materials[ m ].name != material.name )
            continue;
        for ( size_t b=0; b<m_scene.instanceBatches.size(); ++b )
        {
            const ASSETCONVERTER::CAssetInstanceBatch& batch = m_scene.instanceBatches[ b ];
            if ( batch.windDisableDistance <= distance || batch.mesh < 0 || (size_t) batch.mesh >= m_scene.meshes.size() )
                continue;
            const ASSETCONVERTER::CAssetMesh& mesh = m_scene.meshes[ (size_t) batch.mesh ];
            for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
                if ( mesh.subMeshes[ s ].materialIndex == (Int32) m )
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
        m_report.AddError( SourceName, stem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the " + kindExtension + " file is not written" );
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
        m_report.AddError( SourceName, fileName, "the file cannot be written with the codec \"" + m_codec + "\"" );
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

    const CORE::CDataNode* extension = material.extensions.FindChild( ExtensionName );
    return GUCEF_NULL != extension && extension->GetAttributeValueOrChildValueByName( "terrainLayer" ).AsBool( false );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::Cook( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, SCookedGraph& cooked )
{GUCEF_TRACE;

    if ( IsTerrainLayer( material ) )
    {
        cooked = SCookedGraph();
        return false;
    }
    return CookGraph( materialName, material, false, cooked );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::CookTerrainLayer( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, SCookedGraph& cooked )
{GUCEF_TRACE;

    return CookGraph( materialName, material, true, cooked );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCook::CookGraph( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, bool isTerrainLayer, SCookedGraph& cooked )
{GUCEF_TRACE;

    cooked = SCookedGraph();
    const CORE::CDataNode* extension = material.extensions.FindChild( ExtensionName );
    if ( GUCEF_NULL == extension )
        return false;

    ASSETCONVERTER::CAssetMaterialGraph graph;
    CORE::CString problem;
    if ( !LoadGraph( *extension, graph, problem ) || !graph.Validate( problem ) )
    {
        m_report.AddApproximation( SourceName, materialName, "the material graph is not applied: " + problem );
        return false;
    }
    if ( !graph.domain.IsNULLOrEmpty() && "surface" != graph.domain )
    {
        m_report.AddApproximation( SourceName, materialName, "the material graph is not applied: its domain " + graph.domain + " is not a surface" );
        return false;
    }

    // what the runtime states compile
    bool hasVertexOutput = false;
    bool hasSurfaceOutput = false;
    for ( GUCEF::map< CORE::CString, Int32 >::const_iterator o = graph.outputs.begin(); o != graph.outputs.end(); ++o )
    {
        if ( ASSETCONVERTER::CAssetMaterialGraph::IsVertexOutput( (*o).first ) )
            hasVertexOutput = hasVertexOutput || "worldPositionOffset" == (*o).first || "positionOS" == (*o).first;
        else
            hasSurfaceOutput = true;
    }
    CORE::CString text;
    if ( isTerrainLayer )
    {
        // the pixel stage of a terrain layer: the compiler of the terrain surface checks its own rules (outputs, inputs, shading model, blend)
        UInt32 inputMask = 0;
        CORE::CString::StringSet needed;
        if ( !TCompiler::GetTerrainLayerNeeds( graph, inputMask, needed, problem ) )
        {
            m_report.AddApproximation( SourceName, materialName, "the material graph of the terrain layer is not applied, the layer keeps its pictures: " + problem );
            return false;
        }
        cooked.hasPixelStage = true;
        hasVertexOutput = false;
    }
    if ( hasVertexOutput )
    {
        if ( TCompiler::CompileToText( graph, MATERIAL::CMaterialGraph::STAGE_VERTEX, text, problem ) )
            cooked.hasVertexStage = true;
        else
            m_report.AddApproximation( SourceName, materialName, "the vertex outputs of the material graph are not applied: " + problem );
    }
    if ( hasSurfaceOutput && !isTerrainLayer )
    {
        if ( TCompiler::CompileToText( graph, MATERIAL::CMaterialGraph::STAGE_PIXEL, text, problem ) )
            cooked.hasPixelStage = true;
        else
            m_report.AddApproximation( SourceName, materialName, "the surface outputs of the material graph are not applied, the material keeps its plain PBR pass: " + problem );
    }
    if ( !cooked.hasVertexStage && !cooked.hasPixelStage )
        return false;

    if ( cooked.hasVertexStage )
    {
        const TCompiler::EVertexOutput outputs[ 2 ] = { TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, TCompiler::VERTEX_OUTPUT_POSITION_OS };
        for ( UInt32 o=0; o<2; ++o )
        {
            UInt32 mask = 0;
            CORE::CString::StringSet needed;
            if ( TCompiler::GetVertexStageNeeds( graph, outputs[ o ], mask, needed, problem ) )
                for ( CORE::CString::StringSet::const_iterator n = needed.begin(); n != needed.end(); ++n )
                    cooked.vertexTextures.push_back( *n );
        }
    }

    cooked.shadingModel = graph.shadingModel.IsNULLOrEmpty() ? CORE::CString( "defaultLit" ) : graph.shadingModel;
    cooked.blend = graph.blend.IsNULLOrEmpty() ? CORE::CString( "opaque" ) : graph.blend;
    cooked.isTwoSided = graph.twoSided;
    cooked.opacityMaskClip = graph.opacityMaskClip;
    if ( !isTerrainLayer )
    {
        cooked.windDisableDistance = GetWindDisableDistance( material, *extension );
        cooked.isLodDithered = extension->GetAttributeValueOrChildValueByName( "ditheredLodTransition" ).AsBool( false );
    }

    if ( cooked.hasPixelStage && !isTerrainLayer && !CookSubsurfaceProfile( materialName, *extension, graph, cooked ) )
    {
        cooked = SCookedGraph();
        return false;
    }

    CookTextures( materialName, *extension, graph, cooked );
    if ( !isTerrainLayer )
        ReadParameters( materialName, *extension, graph, cooked );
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
    cooked.files.push_back( cooked.resource );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
