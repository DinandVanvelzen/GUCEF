/*
 *  assetpluginMAYA: CMayaMaterialReader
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

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#include "assetpluginMAYA_CMayaPlug.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H ? */

#include <string.h>
#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaMaterialReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "maya";

static Float32
Clamp01( Float64 value )
{
    return value < 0.0 ? 0.0f : ( value > 1.0 ? 1.0f : (Float32) value );
}

static bool
ParseComponentRange( const CORE::CString& text, UInt32& first, UInt32& last, bool& all )
{
    // "f[3]", "f[3:7]" or "f[*]"
    const char* chars = text.C_String();
    if ( GUCEF_NULL == chars || 'f' != chars[ 0 ] || '[' != chars[ 1 ] )
        return false;
    all = '*' == chars[ 2 ];
    if ( all )
        return true;
    char* end = GUCEF_NULL;
    first = (UInt32) strtoul( chars + 2, &end, 10 );
    last = first;
    if ( GUCEF_NULL != end && ':' == *end )
        last = (UInt32) strtoul( end + 1, GUCEF_NULL, 10 );
    return last >= first;
}

}

/*-------------------------------------------------------------------------*/

CMayaMaterialReader::CMayaMaterialReader( const CMayaScene& scene, const CMayaConnectionIndex& connections, const ASSETCONVERTER::CTextureFileResolver& resolver, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath )
    : m_scene( scene )
    , m_connections( connections )
    , m_resolver( resolver )
    , m_out( out )
    , m_report( report )
    , m_sourcePath( sourcePath )
    , m_groupMaterials()
    , m_surfaceMaterials()
    , m_textures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaMaterialReader::~CMayaMaterialReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaMaterialReader::ReadFaceMaterials( UInt32 shape, UInt32 faceCount, ASSETCONVERTER::CPolygonMeshBuilder::TInt32Vector& faceMaterials )
{GUCEF_TRACE;

    faceMaterials.assign( faceCount, -1 );
    Int32 wholeGroup = -1;
    bool any = false;
    const CMayaNode& node = m_scene.GetNode( shape );
    const CMayaConnectionIndex::TIndexVector& from = m_connections.GetFrom( shape );

    // the groups of single faces first: the group of the whole shape is for what they leave
    for ( size_t c=0; c<from.size(); ++c )
    {
        const CMayaConnection& connection = m_connections.Get( from[ c ] );
        if ( connection.GetDestinationKey() != "dsm" )
            continue;
        if ( connection.GetSourceKey() == "iog" )
        {
            if ( wholeGroup < 0 )
                wholeGroup = (Int32) connection.GetDestinationNode();
            continue;
        }
        if ( connection.GetSourceIndex() < 0 || connection.GetSourceKey().ByteSize() < 8 || 0 != strncmp( connection.GetSourceKey().C_String(), "iog[", 4 ) )
            continue;
        const CMayaAttribute* components = node.FindAttribute( connection.GetSourceKey() + "[" + CORE::UInt32ToString( (UInt32) connection.GetSourceIndex() ) + "].gcl" );
        if ( GUCEF_NULL == components )
            continue;
        const Int32 material = GetMaterial( (UInt32) connection.GetDestinationNode() );
        for ( size_t s=0; s<components->GetStrings().size(); ++s )
        {
            UInt32 first = 0;
            UInt32 last = 0;
            bool all = false;
            if ( !ParseComponentRange( components->GetStrings()[ s ], first, last, all ) )
            {
                m_report.AddSkipped( SourceName, node.GetName(), "the shading group member \"" + components->GetStrings()[ s ] + "\" is no face range: it is not converted" );
                continue;
            }
            if ( all )
            {
                first = 0;
                last = faceCount > 0 ? faceCount - 1 : 0;
            }
            for ( UInt32 f=first; f<=last && f<faceCount; ++f )
                if ( faceMaterials[ f ] < 0 )
                    faceMaterials[ f ] = material;
            any = true;
        }
    }
    if ( wholeGroup >= 0 )
    {
        const Int32 material = GetMaterial( (UInt32) wholeGroup );
        for ( UInt32 f=0; f<faceCount; ++f )
            if ( faceMaterials[ f ] < 0 )
                faceMaterials[ f ] = material;
        any = true;
    }
    return any;
}

/*-------------------------------------------------------------------------*/

Int32
CMayaMaterialReader::GetMaterial( UInt32 shadingGroup )
{GUCEF_TRACE;

    GUCEF::map< UInt32, Int32 >::const_iterator known = m_groupMaterials.find( shadingGroup );
    if ( known != m_groupMaterials.end() )
        return (*known).second;
    Int32 material = -1;
    const Int32 surface = m_connections.FindSource( shadingGroup, "ss" );
    if ( surface >= 0 )
    {
        material = ReadSurface( (UInt32) surface );
    }
    else
    {
        // the group of the default material of every scene has no surface in the file
        const CORE::CString& name = m_scene.GetNode( shadingGroup ).GetName();
        if ( name == "initialShadingGroup" || name == ":initialShadingGroup" )
        {
            ASSETCONVERTER::CAssetMaterial lambert;
            lambert.m_name = "lambert1";
            lambert.m_baseColorFactor[ 0 ] = lambert.m_baseColorFactor[ 1 ] = lambert.m_baseColorFactor[ 2 ] = 0.4f;
            lambert.m_metallicFactor = 0.0f;
            lambert.m_roughnessFactor = 1.0f;
            m_out.m_materials.push_back( lambert );
            material = (Int32) m_out.m_materials.size() - 1;
            m_report.AddApproximation( SourceName, name, "the default shading group has the surface lambert1 of every scene, which the file does not hold: a grey material stands for it" );
        }
        else
        {
            m_report.AddWarning( SourceName, name, "the shading group has no surface: the faces in it have no material" );
        }
    }
    m_groupMaterials[ shadingGroup ] = material;
    return material;
}

/*-------------------------------------------------------------------------*/

Int32
CMayaMaterialReader::FindFileNode( UInt32 node, const char* key, const char* sourceKey, const CORE::CString& subject )
{GUCEF_TRACE;

    const Int32 connection = m_connections.FindInto( node, key );
    if ( connection < 0 )
        return -1;
    const CMayaConnection& found = m_connections.Get( (UInt32) connection );
    const CMayaNode& source = m_scene.GetNode( (UInt32) found.GetSourceNode() );
    if ( source.GetType() == "file" && ( GUCEF_NULL == sourceKey || found.GetSourceKey() == sourceKey ) )
        return found.GetSourceNode();
    m_report.AddSkipped( SourceName, subject, "the node " + source.GetName() + " of the type \"" + source.GetType() + "\" drives the attribute " + key + ": only the texture of a file node is converted" );
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CMayaMaterialReader::ReadTexture( UInt32 fileNode, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& subject )
{GUCEF_TRACE;

    const CMayaNode& file = m_scene.GetNode( fileNode );
    const CORE::CString name = file.GetString( "ftn", CORE::CString::Empty );
    if ( name.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, subject, "the file node " + file.GetName() + " has no file name: the slot stays empty" );
        return false;
    }
    const CORE::CString path = m_resolver.Resolve( name );
    if ( path.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, subject, "the texture file " + name + " is not in the pack: the slot stays empty" );
        m_out.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, name );
        return false;
    }
    m_out.AddDependency( path );
    m_out.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path, name );

    // the placement: repeat and offset of the UV, and what happens beyond the unit square
    Float64 repeat[ 2 ] = { 1.0, 1.0 };
    Float64 offset[ 2 ] = { 0.0, 0.0 };
    bool wrapU = true;
    bool wrapV = true;
    bool mirrorU = false;
    bool mirrorV = false;
    const Int32 placement = m_connections.FindSource( fileNode, "uv" );
    if ( placement >= 0 && m_scene.GetNode( (UInt32) placement ).GetType() == "place2dTexture" )
    {
        const CMayaNode& place = m_scene.GetNode( (UInt32) placement );
        place.GetVector( "re", 0, 2, repeat );
        place.GetVector( "o", 0, 2, offset );
        wrapU = place.GetBool( "wu", true );
        wrapV = place.GetBool( "wv", true );
        mirrorU = place.GetBool( "mu", false );
        mirrorV = place.GetBool( "mv", false );
        if ( 0.0 != place.GetNumber( "ro", 0.0 ) )
            m_report.AddSkipped( SourceName, subject, "the texture placement " + place.GetName() + " rotates the UV: the rotation is not converted" );
    }
    IMAGE::TWrapMode wrap = IMAGE::WRAPMODE_REPEAT;
    if ( !wrapU && !wrapV )
        wrap = IMAGE::WRAPMODE_CLAMP;
    else if ( mirrorU && mirrorV )
        wrap = IMAGE::WRAPMODE_MIRROR;
    else if ( wrapU != wrapV || mirrorU != mirrorV )
        m_report.AddApproximation( SourceName, subject, "the texture wraps differently in U and V: the wrap of the first direction is used for both" );
    if ( wrapU && wrapV && mirrorU != mirrorV )
        wrap = mirrorU ? IMAGE::WRAPMODE_MIRROR : IMAGE::WRAPMODE_REPEAT;

    const CORE::CString key = path + "|" + CORE::Int32ToString( (Int32) usage ) + "|" + CORE::Int32ToString( (Int32) wrap );
    GUCEF::map< CORE::CString, Int32 >::const_iterator known = m_textures.find( key );
    Int32 index = -1;
    if ( known != m_textures.end() )
    {
        index = (*known).second;
    }
    else
    {
        ASSETCONVERTER::CAssetTexture texture;
        texture.m_name = ASSETCONVERTER::CVfsPaths::NameOf( path );
        texture.m_sources.push_back( path );
        texture.m_usage = usage;
        texture.m_wrapS = wrap;
        texture.m_wrapT = wrap;
        m_out.m_textures.push_back( texture );
        index = (Int32) m_out.m_textures.size() - 1;
        m_textures[ key ] = index;
    }
    reference = ASSETCONVERTER::CAssetTextureReference( index, 0 );
    if ( 1.0 != repeat[ 0 ] || 1.0 != repeat[ 1 ] || 0.0 != offset[ 0 ] || 0.0 != offset[ 1 ] )
    {
        reference.hasTransform = true;
        reference.tiling[ 0 ] = (Float32) repeat[ 0 ];
        reference.tiling[ 1 ] = (Float32) repeat[ 1 ];
        reference.offset[ 0 ] = (Float32) offset[ 0 ];
        reference.offset[ 1 ] = (Float32) offset[ 1 ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CMayaMaterialReader::ReadSurface( UInt32 surface )
{GUCEF_TRACE;

    GUCEF::map< UInt32, Int32 >::const_iterator known = m_surfaceMaterials.find( surface );
    if ( known != m_surfaceMaterials.end() )
        return (*known).second;

    const CMayaNode& node = m_scene.GetNode( surface );
    const CORE::CString& type = node.GetType();
    ASSETCONVERTER::CAssetMaterial material;
    material.m_name = node.GetName();
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 1.0f;
    Float64 alpha = 1.0;
    bool recognised = true;

    if ( type == "lambert" || type == "blinn" || type == "phong" || type == "phongE" || type == "anisotropic" )
    {
        // the diffuse colour is the colour times the diffuse coefficient (0.5 and 0.8 are the defaults of the nodes)
        Float64 colour[ 3 ] = { 0.5, 0.5, 0.5 };
        node.GetVector( "c", 0, 3, colour );
        colour[ 0 ] = node.GetNumber( "cr", colour[ 0 ] );
        colour[ 1 ] = node.GetNumber( "cg", colour[ 1 ] );
        colour[ 2 ] = node.GetNumber( "cb", colour[ 2 ] );
        const Float64 diffuse = node.GetNumber( "dc", 0.8 );
        const Int32 colourFile = FindFileNode( surface, "c", "oc", material.m_name );
        if ( colourFile >= 0 && ReadTexture( (UInt32) colourFile, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, material.m_name ) )
        {
            for ( UInt32 c=0; c<3; ++c )
                material.m_baseColorFactor[ c ] = Clamp01( diffuse );
        }
        else
        {
            for ( UInt32 c=0; c<3; ++c )
                material.m_baseColorFactor[ c ] = Clamp01( colour[ c ] * diffuse );
        }
        Float64 transparency[ 3 ] = { 0.0, 0.0, 0.0 };
        node.GetVector( "it", 0, 3, transparency );
        alpha = 1.0 - ( transparency[ 0 ] + transparency[ 1 ] + transparency[ 2 ] ) / 3.0;
        if ( m_connections.FindInto( surface, "it" ) >= 0 )
            m_report.AddSkipped( SourceName, material.m_name, "the transparency of the material is driven by a texture or node: only its own value is converted" );

        Float64 glow[ 3 ] = { 0.0, 0.0, 0.0 };
        node.GetVector( "ic", 0, 3, glow );
        for ( UInt32 c=0; c<3; ++c )
            material.m_emissiveFactor[ c ] = Clamp01( glow[ c ] );
        const Int32 glowFile = FindFileNode( surface, "ic", "oc", material.m_name );
        if ( glowFile >= 0 && ReadTexture( (UInt32) glowFile, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_emissiveTexture, material.m_name ) )
        {
            material.m_emissiveFactor[ 0 ] = material.m_emissiveFactor[ 1 ] = material.m_emissiveFactor[ 2 ] = 1.0f;
        }

        // the glossiness of the shading models: a lambert has no highlight, the others give a roughness
        CORE::CString basis = "a lambert has no specular highlight: the roughness is 1";
        if ( type == "blinn" )
        {
            const Float64 eccentricity = node.GetNumber( "ec", 0.3 );
            material.m_roughnessFactor = Clamp01( eccentricity < 0.05 ? 0.05 : eccentricity );
            basis = "the roughness is the eccentricity of the blinn";
        }
        else if ( type == "phong" )
        {
            const Float64 power = node.GetNumber( "cp", 20.0 );
            material.m_roughnessFactor = Clamp01( sqrt( 2.0 / ( ( power < 2.0 ? 2.0 : power ) + 2.0 ) ) );
            basis = "the roughness follows from the cosine power of the phong";
        }
        else if ( type != "lambert" )
        {
            material.m_roughnessFactor = 0.5f;
            basis = "the roughness is 0.5";
        }
        m_report.AddApproximation( SourceName, material.m_name, "the shading model " + type + " is converted to metallic-roughness: the metallic factor is 0 and " + basis );

        // the bump node: a tangent space normal map is a normal texture, a height map is not converted
        const Int32 bump = m_connections.FindSource( surface, "n" );
        if ( bump >= 0 && m_scene.GetNode( (UInt32) bump ).GetType() == "bump2d" )
        {
            const CMayaNode& bumpNode = m_scene.GetNode( (UInt32) bump );
            const Int32 bumpFile = FindFileNode( (UInt32) bump, "bv", "oa", material.m_name );
            if ( bumpFile >= 0 )
            {
                if ( 1.0 == bumpNode.GetNumber( "bi", 0.0 ) )
                {
                    if ( ReadTexture( (UInt32) bumpFile, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, material.m_normalTexture, material.m_name ) )
                        material.m_normalTexture.scale = (Float32) bumpNode.GetNumber( "bd", 1.0 );
                }
                else
                {
                    m_report.AddSkipped( SourceName, material.m_name, "the bump node " + bumpNode.GetName() + " uses a height map or object space normals: only tangent space normal maps are converted" );
                }
            }
        }
        else if ( bump >= 0 )
        {
            m_report.AddSkipped( SourceName, material.m_name, "the normal of the material is driven by a node of the type \"" + m_scene.GetNode( (UInt32) bump ).GetType() + "\": it is not converted" );
        }
    }
    else if ( type == "surfaceShader" )
    {
        Float64 colour[ 3 ] = { 0.0, 0.0, 0.0 };
        node.GetVector( "oc", 0, 3, colour );
        for ( UInt32 c=0; c<3; ++c )
            material.m_baseColorFactor[ c ] = Clamp01( colour[ c ] );
        const Int32 colourFile = FindFileNode( surface, "oc", "oc", material.m_name );
        if ( colourFile >= 0 && ReadTexture( (UInt32) colourFile, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, material.m_name ) )
            material.m_baseColorFactor[ 0 ] = material.m_baseColorFactor[ 1 ] = material.m_baseColorFactor[ 2 ] = 1.0f;
        Float64 transparency[ 3 ] = { 0.0, 0.0, 0.0 };
        node.GetVector( "ot", 0, 3, transparency );
        alpha = 1.0 - ( transparency[ 0 ] + transparency[ 1 ] + transparency[ 2 ] ) / 3.0;
        material.m_unlit = true;
        m_report.AddApproximation( SourceName, material.m_name, "the surfaceShader has no lighting: it is converted to an unlit material with its out colour" );
    }
    else if ( type == "standardSurface" || type == "aiStandardSurface" )
    {
        Float64 colour[ 3 ] = { 0.8, 0.8, 0.8 };
        node.GetVector( "bc", 0, 3, colour );
        const Float64 weight = node.GetNumber( "b", 1.0 );
        const Int32 colourFile = FindFileNode( surface, "bc", "oc", material.m_name );
        if ( colourFile >= 0 && ReadTexture( (UInt32) colourFile, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, material.m_name ) )
        {
            for ( UInt32 c=0; c<3; ++c )
                material.m_baseColorFactor[ c ] = Clamp01( weight );
        }
        else
        {
            for ( UInt32 c=0; c<3; ++c )
                material.m_baseColorFactor[ c ] = Clamp01( colour[ c ] * weight );
        }
        material.m_metallicFactor = Clamp01( node.GetNumber( "m", 0.0 ) );
        material.m_roughnessFactor = Clamp01( node.GetNumber( "sr", 0.2 ) );
        Float64 glow[ 3 ] = { 1.0, 1.0, 1.0 };
        node.GetVector( "ec", 0, 3, glow );
        const Float64 glowWeight = node.GetNumber( "e", 0.0 );
        for ( UInt32 c=0; c<3; ++c )
            material.m_emissiveFactor[ c ] = Clamp01( glow[ c ] * glowWeight );
        Float64 opacity[ 3 ] = { 1.0, 1.0, 1.0 };
        if ( !node.GetVector( "op", 0, 3, opacity ) )
            node.GetVector( "o", 0, 3, opacity );
        alpha = ( opacity[ 0 ] + opacity[ 1 ] + opacity[ 2 ] ) / 3.0;
        if ( m_connections.FindInto( surface, "m" ) >= 0 || m_connections.FindInto( surface, "sr" ) >= 0 )
            m_report.AddSkipped( SourceName, material.m_name, "the textures of the metalness and the roughness are not converted: they would need packing into one texture; the values of the nodes are used" );
        if ( m_connections.FindInto( surface, "n" ) >= 0 )
            m_report.AddSkipped( SourceName, material.m_name, "the normal of the standard surface is driven by a node: it is not converted" );
    }
    else
    {
        recognised = false;
        material.m_baseColorFactor[ 0 ] = material.m_baseColorFactor[ 1 ] = material.m_baseColorFactor[ 2 ] = 0.5f;
        m_report.AddWarning( SourceName, material.m_name, "the surface node is of the type \"" + type + "\", which is not converted: the material has default values" );
    }

    if ( recognised && alpha < 0.999 )
    {
        material.m_baseColorFactor[ 3 ] = Clamp01( alpha );
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    }
    m_out.m_materials.push_back( material );
    const Int32 index = (Int32) m_out.m_materials.size() - 1;
    m_surfaceMaterials[ surface ] = index;
    return index;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
