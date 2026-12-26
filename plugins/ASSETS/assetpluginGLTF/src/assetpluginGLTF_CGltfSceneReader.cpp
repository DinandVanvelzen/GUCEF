/*
 *  assetpluginGLTF: reads a glTF or GLB file into a scene of the converter model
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
#include <math.h>

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */

#ifndef GUCEF_ASSETPLUGIN_GLTF_CGLTFURI_H
#include "assetpluginGLTF_CGltfUri.h"
#define GUCEF_ASSETPLUGIN_GLTF_CGLTFURI_H
#endif /* GUCEF_ASSETPLUGIN_GLTF_CGLTFURI_H ? */

#include "assetpluginGLTF_CGltfSceneReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GLTF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "gltf";

const CORE::CDataNode*
GetMember( const CORE::CDataNode* parent, const char* name )
{
    return GUCEF_NULL == parent ? GUCEF_NULL : parent->FindChild( name );
}

CORE::CVariant
GetValue( const CORE::CDataNode* parent, const char* name )
{
    if ( GUCEF_NULL == parent )
        return CORE::CVariant();
    return parent->GetAttributeValueOrChildValueByName( name );
}

/** The numbers of an array member of the JSON tree */
void
GetNumbers( const CORE::CDataNode* parent, const char* name, GUCEF::vector< Float32 >& numbers )
{
    numbers.clear();
    const CORE::CDataNode* array = GetMember( parent, name );
    if ( GUCEF_NULL == array )
        return;
    CORE::CDataNode::const_iterator i = array->ConstBegin();
    while ( i != array->ConstEnd() )
    {
        numbers.push_back( (*i)->GetValue().AsFloat32() );
        ++i;
    }
}

/** Whether the member 'name' is there as an attribute or as a child */
bool
HasMember( const CORE::CDataNode* parent, const char* name )
{
    return GUCEF_NULL != parent && ( parent->IsAttribute( name ) || GUCEF_NULL != parent->FindChild( name ) );
}

/** Copies the values of a stream into a vector of a narrower type; false when a value does not fit */
template< typename T >
bool
Narrow( const GUCEF::vector< UInt32 >& source, GUCEF::vector< T >& target )
{
    const UInt32 highest = ( 1 == sizeof( T ) ) ? 0xFFu : 0xFFFFu;
    target.resize( source.size() );
    for ( size_t i=0; i<source.size(); ++i )
    {
        if ( source[ i ] > highest )
        {
            target.clear();
            return false;
        }
        target[ i ] = (T) source[ i ];
    }
    return true;
}

/** Puts the members of the extras of an animation that are no facts of this converter, and the extras the writer kept, in the extras of the animation */
void
ReadAnimationExtras( const CORE::CDataNode* extras, CORE::CDataNode& animationExtras )
{
    if ( GUCEF_NULL == extras )
        return;

    // the members that are not the facts of this converter belong to the source of the file; those of this converter's own writer are in "clipExtras"
    static const char* const owned[] = { "frameRate", "firstFrame", "lastFrame", "loop", "sampled", "sourceTake", "namedWeights", "events", "syncMarkers", "clipExtras" };
    CORE::CDataNode foreign( *extras );
    for ( size_t o=0; o<sizeof( owned ) / sizeof( owned[ 0 ] ); ++o )
    {
        foreign.DelAttribute( owned[ o ] );
        foreign.DelChild( owned[ o ] );
    }

    const CORE::CDataNode* nested = GetMember( extras, "clipExtras" );
    if ( GUCEF_NULL != nested )
    {
        CORE::CDataNode::TAttributeMap::const_iterator a = nested->AttributeBegin();
        for ( ; a != nested->AttributeEnd(); ++a )
            animationExtras.SetAttribute( (*a).first, (*a).second );
        for ( CORE::CDataNode::const_iterator c = nested->ConstBegin(); c != nested->ConstEnd(); ++c )
            animationExtras.AddChild( *(*c) );
    }
    CORE::CDataNode::TAttributeMap::const_iterator f = foreign.AttributeBegin();
    for ( ; f != foreign.AttributeEnd(); ++f )
        if ( GUCEF_NULL == animationExtras.GetAttribute( (*f).first ) )
            animationExtras.SetAttribute( (*f).first, (*f).second );
    for ( CORE::CDataNode::const_iterator c = foreign.ConstBegin(); c != foreign.ConstEnd(); ++c )
        if ( GUCEF_NULL == animationExtras.FindChild( (*c)->GetName() ) )
            animationExtras.AddChild( *(*c) );
}

CORE::CString
GetExtensionOfMime( const CORE::CString& mime, const UInt8* bytes, size_t size )
{
    if ( mime == "image/png" ) return "png";
    if ( mime == "image/jpeg" || mime == "image/jpg" ) return "jpg";
    if ( mime == "image/webp" ) return "webp";
    if ( mime == "image/ktx2" ) return "ktx2";
    if ( mime == "image/vnd-ms.dds" ) return "dds";
    if ( mime == "image/gif" ) return "gif";
    if ( size >= 4 && 0x89 == bytes[ 0 ] && 'P' == bytes[ 1 ] && 'N' == bytes[ 2 ] && 'G' == bytes[ 3 ] ) return "png";
    if ( size >= 3 && 0xFF == bytes[ 0 ] && 0xD8 == bytes[ 1 ] ) return "jpg";
    return "bin";
}

IMAGE::TWrapMode
GetWrapMode( cgltf_int mode )
{
    switch ( mode )
    {
        case cgltf_wrap_mode_clamp_to_edge : return IMAGE::WRAPMODE_CLAMP;
        case cgltf_wrap_mode_mirrored_repeat : return IMAGE::WRAPMODE_MIRROR;
        default : return IMAGE::WRAPMODE_REPEAT;
    }
}

bool
IsSupportedRequiredExtension( const char* name )
{
    static const char* const supported[] =
    {
        "KHR_texture_transform", "KHR_materials_emissive_strength", "KHR_materials_unlit", "KHR_lights_punctual", "KHR_mesh_quantization",
        "KHR_materials_clearcoat", "KHR_materials_specular", "KHR_materials_ior", "KHR_materials_sheen", "KHR_materials_transmission",
        "KHR_materials_volume", "KHR_materials_pbrSpecularGlossiness", "MSFT_lod", "OMI_physics_shape", "OMI_physics_body", "KHR_physics_rigid_bodies"
    };
    for ( size_t i=0; i<sizeof( supported ) / sizeof( supported[ 0 ] ); ++i )
        if ( 0 == strcmp( supported[ i ], name ) )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGltfSceneReader::CGltfSceneReader( const CORE::CString& vfsPath                ,
                                    ASSETCONVERTER::CAssetPackContext& context  ,
                                    ASSETCONVERTER::CAssetScene& scene          ,
                                    ASSETCONVERTER::CConversionReport& report   )
    : m_vfsPath( vfsPath )
    , m_context( context )
    , m_scene( scene )
    , m_report( report )
    , m_document()
    , m_json()
    , m_elements()
    , m_hasJson( false )
    , m_textureUsageFixed()
    , m_embedded()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGltfSceneReader::~CGltfSceneReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CGltfSceneReader::GetElement( const CORE::CDataNode* parent, const char* name, size_t index )
{GUCEF_TRACE;

    return GUCEF_NULL != parent ? GetElementAt( parent->FindChild( name ), index ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CGltfSceneReader::GetElementAt( const CORE::CDataNode* array, size_t index )
{GUCEF_TRACE;

    if ( GUCEF_NULL == array )
        return GUCEF_NULL;
    TElementIndex::iterator found = m_elements.find( array );
    if ( found == m_elements.end() )
    {
        found = m_elements.insert( std::pair< const CORE::CDataNode* const, TNodePtrVector >( array, TNodePtrVector() ) ).first;
        TNodePtrVector& elements = (*found).second;
        for ( const CORE::CDataNode* child = array->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
            elements.push_back( child );
    }
    return index < (*found).second.size() ? (*found).second[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadFloats( const cgltf_accessor* accessor, UInt32 components, TFloatVector& values ) const
{GUCEF_TRACE;

    values.clear();
    if ( GUCEF_NULL == accessor || cgltf_num_components( accessor->type ) != components )
        return false;
    const size_t total = accessor->count * components;
    values.resize( total );
    if ( 0 == total )
        return true;
    return cgltf_accessor_unpack_floats( accessor, &values[ 0 ], total ) == total;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::Read( void )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !m_document.Load( m_vfsPath, problem ) || !m_document.LoadBuffers( problem ) )
    {
        m_report.AddError( SourceName, m_vfsPath, problem );
        return false;
    }
    if ( !m_document.Validate( problem ) )
    {
        m_report.AddError( SourceName, m_vfsPath, problem );
        return false;
    }
    m_elements.clear();
    m_hasJson = ASSETCONVERTER::CCanonicalJson::Parse( m_document.GetJson(), m_json );
    if ( !m_hasJson )
        m_report.AddWarning( SourceName, m_vfsPath, "the JSON of the file cannot be read as a data tree: the data of extensions and the extras of nodes are not kept" );

    ReadAsset();
    ReadTextures();
    ReadMaterials();
    ReadMeshes();
    ReadLights();
    ReadCameras();
    ReadNodes();
    ReadSkins();
    ReadAnimations();
    ReadCarriage();
    ReadLodGroups();
    ReadPhysicalMaterials();
    ReadColliders();
    ReadDependencies();

    m_report.AddInfo( SourceName, m_vfsPath, "read " + CORE::UInt32ToString( (UInt32) m_scene.m_nodes.size() ) + " nodes, " + CORE::UInt32ToString( (UInt32) m_scene.m_meshes.size() ) +
                      " meshes, " + CORE::UInt32ToString( (UInt32) m_scene.m_materials.size() ) + " materials, " + CORE::UInt32ToString( (UInt32) m_scene.m_animations.size() ) + " animations" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadAsset( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    if ( m_scene.m_provenance.sourceFormat.IsNULLOrEmpty() )
        m_scene.m_provenance.sourceFormat = cgltf_file_type_glb == data->file_type ? "glb" : "gltf";
    if ( GUCEF_NULL != data->asset.version )
        m_scene.m_provenance.sourceFormatVersion = data->asset.version;
    if ( GUCEF_NULL != data->asset.generator )
        m_scene.m_provenance.sourceEngine = data->asset.generator;
    m_scene.m_coordinateSystem = MATH::CCoordinateSystem::GucefDefault();
    m_scene.m_normalMapConvention = ASSETCONVERTER::NORMALMAPCONVENTION_OPENGL;

    // the facts of the source that the model has no place for go to the extras, and with them to the sidecar
    CORE::CDataNode* facts = m_scene.m_extras.AddChild( "gltf", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != data->asset.version )
        facts->SetAttribute( "version", CORE::CString( data->asset.version ) );
    if ( GUCEF_NULL != data->asset.generator )
        facts->SetAttribute( "generator", CORE::CString( data->asset.generator ) );
    if ( GUCEF_NULL != data->asset.copyright )
        facts->SetAttribute( "copyright", CORE::CString( data->asset.copyright ) );
    CORE::CDataNode::TVariantVector used;
    for ( cgltf_size i=0; i<data->extensions_used_count; ++i )
        used.push_back( CORE::CVariant( CORE::CString( data->extensions_used[ i ] ) ) );
    if ( !used.empty() )
        facts->SetValuesOfChildByName( "extensionsUsed", used );
    CORE::CDataNode::TVariantVector required;
    for ( cgltf_size i=0; i<data->extensions_required_count; ++i )
    {
        required.push_back( CORE::CVariant( CORE::CString( data->extensions_required[ i ] ) ) );
        if ( !IsSupportedRequiredExtension( data->extensions_required[ i ] ) )
            m_report.AddWarning( SourceName, m_vfsPath, CORE::CString( "the file requires the extension " ) + data->extensions_required[ i ] + ", which is not supported: what depends on it is skipped" );
    }
    if ( !required.empty() )
        facts->SetValuesOfChildByName( "extensionsRequired", required );
    if ( data->cameras_count > 0 )
        m_report.AddSkipped( SourceName, m_vfsPath, CORE::UInt32ToString( (UInt32) data->cameras_count ) + " camera(s) are not part of the model" );
    if ( data->scenes_count > 1 )
        m_report.AddApproximation( SourceName, m_vfsPath, "the file has " + CORE::UInt32ToString( (UInt32) data->scenes_count ) + " scenes: their root nodes are all roots of the scene" );

    // the extras of the scene of the file are the extras of the scene
    const CORE::CDataNode* scene = GetElement( &m_json, "scenes", 0 );
    const CORE::CDataNode* sceneExtras = GetMember( scene, "extras" );
    if ( m_hasJson && GUCEF_NULL != sceneExtras )
    {
        CORE::CDataNode::TAttributeMap::const_iterator a = sceneExtras->AttributeBegin();
        while ( a != sceneExtras->AttributeEnd() )
        {
            m_scene.m_extras.SetAttribute( (*a).first, (*a).second );
            ++a;
        }
        CORE::CDataNode::const_iterator c = sceneExtras->ConstBegin();
        while ( c != sceneExtras->ConstEnd() )
        {
            // the hidden face sets are part of the model (read with the meshes), not extras
            if ( ASSETCONVERTER::CAssetHiddenFaceSet::SceneExtrasKey == (*c)->GetName() )
            {
                ++c;
                continue;
            }
            m_scene.m_extras.DelChild( (*c)->GetName() );
            m_scene.m_extras.AddChild( *(*c) );
            ++c;
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGltfSceneReader::ExtractEmbeddedImage( const cgltf_image& image, UInt32 index )
{GUCEF_TRACE;

    const UInt8* bytes = GUCEF_NULL;
    size_t size = 0;
    GUCEF::vector< UInt8 > decoded;
    CORE::CString mime = GUCEF_NULL != image.mime_type ? CORE::CString( image.mime_type ) : CORE::CString::Empty;

    if ( GUCEF_NULL != image.buffer_view )
    {
        bytes = reinterpret_cast< const UInt8* >( cgltf_buffer_view_data( image.buffer_view ) );
        size = image.buffer_view->size;
    }
    else
    if ( GUCEF_NULL != image.uri )
    {
        const char* text = image.uri;
        const char* comma = strchr( text, ',' );
        if ( GUCEF_NULL == comma || 0 != strncmp( text, "data:", 5 ) )
            return CORE::CString::Empty;
        const CORE::CString header( text, (UInt32) ( comma - text ) );
        if ( mime.IsNULLOrEmpty() )
        {
            const char* semicolon = strchr( text, ';' );
            const char* end = GUCEF_NULL != semicolon && semicolon < comma ? semicolon : comma;
            mime = CORE::CString( text + 5, (UInt32) ( end - ( text + 5 ) ) );
        }
        if ( header.HasSubstr( ";base64" ) < 0 )
            return CORE::CString::Empty;
        const char* base64 = comma + 1;
        const size_t length = strlen( base64 );
        size_t padding = 0;
        while ( padding < length && padding < 2 && '=' == base64[ length - 1 - padding ] )
            ++padding;
        const size_t decodedSize = ( length / 4 ) * 3 - padding;
        cgltf_options options;
        memset( &options, 0, sizeof( options ) );
        void* out = GUCEF_NULL;
        if ( cgltf_result_success != cgltf_load_buffer_base64( &options, decodedSize, base64, &out ) || GUCEF_NULL == out )
            return CORE::CString::Empty;
        decoded.assign( static_cast< UInt8* >( out ), static_cast< UInt8* >( out ) + decodedSize );
        free( out );
        bytes = decoded.empty() ? GUCEF_NULL : &decoded[ 0 ];
        size = decoded.size();
    }
    if ( GUCEF_NULL == bytes || 0 == size )
        return CORE::CString::Empty;

    const CORE::CString intermediate = m_context.GetManifest().GetIntermediatePath();
    if ( intermediate.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, m_vfsPath, "image " + CORE::UInt32ToString( index ) + " is inside the file and the manifest has no intermediate folder to extract it to" );
        return CORE::CString::Empty;
    }
    CORE::CString assetPath;
    if ( !m_context.ToAssetPath( m_vfsPath, assetPath ) )
        assetPath = ASSETCONVERTER::CVfsPaths::NameOf( m_vfsPath );
    const CORE::CString extension = GetExtensionOfMime( mime, bytes, size );
    const CORE::CString baseName = ( GUCEF_NULL != image.name && '\0' != image.name[ 0 ] ) ? ASSETCONVERTER::CVfsPaths::NameOf( CORE::CString( image.name ) ) : "image" + CORE::UInt32ToString( index );
    CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( intermediate, "embedded/" + ASSETCONVERTER::CVfsPaths::WithoutExtension( assetPath ) );
    path = ASSETCONVERTER::CVfsPaths::Join( path, CORE::UInt32ToString( index ) + "_" + baseName + "." + extension );

    CORE::CDynamicBuffer content( (const char*) bytes, (UInt32) size, false );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    // another import of the same file can be reading the picture: it is there as a whole or not at all, and an equal one stays
    CORE::CDynamicBuffer present;
    const bool isPresent = vfs.FileExists( path ) && vfs.LoadFile( present, path, "rb" ) && present == content;
    static MT::CTAtomic< UInt32 > serial( 0 );
    const CORE::CString partPath = path + "." + CORE::UInt32ToString( ++serial ) + ".part";
    if ( !isPresent && ( !vfs.StoreAsFile( partPath, content, 0, true ) || !vfs.MoveFile( partPath, path, true ) ) )
    {
        vfs.DeleteFile( partPath, true );
        m_report.AddWarning( SourceName, m_vfsPath, "image " + CORE::UInt32ToString( index ) + " cannot be extracted to " + path );
        return CORE::CString::Empty;
    }
    m_report.AddOutputFile( path, CORE::CString::StringVector() );
    m_embedded.insert( path );
    return path;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadTextures( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    const CORE::CString folder = m_document.GetFolder();
    for ( cgltf_size t=0; t<data->textures_count; ++t )
    {
        const cgltf_texture& source = data->textures[ t ];
        ASSETCONVERTER::CAssetTexture texture;
        const cgltf_image* image = source.image;
        if ( GUCEF_NULL == image && source.has_basisu )
            image = source.basisu_image;
        if ( GUCEF_NULL == image && source.has_webp )
            image = source.webp_image;

        if ( GUCEF_NULL != source.name )
            texture.m_name = source.name;
        else
        if ( GUCEF_NULL != image && GUCEF_NULL != image->name )
            texture.m_name = image->name;
        else
            texture.m_name = "texture" + CORE::UInt32ToString( (UInt32) t );

        // a cube texture has no image: the writer names its shape and the six face files in the extras
        const CORE::CDataNode* cubeExtras = GetMember( GetElement( &m_json, "textures", t ), "extras" );
        const CORE::CDataNode* cubeFaces = GetMember( cubeExtras, "faces" );
        ASSETCONVERTER::TTextureShape shape = ASSETCONVERTER::TEXTURESHAPE_2D;
        if ( GUCEF_NULL != cubeFaces && ASSETCONVERTER::FromString( GetValue( cubeExtras, "shape" ).AsString(), shape ) &&
             ASSETCONVERTER::TEXTURESHAPE_CUBE == shape )
        {
            texture.m_shape = shape;
            for ( CORE::CDataNode::const_iterator f = cubeFaces->ConstBegin(); f != cubeFaces->ConstEnd(); ++f )
                texture.m_faceFiles.push_back( CGltfUri::Resolve( folder, (*f)->GetValue().AsString() ) );
            if ( !texture.IsCube() )
            {
                texture.m_missing = true;
                m_report.AddSkipped( SourceName, texture.m_name, "the cube texture does not list its six faces" );
            }
        }
        else
        if ( GUCEF_NULL == image )
        {
            texture.m_missing = true;
            m_report.AddSkipped( SourceName, texture.m_name, "the texture has no image this converter reads" );
        }
        else
        if ( GUCEF_NULL != image->uri && !CGltfUri::IsDataUri( image->uri ) )
        {
            texture.m_sources.push_back( CGltfUri::Resolve( folder, image->uri ) );
        }
        else
        {
            const CORE::CString path = ExtractEmbeddedImage( *image, (UInt32) cgltf_image_index( data, image ) );
            if ( path.IsNULLOrEmpty() )
            {
                texture.m_missing = true;
                m_report.AddSkipped( SourceName, texture.m_name, "the image inside the file cannot be used" );
            }
            else
            {
                texture.m_sources.push_back( path );
            }
        }
        if ( GUCEF_NULL != source.sampler )
        {
            texture.m_wrapS = GetWrapMode( source.sampler->wrap_s );
            texture.m_wrapT = GetWrapMode( source.sampler->wrap_t );
        }

        // the usage the writer put in the extras; otherwise it follows from the slots that use the texture
        bool fixed = false;
        const CORE::CDataNode* extras = GetMember( GetElement( &m_json, "textures", t ), "extras" );
        if ( GUCEF_NULL != extras )
        {
            ASSETCONVERTER::TTextureUsage usage = ASSETCONVERTER::TEXTUREUSAGE_COLOUR;
            if ( ASSETCONVERTER::FromString( GetValue( extras, "usage" ).AsString(), usage ) )
            {
                texture.m_usage = usage;
                fixed = true;
            }
        }
        m_textureUsageFixed.push_back( fixed );
        m_scene.m_textures.push_back( texture );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadTextureReference( const cgltf_texture_view& view, ASSETCONVERTER::CAssetTextureReference& reference, ASSETCONVERTER::TTextureUsage usage )
{GUCEF_TRACE;

    if ( GUCEF_NULL == view.texture )
        return;
    const Int32 index = (Int32) cgltf_texture_index( m_document.GetData(), view.texture );
    reference.textureIndex = index;
    reference.texCoord = (UInt32) view.texcoord;
    reference.scale = view.scale;
    if ( view.has_transform )
    {
        reference.hasTransform = true;
        reference.offset[ 0 ] = view.transform.offset[ 0 ];
        reference.offset[ 1 ] = view.transform.offset[ 1 ];
        reference.tiling[ 0 ] = view.transform.scale[ 0 ];
        reference.tiling[ 1 ] = view.transform.scale[ 1 ];
        reference.rotation = view.transform.rotation;
        if ( view.transform.has_texcoord )
            reference.texCoord = (UInt32) view.transform.texcoord;
    }
    if ( (size_t) index < m_scene.m_textures.size() && !m_textureUsageFixed[ index ] )
    {
        m_scene.m_textures[ index ].m_usage = usage;
        m_textureUsageFixed[ index ] = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadTextureReference( const CORE::CDataNode* info, ASSETCONVERTER::CAssetTextureReference& reference, ASSETCONVERTER::TTextureUsage usage )
{GUCEF_TRACE;

    const Int32 index = GetValue( info, "index" ).AsInt32( -1, true );
    if ( index < 0 || (size_t) index >= m_scene.m_textures.size() )
        return;
    reference = ASSETCONVERTER::CAssetTextureReference( index, GetValue( info, "texCoord" ).AsUInt32( 0, true ) );
    reference.scale = GetValue( info, "scale" ).AsFloat32( 1.0f, true );
    const CORE::CDataNode* const transform = GetMember( GetMember( info, "extensions" ), "KHR_texture_transform" );
    if ( GUCEF_NULL != transform )
    {
        reference.hasTransform = true;
        CORE::CDataNode::TVariantVector offset, tiling;
        transform->GetValuesOfChildByName( "offset", offset );
        transform->GetValuesOfChildByName( "scale", tiling );
        for ( UInt32 c=0; c<2; ++c )
        {
            reference.offset[ c ] = c < offset.size() ? offset[ c ].AsFloat32( 0.0f, true ) : 0.0f;
            reference.tiling[ c ] = c < tiling.size() ? tiling[ c ].AsFloat32( 1.0f, true ) : 1.0f;
        }
        reference.rotation = GetValue( transform, "rotation" ).AsFloat32( 0.0f, true );
        reference.texCoord = GetValue( transform, "texCoord" ).AsUInt32( reference.texCoord, true );
    }
    if ( !m_textureUsageFixed[ (size_t) index ] )
    {
        m_scene.m_textures[ (size_t) index ].m_usage = usage;
        m_textureUsageFixed[ (size_t) index ] = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadMaterials( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    for ( cgltf_size m=0; m<data->materials_count; ++m )
    {
        const cgltf_material& source = data->materials[ m ];
        ASSETCONVERTER::CAssetMaterial material;
        material.m_name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : CORE::CString::Empty;

        if ( source.has_pbr_metallic_roughness )
        {
            const cgltf_pbr_metallic_roughness& pbr = source.pbr_metallic_roughness;
            for ( UInt32 c=0; c<4; ++c )
                material.m_baseColorFactor[ c ] = pbr.base_color_factor[ c ];
            material.m_metallicFactor = pbr.metallic_factor;
            material.m_roughnessFactor = pbr.roughness_factor;
            ReadTextureReference( pbr.base_color_texture, material.m_baseColorTexture, ASSETCONVERTER::TEXTUREUSAGE_COLOUR );
            ReadTextureReference( pbr.metallic_roughness_texture, material.m_metallicRoughnessTexture, ASSETCONVERTER::TEXTUREUSAGE_MASK );
        }
        else
        if ( source.has_pbr_specular_glossiness )
        {
            const cgltf_pbr_specular_glossiness& pbr = source.pbr_specular_glossiness;
            for ( UInt32 c=0; c<4; ++c )
                material.m_baseColorFactor[ c ] = pbr.diffuse_factor[ c ];
            material.m_metallicFactor = 0.0f;
            material.m_roughnessFactor = 1.0f - pbr.glossiness_factor;
            ReadTextureReference( pbr.diffuse_texture, material.m_baseColorTexture, ASSETCONVERTER::TEXTUREUSAGE_COLOUR );
            m_report.AddApproximation( SourceName, material.m_name, "specular-glossiness material: the diffuse colour is the base colour, the roughness is one minus the glossiness factor and the specular values and textures are not used" );
        }
        ReadTextureReference( source.normal_texture, material.m_normalTexture, ASSETCONVERTER::TEXTUREUSAGE_NORMAL );
        ReadTextureReference( source.occlusion_texture, material.m_occlusionTexture, ASSETCONVERTER::TEXTUREUSAGE_MASK );
        ReadTextureReference( source.emissive_texture, material.m_emissiveTexture, ASSETCONVERTER::TEXTUREUSAGE_COLOUR );
        for ( UInt32 c=0; c<3; ++c )
            material.m_emissiveFactor[ c ] = source.emissive_factor[ c ];
        if ( source.has_emissive_strength )
            material.m_emissiveStrength = source.emissive_strength.emissive_strength;
        switch ( source.alpha_mode )
        {
            case cgltf_alpha_mode_mask : material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK; break;
            case cgltf_alpha_mode_blend : material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND; break;
            default : material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_OPAQUE; break;
        }
        material.m_alphaCutoff = source.alpha_cutoff;
        material.m_doubleSided = 0 != source.double_sided;
        material.m_unlit = 0 != source.unlit;

        // the domain and the decal facts of a decal material, and the exposure weight of the emissive light
        const CORE::CDataNode* materialExtras = GetMember( GetElement( &m_json, "materials", m ), "extras" );
        if ( GUCEF_NULL != materialExtras )
        {
            if ( GetValue( materialExtras, "domain" ).AsString() == "decal" )
            {
                material.m_domain = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL;
                ASSETCONVERTER::CAssetMaterial::FindDecalBlend( GetValue( materialExtras, "decalBlend" ).AsString(), material.m_decalBlend );
                material.m_decalAffects = GetValue( materialExtras, "decalAffects" ).AsUInt32( material.m_decalAffects );
            }
            material.m_emissiveExposureWeight = GetValue( materialExtras, "emissiveExposureWeight" ).AsFloat32( material.m_emissiveExposureWeight );
        }

        // the data of the other extensions, as the file has it
        const CORE::CDataNode* extensions = GetMember( GetElement( &m_json, "materials", m ), "extensions" );
        if ( GUCEF_NULL != extensions )
        {
            ReadTextureReference( GetMember( GetMember( extensions, "GUCEF_materials_tangent_frame" ), "normalisedNormalTexture" ), material.m_normalisedNormalTexture, ASSETCONVERTER::TEXTUREUSAGE_NORMAL );
            const CORE::CDataNode* const masks = GetMember( GetMember( extensions, "GUCEF_materials_masks" ), "masks" );
            for ( const CORE::CDataNode* entry = GUCEF_NULL != masks ? masks->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext() )
            {
                ASSETCONVERTER::CAssetMaterialMask mask;
                mask.m_name = GetValue( entry, "name" ).AsString( CORE::CString::Empty, true );
                ReadTextureReference( GetMember( entry, "texture" ), mask.m_texture, ASSETCONVERTER::TEXTUREUSAGE_MASK );
                if ( !mask.m_name.IsNULLOrEmpty() )
                    material.m_masks.push_back( mask );
            }
            CORE::CDataNode::const_iterator e = extensions->ConstBegin();
            while ( e != extensions->ConstEnd() )
            {
                const CORE::CString& name = (*e)->GetName();
                if ( name != "KHR_materials_emissive_strength" && name != "KHR_materials_unlit" && name != "KHR_texture_transform" && name != "GUCEF_materials_tangent_frame" && name != "GUCEF_materials_masks" )
                {
                    CORE::CDataNode* copy = material.m_extensions.AddChild( *(*e) );
                    copy->SetName( name );
                }
                ++e;
            }
        }

        // the source material: what the file said
        material.m_source.shaderName = source.has_pbr_specular_glossiness && !source.has_pbr_metallic_roughness ? "glTF/specularGlossiness" : "glTF/metallicRoughness";
        CORE::CDataNode& properties = material.m_source.properties;
        properties.SetAttribute( "metallicFactor", material.m_metallicFactor );
        properties.SetAttribute( "roughnessFactor", material.m_roughnessFactor );
        properties.SetAttribute( "alphaMode", ASSETCONVERTER::ToString( material.m_alphaMode ) );
        properties.SetAttribute( "alphaCutoff", material.m_alphaCutoff );
        properties.SetAttribute( "doubleSided", material.m_doubleSided );
        properties.SetAttribute( "unlit", material.m_unlit );
        CORE::CDataNode::TVariantVector colour;
        for ( UInt32 c=0; c<4; ++c )
            colour.push_back( CORE::CVariant( material.m_baseColorFactor[ c ] ) );
        properties.SetValuesOfChildByName( "baseColorFactor", colour );
        CORE::CDataNode::TVariantVector emissive;
        for ( UInt32 c=0; c<3; ++c )
            emissive.push_back( CORE::CVariant( material.m_emissiveFactor[ c ] ) );
        properties.SetValuesOfChildByName( "emissiveFactor", emissive );
        struct SSlot { const char* name; const ASSETCONVERTER::CAssetTextureReference* reference; };
        const SSlot slots[] =
        {
            { "baseColorTexture", &material.m_baseColorTexture }, { "metallicRoughnessTexture", &material.m_metallicRoughnessTexture },
            { "normalTexture", &material.m_normalTexture }, { "occlusionTexture", &material.m_occlusionTexture }, { "emissiveTexture", &material.m_emissiveTexture }
        };
        for ( size_t s=0; s<sizeof( slots ) / sizeof( slots[ 0 ] ); ++s )
        {
            if ( !slots[ s ].reference->IsUsed() )
                continue;
            CORE::CDataNode* slot = material.m_source.textures.AddChild( slots[ s ].name, GUCEF_DATATYPE_OBJECT );
            slot->SetAttribute( "texture", slots[ s ].reference->textureIndex );
            slot->SetAttribute( "texCoord", slots[ s ].reference->texCoord );
        }
        m_scene.m_materials.push_back( material );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadMorphTargets( const cgltf_mesh& mesh, const cgltf_primitive& primitive, ASSETCONVERTER::CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const cgltf_accessor* positions = cgltf_find_accessor( &primitive, cgltf_attribute_type_position, 0 );
    const size_t vertexCount = GUCEF_NULL != positions ? positions->count : 0;
    for ( cgltf_size t=0; t<primitive.targets_count; ++t )
    {
        ASSETCONVERTER::CAssetMorphTarget target;
        if ( t < mesh.target_names_count && GUCEF_NULL != mesh.target_names[ t ] )
            target.name = mesh.target_names[ t ];
        if ( t < mesh.weights_count )
            target.defaultWeight = mesh.weights[ t ];

        const cgltf_morph_target& source = primitive.targets[ t ];
        for ( cgltf_size a=0; a<source.attributes_count; ++a )
        {
            const cgltf_attribute& attribute = source.attributes[ a ];
            TFloatVector values;
            if ( !ReadFloats( attribute.data, 3, values ) || values.size() != vertexCount * 3 )
                continue;
            if ( cgltf_attribute_type_position == attribute.type )
                target.positionDeltas.swap( values );
            else
            if ( cgltf_attribute_type_normal == attribute.type )
                target.normalDeltas.swap( values );
            else
            if ( cgltf_attribute_type_tangent == attribute.type )
                target.tangentDeltas.swap( values );
        }
        subMesh.m_morphTargets.push_back( target );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadPrimitive( const cgltf_mesh& mesh, UInt32 meshIndex, UInt32 primitiveIndex, ASSETCONVERTER::CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    const cgltf_primitive& primitive = mesh.primitives[ primitiveIndex ];
    const CORE::CString subject = ( GUCEF_NULL != mesh.name ? CORE::CString( mesh.name ) : "mesh" + CORE::UInt32ToString( meshIndex ) ) + "/" + CORE::UInt32ToString( primitiveIndex );

    if ( primitive.has_draco_mesh_compression )
    {
        m_report.AddSkipped( SourceName, subject, "the primitive is Draco compressed, which is not supported" );
        return false;
    }
    if ( cgltf_primitive_type_triangles != primitive.type && cgltf_primitive_type_triangle_strip != primitive.type && cgltf_primitive_type_triangle_fan != primitive.type )
    {
        m_report.AddSkipped( SourceName, subject, "the primitive is made of points or lines, not triangles" );
        return false;
    }

    const cgltf_accessor* positions = cgltf_find_accessor( &primitive, cgltf_attribute_type_position, 0 );
    if ( GUCEF_NULL == positions || GUCEF_NULL == positions->buffer_view || positions->buffer_view->has_meshopt_compression )
    {
        m_report.AddSkipped( SourceName, subject, "the primitive has no readable positions" );
        return false;
    }
    if ( !ReadFloats( positions, 3, subMesh.m_positions ) )
    {
        m_report.AddSkipped( SourceName, subject, "the positions cannot be read" );
        return false;
    }
    const size_t vertexCount = positions->count;

    TFloatVector values;
    if ( ReadFloats( cgltf_find_accessor( &primitive, cgltf_attribute_type_normal, 0 ), 3, values ) && values.size() == vertexCount * 3 )
        subMesh.m_normals.swap( values );
    if ( ReadFloats( cgltf_find_accessor( &primitive, cgltf_attribute_type_tangent, 0 ), 4, values ) && values.size() == vertexCount * 4 )
        subMesh.m_tangents.swap( values );
    for ( UInt32 uv=0; uv<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++uv )
        if ( ReadFloats( cgltf_find_accessor( &primitive, cgltf_attribute_type_texcoord, (cgltf_int) uv ), 2, values ) && values.size() == vertexCount * 2 )
            subMesh.m_uvSets[ uv ].swap( values );
    if ( GUCEF_NULL != cgltf_find_accessor( &primitive, cgltf_attribute_type_texcoord, (cgltf_int) ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) )
        m_report.AddApproximation( SourceName, subject, "more than 4 UV sets: the first 4 are kept" );

    // COLOR_0 multiplies the base colour; colours that are not for the base colour are the attribute _COLOR_0 of the GUCEF converter
    const cgltf_accessor* colours = cgltf_find_accessor( &primitive, cgltf_attribute_type_color, 0 );
    subMesh.m_coloursAreBaseColour = GUCEF_NULL != colours;
    for ( cgltf_size a=0; a<primitive.attributes_count && GUCEF_NULL == colours; ++a )
        if ( cgltf_attribute_type_custom == primitive.attributes[ a ].type && GUCEF_NULL != primitive.attributes[ a ].name && CORE::CString( "_COLOR_0" ) == primitive.attributes[ a ].name )
            colours = primitive.attributes[ a ].data;
    if ( GUCEF_NULL != colours )
    {
        const UInt32 components = (UInt32) cgltf_num_components( colours->type );
        if ( ReadFloats( colours, components, values ) && values.size() == vertexCount * components && ( 3 == components || 4 == components ) )
        {
            if ( 4 == components )
            {
                subMesh.m_colours.swap( values );
            }
            else
            {
                subMesh.m_colours.reserve( vertexCount * 4 );
                for ( size_t v=0; v<vertexCount; ++v )
                {
                    subMesh.m_colours.push_back( values[ v * 3 ] );
                    subMesh.m_colours.push_back( values[ v * 3 + 1 ] );
                    subMesh.m_colours.push_back( values[ v * 3 + 2 ] );
                    subMesh.m_colours.push_back( 1.0f );
                }
            }
        }
    }
    if ( GUCEF_NULL != cgltf_find_accessor( &primitive, cgltf_attribute_type_color, 1 ) )
        m_report.AddApproximation( SourceName, subject, "more than one colour set: the first is kept" );

    // the masks of the vertices (the attribute _MASK_0 of the GUCEF converter): RGBA data of the materials
    for ( cgltf_size a=0; a<primitive.attributes_count; ++a )
    {
        const cgltf_attribute& attribute = primitive.attributes[ a ];
        if ( cgltf_attribute_type_custom != attribute.type || GUCEF_NULL == attribute.name || CORE::CString( "_MASK_0" ) != attribute.name || GUCEF_NULL == attribute.data )
            continue;
        if ( 4 == cgltf_num_components( attribute.data->type ) && ReadFloats( attribute.data, 4, values ) && values.size() == vertexCount * 4 )
            subMesh.m_masks.swap( values );
        else
            m_report.AddWarning( SourceName, subject, "the attribute _MASK_0 is not four values per vertex: left out" );
    }

    // the joints and weights: every set of four, then trimmed to the influences that are used
    UInt32 sets = 0;
    while ( GUCEF_NULL != cgltf_find_accessor( &primitive, cgltf_attribute_type_joints, (cgltf_int) sets ) &&
            GUCEF_NULL != cgltf_find_accessor( &primitive, cgltf_attribute_type_weights, (cgltf_int) sets ) )
        ++sets;
    if ( sets > 0 )
    {
        const UInt32 slots = sets * 4;
        TUInt32Vector joints;
        TFloatVector weights;
        joints.resize( vertexCount * slots, 0 );
        weights.resize( vertexCount * slots, 0.0f );
        bool ok = true;
        for ( UInt32 s=0; s<sets && ok; ++s )
        {
            const cgltf_accessor* jointAccessor = cgltf_find_accessor( &primitive, cgltf_attribute_type_joints, (cgltf_int) s );
            TFloatVector setWeights;
            ok = jointAccessor->count == vertexCount && ReadFloats( cgltf_find_accessor( &primitive, cgltf_attribute_type_weights, (cgltf_int) s ), 4, setWeights ) && setWeights.size() == vertexCount * 4;
            for ( size_t v=0; v<vertexCount && ok; ++v )
            {
                cgltf_uint indices[ 4 ] = { 0, 0, 0, 0 };
                ok = 0 != cgltf_accessor_read_uint( jointAccessor, v, indices, 4 );
                for ( UInt32 j=0; j<4 && ok; ++j )
                {
                    joints[ v * slots + s * 4 + j ] = indices[ j ];
                    weights[ v * slots + s * 4 + j ] = setWeights[ v * 4 + j ];
                }
            }
        }
        if ( ok )
        {
            UInt32 used = 1;
            for ( size_t v=0; v<vertexCount; ++v )
                for ( UInt32 slot=used; slot<slots; ++slot )
                    if ( weights[ v * slots + slot ] > 0.0f )
                        used = slot + 1;
            const CORE::CDataNode* extras = GetMember( GetElement( GetElement( &m_json, "meshes", meshIndex ), "primitives", primitiveIndex ), "extras" );
            const Int32 written = GetValue( extras, "gucefInfluences" ).AsInt32( 0 );
            if ( written > 0 && (UInt32) written <= slots && (UInt32) written >= used )
                used = (UInt32) written;
            subMesh.m_influencesPerVertex = used;
            subMesh.m_joints.reserve( vertexCount * used );
            subMesh.m_weights.reserve( vertexCount * used );
            for ( size_t v=0; v<vertexCount; ++v )
            {
                for ( UInt32 slot=0; slot<used; ++slot )
                {
                    subMesh.m_joints.push_back( joints[ v * slots + slot ] );
                    subMesh.m_weights.push_back( weights[ v * slots + slot ] );
                }
            }
        }
        else
        {
            m_report.AddWarning( SourceName, subject, "the joints and weights cannot be read: the primitive is not skinned" );
        }
    }

    // the triangles
    TUInt32Vector raw;
    if ( GUCEF_NULL != primitive.indices )
    {
        raw.resize( primitive.indices->count );
        if ( !raw.empty() && cgltf_accessor_unpack_indices( primitive.indices, &raw[ 0 ], sizeof( UInt32 ), raw.size() ) != raw.size() )
        {
            m_report.AddSkipped( SourceName, subject, "the indices cannot be read" );
            return false;
        }
    }
    else
    {
        raw.resize( vertexCount );
        for ( size_t v=0; v<vertexCount; ++v )
            raw[ v ] = (UInt32) v;
    }
    if ( cgltf_primitive_type_triangles == primitive.type )
    {
        subMesh.m_indices.swap( raw );
    }
    else
    if ( cgltf_primitive_type_triangle_strip == primitive.type )
    {
        for ( size_t i=2; i<raw.size(); ++i )
        {
            const bool even = 0 == ( i % 2 );
            subMesh.m_indices.push_back( even ? raw[ i-2 ] : raw[ i-1 ] );
            subMesh.m_indices.push_back( even ? raw[ i-1 ] : raw[ i-2 ] );
            subMesh.m_indices.push_back( raw[ i ] );
        }
    }
    else
    {
        for ( size_t i=2; i<raw.size(); ++i )
        {
            subMesh.m_indices.push_back( raw[ 0 ] );
            subMesh.m_indices.push_back( raw[ i-1 ] );
            subMesh.m_indices.push_back( raw[ i ] );
        }
    }
    subMesh.m_materialIndex = GUCEF_NULL != primitive.material ? (Int32) cgltf_material_index( data, primitive.material ) : -1;
    ReadMorphTargets( mesh, primitive, subMesh );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadMeshes( void )
{GUCEF_TRACE;

    // the outfits whose faces of a body the primitives name (written by the GUCEF converter in the extras of the scene)
    const CORE::CDataNode* sets = GetMember( GetMember( GetElement( &m_json, "scenes", 0 ), "extras" ), ASSETCONVERTER::CAssetHiddenFaceSet::SceneExtrasKey.C_String() );
    if ( GUCEF_NULL != sets && !ASSETCONVERTER::CAssetHiddenFaceSet::DeserializeList( *sets, m_scene.m_hiddenFaceSets ) )
        m_report.AddWarning( SourceName, m_vfsPath, "a hidden face set of the extras cannot be read (or there are more than " + CORE::UInt32ToString( ASSETCONVERTER::CAssetHiddenFaceSet::MaxSets ) + "): left out" );

    const cgltf_data* data = m_document.GetData();
    for ( cgltf_size m=0; m<data->meshes_count; ++m )
    {
        const cgltf_mesh& source = data->meshes[ m ];
        ASSETCONVERTER::CAssetMesh mesh;
        mesh.name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : CORE::CString::Empty;
        for ( cgltf_size p=0; p<source.primitives_count; ++p )
        {
            ASSETCONVERTER::CAssetSubMesh subMesh;
            if ( !ReadPrimitive( source, (UInt32) m, (UInt32) p, subMesh ) )
                continue;
            const CORE::CDataNode* hiddenBy = GetMember( GetMember( GetElement( GetElement( &m_json, "meshes", m ), "primitives", p ), "extras" ), ASSETCONVERTER::CAssetHiddenFaceSet::SubMeshExtrasKey.C_String() );
            if ( GUCEF_NULL != hiddenBy )
                for ( const CORE::CDataNode* entry = hiddenBy->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
                {
                    const Int32 set = ASSETCONVERTER::CAssetHiddenFaceSet::Find( m_scene.m_hiddenFaceSets, entry->GetValue().AsString() );
                    if ( set >= 0 )
                        subMesh.m_hiddenBy |= ASSETCONVERTER::CAssetHiddenFaceSet::BitOf( (UInt32) set );
                    else
                        m_report.AddWarning( SourceName, mesh.name, "a primitive names the hidden face set " + entry->GetValue().AsString() + " that the scene does not have" );
                }
            mesh.subMeshes.push_back( subMesh );
        }
        // the facts of the lightmap uv set of the mesh
        const CORE::CDataNode* meshExtras = GetMember( GetElement( &m_json, "meshes", m ), "extras" );
        if ( GUCEF_NULL != meshExtras )
        {
            mesh.lightmapUvSet = GetValue( meshExtras, "gucefLightmapUvSet" ).AsInt32( -1 );
            mesh.lightmapResolution = GetValue( meshExtras, "gucefLightmapResolution" ).AsUInt32( 0 );
            mesh.lightmapUvGenerated = GetValue( meshExtras, "gucefLightmapUvGenerated" ).AsBool( false );
        }
        m_scene.m_meshes.push_back( mesh );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadLights( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    for ( cgltf_size l=0; l<data->lights_count; ++l )
    {
        const cgltf_light& source = data->lights[ l ];
        ASSETCONVERTER::CAssetLight light;
        light.name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : CORE::CString::Empty;
        switch ( source.type )
        {
            case cgltf_light_type_directional : light.type = ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL; break;
            case cgltf_light_type_spot : light.type = ASSETCONVERTER::LIGHTTYPE_SPOT; break;
            default : light.type = ASSETCONVERTER::LIGHTTYPE_POINT; break;
        }
        for ( UInt32 c=0; c<3; ++c )
            light.colour[ c ] = source.color[ c ];
        light.intensity = source.intensity;
        light.range = source.range;
        light.innerConeAngle = source.spot_inner_cone_angle;
        light.outerConeAngle = source.spot_outer_cone_angle;
        m_scene.m_lights.push_back( light );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadCameras( void )
{GUCEF_TRACE;

    // the aspect ratio that glTF leaves open for a perspective camera without one
    static const Float32 defaultAspectRatio = 1.777778f;

    const cgltf_data* data = m_document.GetData();
    for ( cgltf_size c=0; c<data->cameras_count; ++c )
    {
        const cgltf_camera& source = data->cameras[ c ];
        ASSETCONVERTER::CAssetCamera camera;
        camera.name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : CORE::CString::Empty;
        if ( cgltf_camera_type_orthographic == source.type )
        {
            const cgltf_camera_orthographic& ortho = source.data.orthographic;
            camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC;
            camera.orthoWidth = ortho.xmag * 2.0f;
            camera.aspectRatio = ortho.ymag > 0.0f ? ortho.xmag / ortho.ymag : defaultAspectRatio;
            camera.nearClip = ortho.znear;
            camera.farClip = ortho.zfar;
        }
        else
        {
            const cgltf_camera_perspective& perspective = source.data.perspective;
            camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE;
            camera.constrainAspectRatio = 0 != perspective.has_aspect_ratio;
            camera.aspectRatio = camera.constrainAspectRatio ? perspective.aspect_ratio : defaultAspectRatio;
            camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetHorizontalFovFromVertical( perspective.yfov, camera.aspectRatio );
            camera.nearClip = perspective.znear;
            camera.farClip = 0 != perspective.has_zfar ? perspective.zfar : 0.0f;
        }

        // the facts that this converter keeps next to the glTF camera, and the extras of the source
        const CORE::CDataNode* extras = GetMember( GetElement( &m_json, "cameras", c ), "extras" );
        if ( GUCEF_NULL != extras )
        {
            CORE::CDataNode copy( *extras );
            const Float32 exact = GetValue( &copy, "horizontalFov" ).AsFloat32( 0.0f );
            if ( ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE == camera.projection )
            {
                // the exact value is only taken while it still gives the vertical field of view of the glTF camera
                if ( exact > 0.0f && fabsf( exact - camera.horizontalFov ) <= 0.0001f * camera.horizontalFov )
                    camera.horizontalFov = exact;
            }
            else
            {
                if ( exact > 0.0f )
                    camera.horizontalFov = exact;
                camera.constrainAspectRatio = GetValue( &copy, "constrainAspectRatio" ).AsBool( false );
                if ( GetValue( &copy, "infiniteFar" ).AsBool( false ) )
                    camera.farClip = 0.0f;
            }
            camera.focalLength = GetValue( &copy, "focalLength" ).AsFloat32( 0.0f );
            camera.sensorWidth = GetValue( &copy, "sensorWidth" ).AsFloat32( 0.0f );
            camera.sensorHeight = GetValue( &copy, "sensorHeight" ).AsFloat32( 0.0f );
            camera.aperture = GetValue( &copy, "aperture" ).AsFloat32( 0.0f );
            camera.focusDistance = GetValue( &copy, "focusDistance" ).AsFloat32( 0.0f );
            copy.DelAttribute( "horizontalFov" );
            copy.DelAttribute( "infiniteFar" );
            copy.DelAttribute( "focalLength" );
            copy.DelAttribute( "sensorWidth" );
            copy.DelAttribute( "sensorHeight" );
            copy.DelAttribute( "aperture" );
            copy.DelAttribute( "focusDistance" );
            copy.DelAttribute( "constrainAspectRatio" );
            camera.extras = copy;
            camera.extras.SetName( "extras" );
        }
        m_scene.m_cameras.push_back( camera );
    }
}

/*-------------------------------------------------------------------------*/

const cgltf_accessor*
CGltfSceneReader::FindStream( const CORE::CDataNode& owner, const char* name, bool& isValid ) const
{GUCEF_TRACE;

    if ( !HasMember( &owner, name ) )
        return GUCEF_NULL;
    const cgltf_data* data = m_document.GetData();
    const Int32 index = GetValue( &owner, name ).AsInt32( -1 );
    if ( index < 0 || (cgltf_size) index >= data->accessors_count || 0 != data->accessors[ index ].normalized )
    {
        isValid = false;
        return GUCEF_NULL;
    }
    return &data->accessors[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadFloatStream( const CORE::CDataNode& owner, const char* name, TFloatVector& values ) const
{GUCEF_TRACE;

    values.clear();
    bool isValid = true;
    const cgltf_accessor* accessor = FindStream( owner, name, isValid );
    if ( GUCEF_NULL == accessor )
        return isValid;
    if ( cgltf_component_type_r_32f != accessor->component_type )
        return false;
    return ReadFloats( accessor, (UInt32) cgltf_num_components( accessor->type ), values );
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadIntegerStream( const CORE::CDataNode& owner, const char* name, TUInt32Vector& values ) const
{GUCEF_TRACE;

    values.clear();
    bool isValid = true;
    const cgltf_accessor* accessor = FindStream( owner, name, isValid );
    if ( GUCEF_NULL == accessor )
        return isValid;
    if ( cgltf_component_type_r_8u != accessor->component_type && cgltf_component_type_r_16u != accessor->component_type && cgltf_component_type_r_32u != accessor->component_type )
        return false;
    const cgltf_size components = cgltf_num_components( accessor->type );
    cgltf_uint element[ 16 ];
    if ( components > 16 )
        return false;
    values.resize( accessor->count * components );
    for ( cgltf_size i=0; i<accessor->count; ++i )
    {
        if ( 0 == cgltf_accessor_read_uint( accessor, i, element, components ) )
        {
            values.clear();
            return false;
        }
        for ( cgltf_size c=0; c<components; ++c )
            values[ i * components + c ] = (UInt32) element[ c ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadIntegerStream( const CORE::CDataNode& owner, const char* name, TUInt16Vector& values ) const
{GUCEF_TRACE;

    TUInt32Vector wide;
    if ( !ReadIntegerStream( owner, name, wide ) || !Narrow( wide, values ) )
    {
        values.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadIntegerStream( const CORE::CDataNode& owner, const char* name, TUInt8Vector& values ) const
{GUCEF_TRACE;

    TUInt32Vector wide;
    if ( !ReadIntegerStream( owner, name, wide ) || !Narrow( wide, values ) )
    {
        values.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadLightProbeField( const CORE::CDataNode& entry, ASSETCONVERTER::CAssetLightProbeField& field ) const
{GUCEF_TRACE;

    bool ok = ReadFloatStream( entry, "positions", field.positions );
    ok = ReadFloatStream( entry, "sh", field.sh ) && ok;
    TUInt32Vector cells;
    ok = ReadIntegerStream( entry, "tetrahedra", cells ) && ok;
    field.tetrahedra.clear();
    field.tetrahedra.reserve( cells.size() );
    for ( size_t c=0; c<cells.size(); ++c )
        field.tetrahedra.push_back( (Int32) cells[ c ] );
    ok = ReadFloatStream( entry, "tetraMatrices", field.tetraMatrices ) && ok;
    ok = ReadFloatStream( entry, "hullRays", field.hullRays ) && ok;
    ok = ReadFloatStream( entry, "sampleRadii", field.sampleRadii ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadCloth( const CORE::CDataNode& entry, ASSETCONVERTER::CAssetCloth& cloth ) const
{GUCEF_TRACE;

    bool ok = ReadFloatStream( entry, "simPositions", cloth.simPositions );
    ok = ReadFloatStream( entry, "simNormals", cloth.simNormals ) && ok;
    ok = ReadFloatStream( entry, "simPatternPositions", cloth.simPatternPositions ) && ok;
    ok = ReadIntegerStream( entry, "simTriangles", cloth.simTriangles ) && ok;
    ok = ReadIntegerStream( entry, "simPatternTriangles", cloth.simPatternTriangles ) && ok;
    ok = ReadIntegerStream( entry, "simPatternToSim", cloth.simPatternToSim ) && ok;
    ok = ReadIntegerStream( entry, "simJoints", cloth.simJoints ) && ok;
    ok = ReadFloatStream( entry, "simWeights", cloth.simWeights ) && ok;
    ok = ReadIntegerStream( entry, "tetherStarts", cloth.tetherStarts ) && ok;
    ok = ReadIntegerStream( entry, "tetherAnchors", cloth.tetherAnchors ) && ok;
    ok = ReadFloatStream( entry, "tetherLengths", cloth.tetherLengths ) && ok;
    ok = ReadIntegerStream( entry, "renderToSim", cloth.renderToSim ) && ok;
    ok = ReadIntegerStream( entry, "proxyTriangles", cloth.proxyTriangles ) && ok;
    ok = ReadFloatStream( entry, "proxyData", cloth.proxyData ) && ok;
    const CORE::CDataNode* maps = GetMember( &entry, "weightMaps" );
    if ( GUCEF_NULL != maps )
        for ( const CORE::CDataNode* map = maps->GetFirstChild(); GUCEF_NULL != map; map = map->GetNext() )
        {
            ASSETCONVERTER::CAssetClothWeightMap weightMap;
            ok = ReadFloatStream( *map, "values", weightMap.values ) && ok;
            cloth.weightMaps.push_back( weightMap );
        }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadGroom( const CORE::CDataNode& entry, ASSETCONVERTER::CAssetGroom& groom ) const
{GUCEF_TRACE;

    bool ok = true;
    const CORE::CDataNode* groups = GetMember( &entry, "groups" );
    if ( GUCEF_NULL != groups )
        for ( const CORE::CDataNode* source = groups->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
        {
            ASSETCONVERTER::CAssetGroomGroup group;
            ok = ReadIntegerStream( *source, "strandFirstPoint", group.strandFirstPoint ) && ok;
            ok = ReadIntegerStream( *source, "strandPointCount", group.strandPointCount ) && ok;
            ok = ReadFloatStream( *source, "rootUVs", group.rootUVs ) && ok;
            ok = ReadIntegerStream( *source, "guide", group.guide ) && ok;
            ok = ReadFloatStream( *source, "points", group.points ) && ok;
            ok = ReadFloatStream( *source, "widths", group.widths ) && ok;
            ok = ReadFloatStream( *source, "colours", group.colours ) && ok;
            ok = ReadIntegerStream( *source, "bindTriangles", group.bindTriangles ) && ok;
            ok = ReadFloatStream( *source, "bindBarycentrics", group.bindBarycentrics ) && ok;
            ok = ReadIntegerStream( *source, "bindJoints", group.bindJoints ) && ok;
            ok = ReadFloatStream( *source, "bindWeights", group.bindWeights ) && ok;
            groom.groups.push_back( group );
        }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadConditionalTable( const CORE::CDataNode& owner, const char* name, ASSETCONVERTER::CAssetRigLogic::SConditionalTable& table ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = GetMember( &owner, name );
    if ( GUCEF_NULL == node )
        return true;
    bool ok = ReadIntegerStream( *node, "inputs", table.inputs );
    ok = ReadIntegerStream( *node, "outputs", table.outputs ) && ok;
    ok = ReadFloatStream( *node, "from", table.from ) && ok;
    ok = ReadFloatStream( *node, "to", table.to ) && ok;
    ok = ReadFloatStream( *node, "slope", table.slope ) && ok;
    ok = ReadFloatStream( *node, "cut", table.cut ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneReader::ReadRigLogic( const CORE::CDataNode& entry, ASSETCONVERTER::CAssetRigLogic& rig ) const
{GUCEF_TRACE;

    bool ok = ReadFloatStream( entry, "neutralTranslations", rig.neutralTranslations );
    ok = ReadFloatStream( entry, "neutralRotations", rig.neutralRotations ) && ok;
    ok = ReadConditionalTable( entry, "guiToRaw", rig.guiToRaw ) && ok;
    ok = ReadConditionalTable( entry, "rawToAnimatedMaps", rig.rawToAnimatedMaps ) && ok;
    ok = ReadIntegerStream( entry, "psdRows", rig.psdRows ) && ok;
    ok = ReadIntegerStream( entry, "psdColumns", rig.psdColumns ) && ok;
    ok = ReadFloatStream( entry, "psdValues", rig.psdValues ) && ok;
    ok = ReadIntegerStream( entry, "blendShapeLods", rig.blendShapeLods ) && ok;
    ok = ReadIntegerStream( entry, "blendShapeInputs", rig.blendShapeInputs ) && ok;
    ok = ReadIntegerStream( entry, "blendShapeOutputs", rig.blendShapeOutputs ) && ok;
    ok = ReadIntegerStream( entry, "animatedMapLods", rig.animatedMapLods ) && ok;
    const CORE::CDataNode* groups = GetMember( &entry, "jointGroups" );
    if ( GUCEF_NULL != groups )
        for ( const CORE::CDataNode* source = groups->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
        {
            ASSETCONVERTER::CAssetRigLogic::SJointGroup group;
            ok = ReadIntegerStream( *source, "lods", group.lods ) && ok;
            ok = ReadIntegerStream( *source, "inputs", group.inputs ) && ok;
            ok = ReadIntegerStream( *source, "outputs", group.outputs ) && ok;
            ok = ReadFloatStream( *source, "values", group.values ) && ok;
            ok = ReadIntegerStream( *source, "joints", group.joints ) && ok;
            rig.jointGroups.push_back( group );
        }
    const CORE::CDataNode* solvers = GetMember( &entry, "rbfSolvers" );
    if ( GUCEF_NULL != solvers )
        for ( const CORE::CDataNode* source = solvers->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
        {
            ASSETCONVERTER::CAssetRigLogic::SRbfSolver solver;
            ok = ReadIntegerStream( *source, "rawControls", solver.rawControls ) && ok;
            ok = ReadIntegerStream( *source, "poses", solver.poses ) && ok;
            ok = ReadFloatStream( *source, "targetValues", solver.targetValues ) && ok;
            rig.rbfSolvers.push_back( solver );
        }
    const CORE::CDataNode* poses = GetMember( &entry, "rbfPoses" );
    if ( GUCEF_NULL != poses )
        for ( const CORE::CDataNode* source = poses->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
        {
            ASSETCONVERTER::CAssetRigLogic::SRbfPose pose;
            ok = ReadIntegerStream( *source, "inputControls", pose.inputControls ) && ok;
            ok = ReadIntegerStream( *source, "outputControls", pose.outputControls ) && ok;
            ok = ReadFloatStream( *source, "outputWeights", pose.outputWeights ) && ok;
            rig.rbfPoses.push_back( pose );
        }
    ok = ReadIntegerStream( entry, "jointRotationRepresentations", rig.jointRotationRepresentations ) && ok;
    ok = ReadFloatStream( entry, "rotationSigns", rig.rotationSigns ) && ok;
    ok = ReadFloatStream( entry, "quaternionSpace", rig.quaternionSpace ) && ok;
    rig.quaternionSpaceDeterminant = entry.GetAttributeValueOrChildValueByName( "quaternionSpaceDeterminant" ).AsFloat32( 1.0f );
    for ( int pass=0; pass<2; ++pass )
    {
        const CORE::CDataNode* setupList = GetMember( &entry, 0 == pass ? "twists" : "swings" );
        ASSETCONVERTER::CAssetRigLogic::SRotationSetup::TVector& setups = 0 == pass ? rig.twists : rig.swings;
        if ( GUCEF_NULL != setupList )
            for ( const CORE::CDataNode* source = setupList->GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
            {
                ASSETCONVERTER::CAssetRigLogic::SRotationSetup setup;
                setup.twistAxis = (UInt16) source->GetAttributeValueOrChildValueByName( "twistAxis" ).AsUInt32( 0 );
                ok = ReadFloatStream( *source, "blendWeights", setup.blendWeights ) && ok;
                ok = ReadIntegerStream( *source, "outputJoints", setup.outputJoints ) && ok;
                ok = ReadIntegerStream( *source, "inputControls", setup.inputControls ) && ok;
                setups.push_back( setup );
            }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadCarriage( void )
{GUCEF_TRACE;

    if ( !m_hasJson )
        return;
    const CORE::CDataNode* extensions = GetMember( &m_json, "extensions" );

    // the entries are the elements of the scene by position; an entry that cannot be read as a whole is left empty
    const CORE::CDataNode* cloths = GetMember( GetMember( extensions, "GUCEF_cloth" ), "cloths" );
    if ( GUCEF_NULL != cloths )
    {
        size_t index = 0;
        for ( const CORE::CDataNode* entry = cloths->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext(), ++index )
        {
            if ( m_scene.m_cloths.size() <= index )
                m_scene.m_cloths.resize( index + 1 );
            ASSETCONVERTER::CAssetCloth cloth;
            if ( ReadCloth( *entry, cloth ) )
                m_scene.m_cloths[ index ] = cloth;
            else
                m_report.AddSkipped( SourceName, "GUCEF_cloth " + CORE::UInt32ToString( (UInt32) index ), "an array of the cloth cannot be read: the arrays of the cloth are skipped" );
        }
    }

    const CORE::CDataNode* grooms = GetMember( GetMember( extensions, "GUCEF_groom" ), "grooms" );
    if ( GUCEF_NULL != grooms )
    {
        size_t index = 0;
        for ( const CORE::CDataNode* entry = grooms->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext(), ++index )
        {
            if ( m_scene.m_grooms.size() <= index )
                m_scene.m_grooms.resize( index + 1 );
            ASSETCONVERTER::CAssetGroom groom;
            if ( ReadGroom( *entry, groom ) )
                m_scene.m_grooms[ index ].groups = groom.groups;
            else
                m_report.AddSkipped( SourceName, "GUCEF_groom " + CORE::UInt32ToString( (UInt32) index ), "an array of the groom cannot be read: the arrays of the groom are skipped" );
        }
    }

    const CORE::CDataNode* rigLogics = GetMember( GetMember( extensions, "GUCEF_rig_logic" ), "rigLogics" );
    if ( GUCEF_NULL != rigLogics )
    {
        size_t index = 0;
        for ( const CORE::CDataNode* entry = rigLogics->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext(), ++index )
        {
            if ( m_scene.m_rigLogics.size() <= index )
                m_scene.m_rigLogics.resize( index + 1 );
            ASSETCONVERTER::CAssetRigLogic rig;
            if ( ReadRigLogic( *entry, rig ) )
                m_scene.m_rigLogics[ index ] = rig;
            else
                m_report.AddSkipped( SourceName, "GUCEF_rig_logic " + CORE::UInt32ToString( (UInt32) index ), "an array of the rig logic cannot be read: the arrays of the rig logic are skipped" );
        }
    }

    // the bindings and probe fields of baked lighting: the facts come from the sidecar, by position
    const CORE::CDataNode* baked = GetMember( extensions, "GUCEF_baked_lighting" );
    const CORE::CDataNode* bindings = GetMember( baked, "bindings" );
    if ( GUCEF_NULL != bindings )
    {
        size_t index = 0;
        for ( const CORE::CDataNode* entry = bindings->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext(), ++index )
        {
            if ( m_scene.m_bakedLighting.bindings.size() <= index )
                m_scene.m_bakedLighting.bindings.resize( index + 1 );
            ASSETCONVERTER::CAssetLightmapBinding& binding = m_scene.m_bakedLighting.bindings[ index ];
            binding.node = GetValue( entry, "node" ).AsInt32( -1 );
            binding.instanceBatch = GetValue( entry, "instanceBatch" ).AsInt32( -1 );
            TFloatVector biases;
            if ( ReadFloatStream( *entry, "instanceBiases", biases ) )
                binding.instanceBiases = biases;
            else
                m_report.AddSkipped( SourceName, "GUCEF_baked_lighting binding " + CORE::UInt32ToString( (UInt32) index ), "the instance biases of the binding cannot be read: they are skipped" );
        }
    }
    const CORE::CDataNode* probeFields = GetMember( baked, "probeFields" );
    if ( GUCEF_NULL != probeFields )
    {
        size_t index = 0;
        for ( const CORE::CDataNode* entry = probeFields->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext(), ++index )
        {
            if ( m_scene.m_bakedLighting.probeFields.size() <= index )
                m_scene.m_bakedLighting.probeFields.resize( index + 1 );
            ASSETCONVERTER::CAssetLightProbeField field;
            if ( ReadLightProbeField( *entry, field ) )
            {
                ASSETCONVERTER::CAssetLightProbeField& target = m_scene.m_bakedLighting.probeFields[ index ];
                target.positions = field.positions;
                target.sh = field.sh;
                target.tetrahedra = field.tetrahedra;
                target.tetraMatrices = field.tetraMatrices;
                target.hullRays = field.hullRays;
                target.sampleRadii = field.sampleRadii;
            }
            else
                m_report.AddSkipped( SourceName, "GUCEF_baked_lighting probe field " + CORE::UInt32ToString( (UInt32) index ), "an array of the light probe field cannot be read: the arrays of the field are skipped" );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadInstanceBatch( const CORE::CDataNode& extension, UInt32 node )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    const Int32 index = GetValue( &extension, "batch" ).AsInt32( -1 );
    if ( index < 0 )
    {
        m_report.AddSkipped( SourceName, m_scene.m_nodes[ node ].name, "the instance batch of the node has no index and is skipped" );
        return;
    }
    if ( m_scene.m_instanceBatches.size() <= (size_t) index )
        m_scene.m_instanceBatches.resize( (size_t) index + 1 );
    ASSETCONVERTER::CAssetInstanceBatch& batch = m_scene.m_instanceBatches[ index ];
    batch.node = node;
    batch.transforms.clear();
    if ( !extension.IsAttribute( "TRANSLATION" ) && GUCEF_NULL == extension.FindChild( "TRANSLATION" ) )
        return;     // a batch without instances

    const Int32 accessorIndices[ 3 ] = { GetValue( &extension, "TRANSLATION" ).AsInt32( -1 ), GetValue( &extension, "ROTATION" ).AsInt32( -1 ), GetValue( &extension, "SCALE" ).AsInt32( -1 ) };
    const UInt32 components[ 3 ] = { 3, 4, 3 };
    TFloatVector streams[ 3 ];
    for ( UInt32 s=0; s<3; ++s )
    {
        if ( accessorIndices[ s ] < 0 || (cgltf_size) accessorIndices[ s ] >= data->accessors_count ||
             !ReadFloats( &data->accessors[ accessorIndices[ s ] ], components[ s ], streams[ s ] ) )
        {
            m_report.AddSkipped( SourceName, m_scene.m_nodes[ node ].name, "the transforms of the instance batch cannot be read and are skipped" );
            return;
        }
    }
    const size_t count = streams[ 0 ].size() / 3;
    if ( streams[ 1 ].size() != count * 4 || streams[ 2 ].size() != count * 3 )
    {
        m_report.AddSkipped( SourceName, m_scene.m_nodes[ node ].name, "the translations, rotations and scales of the instance batch differ in number and are skipped" );
        return;
    }
    batch.transforms.reserve( count * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance );
    for ( size_t i=0; i<count; ++i )
    {
        batch.transforms.insert( batch.transforms.end(), &streams[ 0 ][ i * 3 ], &streams[ 0 ][ i * 3 ] + 3 );
        batch.transforms.insert( batch.transforms.end(), &streams[ 1 ][ i * 4 ], &streams[ 1 ][ i * 4 ] + 4 );
        batch.transforms.insert( batch.transforms.end(), &streams[ 2 ][ i * 3 ], &streams[ 2 ][ i * 3 ] + 3 );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadNodes( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    m_scene.m_nodes.assign( data->nodes_count, ASSETCONVERTER::CAssetNode() );
    for ( cgltf_size n=0; n<data->nodes_count; ++n )
    {
        const cgltf_node& source = data->nodes[ n ];
        ASSETCONVERTER::CAssetNode& node = m_scene.m_nodes[ n ];
        node.name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : CORE::CString::Empty;
        node.parent = GUCEF_NULL != source.parent ? (Int32) cgltf_node_index( data, source.parent ) : -1;
        for ( cgltf_size c=0; c<source.children_count; ++c )
            node.children.push_back( (UInt32) cgltf_node_index( data, source.children[ c ] ) );
        node.mesh = GUCEF_NULL != source.mesh ? (Int32) cgltf_mesh_index( data, source.mesh ) : -1;
        node.skin = GUCEF_NULL != source.skin ? (Int32) cgltf_skin_index( data, source.skin ) : -1;
        node.light = GUCEF_NULL != source.light ? (Int32) cgltf_light_index( data, source.light ) : -1;
        node.camera = GUCEF_NULL != source.camera ? (Int32) cgltf_camera_index( data, source.camera ) : -1;

        if ( source.has_matrix )
        {
            const MATH::TFloat32Matrix4D matrix = MATH::TFloat32Matrix4D::FromColumnMajor( source.matrix );
            MATH::TFloat32Transform3D transform;
            if ( MATH::TFloat32Transform3D::FromMatrix( matrix, transform ) )
                node.transform = transform;
            else
                m_report.AddApproximation( SourceName, node.name, "the matrix of the node has shear or no scale: the node gets no transform" );
        }
        else
        {
            if ( source.has_translation )
                node.transform.position = MATH::TFloat32Transform3D::TPositionVector( source.translation[ 0 ], source.translation[ 1 ], source.translation[ 2 ] );
            if ( source.has_rotation )
            {
                node.transform.rotation.x = source.rotation[ 0 ];
                node.transform.rotation.y = source.rotation[ 1 ];
                node.transform.rotation.z = source.rotation[ 2 ];
                node.transform.rotation.w = source.rotation[ 3 ];
            }
            if ( source.has_scale )
            {
                node.transform.scale.x = source.scale[ 0 ];
                node.transform.scale.y = source.scale[ 1 ];
                node.transform.scale.z = source.scale[ 2 ];
            }
        }
        if ( source.weights_count > 0 )
            node.morphWeights.assign( source.weights, source.weights + source.weights_count );

        // the extras of the node, without what this converter wrote for its own structure
        const CORE::CDataNode* extras = GetMember( GetElement( &m_json, "nodes", n ), "extras" );
        if ( GUCEF_NULL != extras )
        {
            CORE::CDataNode copy( *extras );
            node.prefabInstance = GetValue( &copy, "prefabInstance" ).AsString();
            node.particleSystem = GetValue( &copy, "gucefParticleSystem" ).AsInt32( -1 );
            node.terrain = GetValue( &copy, "gucefTerrain" ).AsInt32( -1 );
            copy.DelAttribute( "prefabInstance" );
            copy.DelAttribute( "gucefParticleSystem" );
            copy.DelAttribute( "gucefTerrain" );
            copy.DelAttribute( "gucefParent" );
            copy.DelAttribute( "gucefCollider" );
            copy.DelAttribute( "gucefLightmapBinding" );
            copy.DelChild( "gucefLodGroup" );
            copy.DelChild( "MSFT_screencoverage" );
            node.extras = copy;
            node.extras.SetName( "extras" );
        }

        // the transforms of an instance batch; its other facts are in the sidecar
        const CORE::CDataNode* batchExtension = GetMember( GetMember( GetElement( &m_json, "nodes", n ), "extensions" ), "GUCEF_instance_batch" );
        if ( GUCEF_NULL != batchExtension )
            ReadInstanceBatch( *batchExtension, (UInt32) n );

        // the decal of the node: the index into the "decals" list of the sidecar
        const CORE::CDataNode* decalExtension = GetMember( GetMember( GetElement( &m_json, "nodes", n ), "extensions" ), "GUCEF_decal" );
        if ( GUCEF_NULL != decalExtension )
            node.decal = GetValue( decalExtension, "decal" ).AsInt32( -1 );
    }

    // the roots: those of every scene, the default scene first
    GUCEF::set< UInt32 > seen;
    GUCEF::vector< const cgltf_scene* > scenes;
    if ( GUCEF_NULL != data->scene )
        scenes.push_back( data->scene );
    for ( cgltf_size s=0; s<data->scenes_count; ++s )
        if ( &data->scenes[ s ] != data->scene )
            scenes.push_back( &data->scenes[ s ] );
    for ( size_t s=0; s<scenes.size(); ++s )
    {
        for ( cgltf_size r=0; r<scenes[ s ]->nodes_count; ++r )
        {
            const UInt32 index = (UInt32) cgltf_node_index( data, scenes[ s ]->nodes[ r ] );
            if ( seen.insert( index ).second )
                m_scene.m_rootNodes.push_back( index );
        }
    }
    if ( scenes.empty() )
    {
        // no scene: the nodes without a parent
        for ( cgltf_size n=0; n<data->nodes_count; ++n )
            if ( m_scene.m_nodes[ n ].parent < 0 )
                m_scene.m_rootNodes.push_back( (UInt32) n );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadSkins( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    for ( cgltf_size s=0; s<data->skins_count; ++s )
    {
        const cgltf_skin& source = data->skins[ s ];
        ASSETCONVERTER::CAssetSkin skin;
        skin.name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : CORE::CString::Empty;
        for ( cgltf_size j=0; j<source.joints_count; ++j )
            skin.joints.push_back( (UInt32) cgltf_node_index( data, source.joints[ j ] ) );
        skin.skeletonRoot = GUCEF_NULL != source.skeleton ? (Int32) cgltf_node_index( data, source.skeleton ) : -1;

        TFloatVector matrices;
        if ( GUCEF_NULL != source.inverse_bind_matrices && ReadFloats( source.inverse_bind_matrices, 16, matrices ) && matrices.size() == source.joints_count * 16 )
        {
            for ( size_t j=0; j<source.joints_count; ++j )
                skin.inverseBindMatrices.push_back( MATH::TFloat32Matrix4D::FromColumnMajor( &matrices[ j * 16 ] ) );
        }
        else
        {
            // the identity for every joint, as glTF says
            for ( size_t j=0; j<source.joints_count; ++j )
                skin.inverseBindMatrices.push_back( MATH::TFloat32Matrix4D() );
        }
        m_scene.m_skins.push_back( skin );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadAnimations( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    for ( cgltf_size a=0; a<data->animations_count; ++a )
    {
        const cgltf_animation& source = data->animations[ a ];
        ASSETCONVERTER::CAssetAnimation animation;
        animation.name = GUCEF_NULL != source.name ? CORE::CString( source.name ) : "animation" + CORE::UInt32ToString( (UInt32) a );

        for ( cgltf_size c=0; c<source.channels_count; ++c )
        {
            const cgltf_animation_channel& channel = source.channels[ c ];
            if ( GUCEF_NULL == channel.target_node || GUCEF_NULL == channel.sampler )
            {
                m_report.AddSkipped( SourceName, animation.name, "a channel without a node is skipped (it targets a property by pointer)" );
                continue;
            }
            ASSETCONVERTER::CAssetAnimationChannel result;
            result.targetNode = (UInt32) cgltf_node_index( data, channel.target_node );
            switch ( channel.target_path )
            {
                case cgltf_animation_path_type_translation : result.path = ASSETCONVERTER::ANIMATIONPATH_TRANSLATION; break;
                case cgltf_animation_path_type_rotation : result.path = ASSETCONVERTER::ANIMATIONPATH_ROTATION; break;
                case cgltf_animation_path_type_scale : result.path = ASSETCONVERTER::ANIMATIONPATH_SCALE; break;
                case cgltf_animation_path_type_weights : result.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS; break;
                default :
                    m_report.AddSkipped( SourceName, animation.name, "a channel of an unknown property is skipped" );
                    continue;
            }
            switch ( channel.sampler->interpolation )
            {
                case cgltf_interpolation_type_step : result.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP; break;
                case cgltf_interpolation_type_cubic_spline : result.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE; break;
                default : result.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR; break;
            }
            const cgltf_accessor* output = channel.sampler->output;
            if ( !ReadFloats( channel.sampler->input, 1, result.times ) || !ReadFloats( output, (UInt32) cgltf_num_components( output->type ), result.values ) )
            {
                m_report.AddSkipped( SourceName, animation.name, "a channel whose keys cannot be read is skipped" );
                continue;
            }
            animation.channels.push_back( result );
        }

        // the facts the writer kept of the clip
        const CORE::CDataNode* extras = GetMember( GetElement( &m_json, "animations", a ), "extras" );
        animation.loop = GetValue( extras, "loop" ).AsBool( false );
        animation.sampled = GetValue( extras, "sampled" ).AsBool( false );
        animation.sourceTake = GetValue( extras, "sourceTake" ).AsString();
        animation.frameRate = GetValue( extras, "frameRate" ).AsFloat32( 30.0f );
        animation.firstFrame = GetValue( extras, "firstFrame" ).AsFloat32( 0.0f );
        animation.lastFrame = GUCEF_NULL != extras && !GetValue( extras, "lastFrame" ).IsNULLOrEmpty() ? GetValue( extras, "lastFrame" ).AsFloat32() : animation.GetDuration() * animation.frameRate;

        // the events and sync markers of the clip, and the extras of the source
        const CORE::CDataNode* events = GetMember( extras, "events" );
        if ( GUCEF_NULL != events )
        {
            for ( CORE::CDataNode::const_iterator i = events->ConstBegin(); i != events->ConstEnd(); ++i )
            {
                ASSETCONVERTER::CAssetAnimationEvent event( GetValue( *i, "time" ).AsFloat32(), GetValue( *i, "name" ).AsString() );
                event.intValue = GetValue( *i, "int" ).AsInt32( 0 );
                event.floatValue = GetValue( *i, "float" ).AsFloat32( 0.0f );
                event.stringValue = GetValue( *i, "string" ).AsString();
                event.duration = GetValue( *i, "duration" ).AsFloat32( 0.0f );
                animation.events.push_back( event );
            }
        }
        const CORE::CDataNode* markers = GetMember( extras, "syncMarkers" );
        if ( GUCEF_NULL != markers )
            for ( CORE::CDataNode::const_iterator i = markers->ConstBegin(); i != markers->ConstEnd(); ++i )
                animation.syncMarkers.push_back( ASSETCONVERTER::CAssetSyncMarker( GetValue( *i, "name" ).AsString(), GetValue( *i, "time" ).AsFloat32() ) );
        ReadAnimationExtras( extras, animation.extras );

        // the weights by name the writer kept in the extras: channels with target names
        const CORE::CDataNode* named = GetMember( extras, "namedWeights" );
        if ( GUCEF_NULL != named )
        {
            for ( CORE::CDataNode::const_iterator i = named->ConstBegin(); i != named->ConstEnd(); ++i )
            {
                const CORE::CDataNode* entry = (*i);
                ASSETCONVERTER::CAssetAnimationChannel result;
                result.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS;
                result.targetNode = (UInt32) GetValue( entry, "node" ).AsInt32( -1 );
                if ( !ASSETCONVERTER::FromString( GetValue( entry, "interpolation" ).AsString(), result.interpolation ) )
                    result.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
                const CORE::CDataNode* names = GetMember( entry, "names" );
                if ( GUCEF_NULL != names )
                    for ( CORE::CDataNode::const_iterator n = names->ConstBegin(); n != names->ConstEnd(); ++n )
                        result.targetNames.push_back( (*n)->GetValue().AsString() );
                GetNumbers( entry, "times", result.times );
                GetNumbers( entry, "values", result.values );
                const size_t multiplier = ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == result.interpolation ? 3 : 1;
                if ( result.targetNode >= data->nodes_count || result.times.empty() || result.targetNames.empty() ||
                     result.values.size() != result.times.size() * multiplier * result.targetNames.size() )
                {
                    m_report.AddSkipped( SourceName, animation.name, "a channel of weights by name does not match its keys and is skipped" );
                    continue;
                }
                animation.channels.push_back( result );
            }
        }
        m_scene.m_animations.push_back( animation );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadLodGroups( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    GUCEF::set< UInt32 > lowerLevels;

    // the holders of the groups by the first level they name: the first node that names it
    GUCEF::map< Int32, UInt32 > holders;
    for ( size_t h=0; h<m_scene.m_nodes.size(); ++h )
    {
        const CORE::CDataNode* holderGroup = GetMember( GetMember( GetElement( &m_json, "nodes", h ), "extras" ), "gucefLodGroup" );
        if ( GUCEF_NULL != holderGroup )
            holders.insert( std::pair< const Int32, UInt32 >( GetValue( holderGroup, "first" ).AsInt32( -1 ), (UInt32) h ) );
    }

    for ( cgltf_size n=0; n<data->nodes_count; ++n )
    {
        const CORE::CDataNode* node = GetElement( &m_json, "nodes", n );
        const CORE::CDataNode* lod = GetMember( GetMember( node, "extensions" ), "MSFT_lod" );
        const CORE::CDataNode* ids = GetMember( lod, "ids" );
        if ( GUCEF_NULL == ids || !ids->HasChildren() )
            continue;

        // the group: the node and the lower levels
        ASSETCONVERTER::CAssetLodGroup group;
        GUCEF::vector< Float32 > coverage;
        GetNumbers( GetMember( node, "extras" ), "MSFT_screencoverage", coverage );
        group.AddLevel( (UInt32) n, coverage.size() > 0 ? coverage[ 0 ] : -1.0f );
        CORE::CDataNode::const_iterator i = ids->ConstBegin();
        UInt32 level = 1;
        while ( i != ids->ConstEnd() )
        {
            const Int32 id = (*i)->GetValue().AsInt32( -1 );
            if ( id >= 0 && (size_t) id < m_scene.m_nodes.size() )
            {
                group.AddLevel( (UInt32) id, level < coverage.size() ? coverage[ level ] : -1.0f );
                lowerLevels.insert( (UInt32) id );
            }
            ++level;
            ++i;
        }
        group.m_name = m_scene.m_nodes[ n ].name;
        m_scene.m_lodGroups.push_back( group );

        // the holder of the group is the node that says so, else the first level
        UInt32 holder = (UInt32) n;
        GUCEF::map< Int32, UInt32 >::const_iterator held = holders.find( (Int32) n );
        if ( held != holders.end() )
        {
            holder = (*held).second;
            const CORE::CDataNode* holderGroup = GetMember( GetMember( GetElement( &m_json, "nodes", holder ), "extras" ), "gucefLodGroup" );
            m_scene.m_lodGroups.back().m_name = GetValue( holderGroup, "name" ).AsString();
        }
        m_scene.m_nodes[ holder ].lodGroup = (Int32) m_scene.m_lodGroups.size() - 1;
    }

    // the parents of the lower levels: those the writer kept, else the parent of the first level of the last group with the level
    GUCEF::map< UInt32, UInt32 > firstLevels;
    for ( size_t g=0; g<m_scene.m_lodGroups.size(); ++g )
        for ( size_t lv=1; lv<m_scene.m_lodGroups[ g ].m_levels.size(); ++lv )
            firstLevels[ m_scene.m_lodGroups[ g ].m_levels[ lv ].node ] = m_scene.m_lodGroups[ g ].m_levels[ 0 ].node;
    GUCEF::set< UInt32 >::const_iterator l = lowerLevels.begin();
    while ( l != lowerLevels.end() )
    {
        const UInt32 index = *l;
        ASSETCONVERTER::CAssetNode& node = m_scene.m_nodes[ index ];
        ++l;
        if ( node.parent >= 0 )
            continue;
        const CORE::CDataNode* extras = GetMember( GetElement( &m_json, "nodes", index ), "extras" );
        Int32 parent = -1;
        if ( GUCEF_NULL != extras && !GetValue( extras, "gucefParent" ).IsNULLOrEmpty() )
        {
            parent = GetValue( extras, "gucefParent" ).AsInt32( -1 );
        }
        else
        {
            GUCEF::map< UInt32, UInt32 >::const_iterator found = firstLevels.find( index );
            if ( found != firstLevels.end() )
                parent = m_scene.m_nodes[ (*found).second ].parent;
        }
        if ( parent >= (Int32) m_scene.m_nodes.size() )
            parent = -1;
        node.parent = parent;
        ASSETCONVERTER::CAssetScene::TUInt32Vector& siblings = parent >= 0 ? m_scene.m_nodes[ parent ].children : m_scene.m_rootNodes;
        size_t position = 0;
        while ( position < siblings.size() && siblings[ position ] < index )
            ++position;
        siblings.insert( siblings.begin() + position, index );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadPhysicalMaterials( void )
{GUCEF_TRACE;

    const CORE::CDataNode* materials = GetMember( GetMember( GetMember( &m_json, "extensions" ), "KHR_physics_rigid_bodies" ), "physicsMaterials" );
    if ( !m_hasJson || GUCEF_NULL == materials )
        return;

    // the members that a file leaves out have the values that the extension defines
    for ( size_t p=0; ; ++p )
    {
        const CORE::CDataNode* json = GetElementAt( materials, p );
        if ( GUCEF_NULL == json )
            break;
        ASSETCONVERTER::CAssetPhysicalMaterial material;
        material.name = GetValue( json, "name" ).AsString();
        material.staticFriction = GetValue( json, "staticFriction" ).AsFloat32( 0.6f );
        material.dynamicFriction = GetValue( json, "dynamicFriction" ).AsFloat32( 0.6f );
        material.restitution = GetValue( json, "restitution" ).AsFloat32( 0.0f );
        material.frictionCombine = GetValue( json, "frictionCombine" ).AsString( "average" );
        material.restitutionCombine = GetValue( json, "restitutionCombine" ).AsString( "average" );
        const CORE::CDataNode* extras = GetMember( json, "extras" );
        material.density = GetValue( extras, "density" ).AsFloat32( material.density );
        material.surfaceType = GetValue( extras, "surfaceType" ).AsString();
        material.source = GetValue( extras, "source" ).AsString();
        CORE::CString problem;
        if ( !material.IsValid( problem ) )
        {
            m_report.AddWarning( SourceName, material.name, "the physics material is not valid (" + problem + "): the default values are used for it" );
            const CORE::CString keepName = material.name;
            material = ASSETCONVERTER::CAssetPhysicalMaterial();
            material.name = keepName;
        }
        m_scene.m_physicalMaterials.push_back( material );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadColliders( void )
{GUCEF_TRACE;

    const CORE::CDataNode* shapes = GetMember( GetMember( GetMember( &m_json, "extensions" ), "OMI_physics_shape" ), "shapes" );
    if ( !m_hasJson || GUCEF_NULL == shapes )
        return;

    ASSETCONVERTER::CAssetScene::TUInt32Set carriers;
    const size_t nodeCount = m_scene.m_nodes.size();
    for ( size_t n=0; n<nodeCount; ++n )
    {
        const CORE::CDataNode* json = GetElement( &m_json, "nodes", n );
        const CORE::CDataNode* body = GetMember( GetMember( json, "extensions" ), "OMI_physics_body" );
        if ( GUCEF_NULL == body )
            continue;

        for ( UInt32 kind=0; kind<2; ++kind )
        {
            const CORE::CDataNode* reference = GetMember( body, 0 == kind ? "collider" : "trigger" );
            if ( GUCEF_NULL == reference )
                continue;
            const Int32 shapeIndex = GetValue( reference, "shape" ).AsInt32( -1 );
            const CORE::CDataNode* shape = shapeIndex >= 0 ? GetElementAt( shapes, (size_t) shapeIndex ) : GUCEF_NULL;
            if ( GUCEF_NULL == shape )
                continue;

            ASSETCONVERTER::CAssetCollider collider;
            collider.trigger = 1 == kind;
            collider.name = m_scene.m_nodes[ n ].name;
            const Int32 materialIndex = GetValue( reference, "physicsMaterial" ).AsInt32( -1 );
            if ( materialIndex >= 0 && (size_t) materialIndex < m_scene.m_physicalMaterials.size() )
                collider.physicalMaterial = materialIndex;
            const CORE::CString type = GetValue( shape, "type" ).AsString();
            const CORE::CDataNode* parameters = GetMember( shape, type.C_String() );
            if ( !ASSETCONVERTER::FromString( type, collider.shape ) )
            {
                m_report.AddSkipped( SourceName, collider.name, "the collider shape " + type + " is not known" );
                continue;
            }
            switch ( collider.shape )
            {
                case ASSETCONVERTER::COLLIDERSHAPE_BOX :
                {
                    GUCEF::vector< Float32 > size;
                    GetNumbers( parameters, "size", size );
                    if ( 3 == size.size() )
                        for ( UInt32 c=0; c<3; ++c )
                            collider.halfExtents[ c ] = size[ c ] * 0.5f;
                    break;
                }
                case ASSETCONVERTER::COLLIDERSHAPE_SPHERE :
                {
                    collider.radius = GetValue( parameters, "radius" ).AsFloat32( 0.5f );
                    break;
                }
                case ASSETCONVERTER::COLLIDERSHAPE_CAPSULE :
                case ASSETCONVERTER::COLLIDERSHAPE_CYLINDER :
                {
                    collider.height = GetValue( parameters, "height" ).AsFloat32( 1.0f );
                    collider.radius = GetValue( parameters, "radius" ).IsNULLOrEmpty() ? GetValue( parameters, "radiusTop" ).AsFloat32( 0.5f ) : GetValue( parameters, "radius" ).AsFloat32( 0.5f );
                    break;
                }
                default :
                {
                    collider.meshIndex = GetValue( parameters, "mesh" ).AsInt32( -1 );
                    if ( collider.meshIndex < 0 || (size_t) collider.meshIndex >= m_scene.m_meshes.size() )
                    {
                        collider.meshIndex = -1;
                        m_report.AddWarning( SourceName, collider.name, "the collider shape has no mesh" );
                    }
                    break;
                }
            }

            // a carrier node of this converter folds into the node it hangs from; a node of another file keeps the collider itself
            const bool carrier = GetValue( GetMember( json, "extras" ), "gucefCollider" ).AsBool( false );
            if ( carrier && m_scene.m_nodes[ n ].parent >= 0 && m_scene.m_nodes[ n ].mesh < 0 )
            {
                collider.transform = m_scene.m_nodes[ n ].transform;
                collider.transform.scale = MATH::TFloat32Transform3D::TVector::One();
                m_scene.m_nodes[ m_scene.m_nodes[ n ].parent ].colliders.push_back( collider );
                carriers.insert( (UInt32) n );
            }
            else
            {
                m_scene.m_nodes[ n ].colliders.push_back( collider );
            }
        }
    }
    if ( !carriers.empty() )
        m_scene.RemoveNodes( carriers );
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneReader::ReadDependencies( void )
{GUCEF_TRACE;

    const cgltf_data* data = m_document.GetData();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = m_document.GetFolder();
    for ( cgltf_size b=0; b<data->buffers_count; ++b )
    {
        if ( GUCEF_NULL != data->buffers[ b ].uri && !CGltfUri::IsDataUri( data->buffers[ b ].uri ) )
        {
            const CORE::CString path = CGltfUri::Resolve( folder, data->buffers[ b ].uri );
            if ( vfs.FileExists( path ) )
            {
                m_scene.AddDependency( path );
                m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesFile, path, data->buffers[ b ].uri );
            }
            else
            {
                m_scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesFile, data->buffers[ b ].uri );
            }
        }
    }
    for ( size_t t=0; t<m_scene.m_textures.size(); ++t )
        for ( size_t s=0; s<m_scene.m_textures[ t ].m_sources.size(); ++s )
            if ( m_embedded.find( m_scene.m_textures[ t ].m_sources[ s ] ) == m_embedded.end() && vfs.FileExists( m_scene.m_textures[ t ].m_sources[ s ] ) )
                m_scene.AddDependency( m_scene.m_textures[ t ].m_sources[ s ] );

    // the normalized relations: every external image, with its uri as the source wrote it
    for ( cgltf_size i=0; i<data->images_count; ++i )
    {
        const char* uri = data->images[ i ].uri;
        if ( GUCEF_NULL == uri || CGltfUri::IsDataUri( uri ) )
            continue;
        const CORE::CString path = CGltfUri::Resolve( folder, uri );
        if ( vfs.FileExists( path ) )
            m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path, uri );
        else
            m_scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, uri );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GLTF */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
