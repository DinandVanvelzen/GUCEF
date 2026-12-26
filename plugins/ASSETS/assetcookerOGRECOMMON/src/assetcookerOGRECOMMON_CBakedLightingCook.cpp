/*
 *  assetcookerOGRECOMMON: Cooks the baked lighting of the scene of an asset of the intermediate into a .gupbake file, its
 *  .gupprobes companion, the lightmap textures and the cubes of the reflection probes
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#include "assetcookerOGRECOMMON_CReflectionCubeCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H
#include "assetcookerOGRECOMMON_CBakedLightingCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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


const char* const CBakedLightingCook::ScenePropertyName = "sceneBakedLighting";

typedef MATERIAL::CBakedLightingDefinition TDefinition;
typedef MATERIAL::CBakedLightingData TData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether the picture of the path has floating point channels by its extension */
static bool
IsFloatPicturePath( const CORE::CString& path )
{
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path ).Lowercase();
    return extension == "exr" || extension == "hdr";
}

/*-------------------------------------------------------------------------*/

static bool
EndsWith( const CORE::CString& text, const CORE::CString& suffix )
{
    return text.Length() >= suffix.Length() && text.SubstrFromRange( text.Length() - suffix.Length(), text.Length() ) == suffix;
}

/*-------------------------------------------------------------------------*/

static void
CopyFloats( Float32* target, const Float32* source, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        target[ i ] = source[ i ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakedLightingCook::CBakedLightingCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                        COutputNames& names                          ,
                                        ASSETCONVERTER::CTextureCooker& textures                     ,
                                        ASSETCONVERTER::CConversionReport& report ,
                                        const CORE::CString& sourceName        )
    : m_scene( scene )
    , m_names( names )
    , m_textures( textures )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_sidecar( GUCEF_NULL )
    , m_nodeNames()
    , m_intermediateFiles()
    , m_pageCook( GUCEF_NULL )
    , m_file()
    , m_hasBatchBindings( false )
    , m_files()
    , m_cubes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBakedLightingCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec.Lowercase();
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingCook::SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames )
{GUCEF_TRACE;

    m_nodeNames = nodeNames;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingCook::SetIntermediateFiles( const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    m_intermediateFiles = files;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingCook::SetPageCook( CIBakedLightingPageCook* pageCook )
{GUCEF_TRACE;

    m_pageCook = pageCook;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBakedLightingCook::GetFile( void ) const
{GUCEF_TRACE;

    return m_file;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::HasBatchBindings( void ) const
{GUCEF_TRACE;

    return m_hasBatchBindings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CBakedLightingCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingCook::AddFileName( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_files.size(); ++i )
        if ( m_files[ i ] == name )
            return;
    m_files.push_back( name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBakedLightingCook::GetAxesOfSource( const CORE::CString& source )
{GUCEF_TRACE;

    if ( source.Equals( "unity", false ) )
        return "unity";
    if ( source.Equals( "unreal", false ) )
        return "unreal";
    if ( source.Equals( "gucef", false ) )
        return "scene";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::GetAxesBasis( const CORE::CString& axes, Float32 basis[ 9 ] )
{GUCEF_TRACE;

    MATH::CCoordinateSystem source;
    if ( axes.Equals( "unity", false ) )
        source = MATH::CCoordinateSystem::Unity();
    else
    if ( axes.Equals( "unreal", false ) )
        source = MATH::CCoordinateSystem::Unreal();
    else
    if ( axes.Equals( "scene", false ) )
        source = MATH::CCoordinateSystem::GucefDefault();
    else
        return false;

    // the permutation is column major, the basis row major
    Int32 permutation[ 9 ];
    source.GetConversionPermutation( MATH::CCoordinateSystem::GucefDefault(), permutation );
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            basis[ r * 3 + c ] = (Float32) permutation[ c * 3 + r ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::GetShEncoding( const CORE::CString& axes, TData::EShEncoding& encoding )
{GUCEF_TRACE;

    if ( axes.Equals( "unity", false ) )
        encoding = TData::SHENCODING_IRRADIANCE_POLYNOMIAL;
    else
    if ( axes.Equals( "unreal", false ) )
        encoding = TData::SHENCODING_UNREAL;
    else
    if ( axes.Equals( "scene", false ) )
        encoding = TData::SHENCODING_RADIANCE;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

TDefinition::ELightmapEncoding
CBakedLightingCook::MapEncoding( ASSETCONVERTER::CAssetLightmapPage::EEncoding encoding )
{GUCEF_TRACE;

    switch ( encoding )
    {
        case ASSETCONVERTER::CAssetLightmapPage::ENCODING_UNREAL_HQ :           return TDefinition::LIGHTMAPENCODING_UNREAL_HQ;
        case ASSETCONVERTER::CAssetLightmapPage::ENCODING_UNREAL_LQ :           return TDefinition::LIGHTMAPENCODING_UNREAL_LQ;
        case ASSETCONVERTER::CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL :  return TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL;
        case ASSETCONVERTER::CAssetLightmapPage::ENCODING_SHADOW_DISTANCE_FIELD : return TDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD;
        case ASSETCONVERTER::CAssetLightmapPage::ENCODING_SHADOWMASK :          return TDefinition::LIGHTMAPENCODING_SHADOWMASK;
        default :                                                               return TDefinition::LIGHTMAPENCODING_LINEAR;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::MapProbeField( const ASSETCONVERTER::CAssetLightProbeField& source, const CORE::CString& axes,
                                   TData::CProbeField& out, CORE::CString& problem )
{GUCEF_TRACE;

    out = TData::CProbeField();
    const CORE::CString& fieldAxes = source.sourceAxes.IsNULLOrEmpty() ? axes : source.sourceAxes;
    if ( !GetShEncoding( fieldAxes, out.shEncoding ) || !GetAxesBasis( fieldAxes, out.basis ) )
    {
        problem = "the coefficients of the field are in the axes \"" + fieldAxes + "\", which have no known encoding";
        return false;
    }
    if ( ASSETCONVERTER::CAssetLightProbeField::KIND_BRICKS == source.kind )
    {
        problem = "a field of bricks (a volumetric lightmap) is not converted: its layer file (" + source.bricksFile + ") has no reader";
        return false;
    }
    if ( !source.IsValid( problem ) )
        return false;

    switch ( source.kind )
    {
        case ASSETCONVERTER::CAssetLightProbeField::KIND_TETRAHEDRA :
        {
            out.kind = TData::BLOCKKIND_TETRAHEDRA;
            out.positions = source.positions;
            out.sh = source.sh;
            out.cells = source.tetrahedra;
            out.hullRays = source.hullRays;
            break;
        }
        case ASSETCONVERTER::CAssetLightProbeField::KIND_SAMPLES :
        {
            out.kind = TData::BLOCKKIND_SAMPLES;
            out.positions = source.positions;
            out.sh = source.sh;
            out.radii = source.sampleRadii;
            break;
        }
        case ASSETCONVERTER::CAssetLightProbeField::KIND_GRID :
        {
            out.kind = TData::BLOCKKIND_GRID;
            out.sh = source.sh;
            for ( UInt32 a=0; a<3; ++a )
                out.gridDims[ a ] = source.gridDims[ a ];
            CopyFloats( out.boundsMin, source.boundsMin, 3 );
            CopyFloats( out.boundsMax, source.boundsMax, 3 );
            break;
        }
        default :
        {
            problem = "the kind of the field is not known";
            return false;
        }
    }
    return out.Validate( problem );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBakedLightingCook::ResolveFile( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CString normal = ASSETCONVERTER::CVfsPaths::Normalize( path );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( normal ) )
        return normal;
    const CORE::CString suffix = "/" + normal.Lowercase();
    for ( size_t f=0; f<m_intermediateFiles.size(); ++f )
    {
        const CORE::CString file = ASSETCONVERTER::CVfsPaths::Normalize( m_intermediateFiles[ f ] );
        if ( file.Lowercase() == normal.Lowercase() || EndsWith( file.Lowercase(), suffix ) )
            return file;
    }
    return normal;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::CookPageFile( const CORE::CString& path, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height,
                                  TReferenceCallback addReference, void* context, bool isLight )
{GUCEF_TRACE;

    name.Clear();
    width = 0;
    height = 0;
    const CORE::CString source = ResolveFile( path );
    if ( IsFloatPicturePath( source ) )
    {
        if ( !m_textures.CookFloatPicture( source, label, name, width, height, m_report, isLight ) )
        {
            name.Clear();
            return false;
        }
    }
    else
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        if ( !vfs.FileExists( source ) )
        {
            m_report.AddWarning( m_sourceName, label, "the file " + source + " is not there" );
            return false;
        }
        ASSETCONVERTER::CAssetTexture texture;
        texture.m_name = label;
        texture.m_sources.push_back( source );
        texture.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        if ( !m_textures.Cook( texture, name, m_report ) )
        {
            name.Clear();
            return false;
        }
        IMAGE::TPixelMapPtr picture;
        if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( m_textures.ToVfsPath( name ), picture ) || picture.IsNULL() )
        {
            m_report.AddWarning( m_sourceName, label, "the size of the texture " + name + " cannot be read" );
            name.Clear();
            return false;
        }
        width = picture->GetWidthInPixels();
        height = picture->GetHeightInPixels();
    }

    bool known = false;
    for ( size_t f=0; f<m_files.size() && !known; ++f )
        known = m_files[ f ] == name;
    if ( !known )
    {
        m_files.push_back( name );
        if ( GUCEF_NULL != addReference )
            addReference( context, name, CORE::CString::StringVector() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::CookProbeCube( const ASSETCONVERTER::CAssetReflectionProbe& probe, UInt32 index, const Float32 basis[ 9 ], const CORE::CString& stem,
                                   TFileCallback addFile, void* context, CORE::CString& name )
{GUCEF_TRACE;

    name.Clear();
    const CORE::CString label = "reflection probe " + CORE::UInt32ToString( index );
    if ( probe.cubeFile.IsNULLOrEmpty() )
    {
        m_report.AddWarning( m_sourceName, label, "the probe has no cube file: the probe is left out" );
        return false;
    }
    if ( probe.prefiltered )
    {
        m_report.AddSkipped( m_sourceName, label, "the cube " + probe.cubeFile + " holds the prefiltered mips already: only the unfiltered picture of the six faces is read (no reader of prefiltered cube files), the probe is left out" );
        return false;
    }
    IMAGE::CCubemapPrefilter::TConvention convention;
    if ( !CReflectionCubeCook::GetConvention( ASSETCONVERTER::CAssetReflectionProbe::GetMipConventionName( probe.mips ), convention ) )
    {
        m_report.AddSkipped( m_sourceName, label, "the mip convention of the probe is not known: the probe is left out" );
        return false;
    }

    const CORE::CString source = ResolveFile( probe.cubeFile );
    TStringMap::const_iterator done = m_cubes.find( source + "|" + CORE::UInt32ToString( (UInt32) convention ) );
    if ( done != m_cubes.end() )
    {
        name = (*done).second;
        return true;
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( source ) )
    {
        m_report.AddWarning( m_sourceName, label, "the cube file " + source + " is not there: the probe is left out" );
        return false;
    }

    CORE::CDynamicBuffer bytes;
    UInt32 size = 0, mipCount = 0, limited = 0;
    CORE::CString problem;
    if ( !CReflectionCubeCook::Cook( source, basis, convention, m_textures.GetProfile(), bytes, size, mipCount, limited, problem ) )
    {
        m_report.AddSkipped( m_sourceName, label, "the cube " + source + " is not converted: " + problem + ": the probe is left out" );
        return false;
    }
    const CORE::CString file = m_names.MakeFileName( stem + ".probe" + CORE::UInt32ToString( index ), "dds", "probe" );
    if ( GUCEF_NULL == addFile || !addFile( context, file, bytes, CORE::CString::StringVector() ) )
        return false;
    if ( limited > 0 )
        m_report.AddApproximation( m_sourceName, label, CORE::UInt32ToString( limited ) + " value(s) of " + source + " are beyond the range of a half float: limited to 65504" );
    m_report.AddInfo( m_sourceName, label, "cube of " + CORE::UInt32ToString( size ) + " texels with " + CORE::UInt32ToString( mipCount ) + " prefiltered mips written as DDS with floating point channels" );
    m_cubes[ source + "|" + CORE::UInt32ToString( (UInt32) convention ) ] = file;
    AddFileName( file );
    name = file;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingCook::Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, TReferenceCallback addReference, void* context )
{GUCEF_TRACE;

    m_file.Clear();
    m_hasBatchBindings = false;
    m_files.clear();
    m_cubes.clear();
    if ( GUCEF_NULL == m_sidecar )
        return true;

    // the facts of the sidecar with the arrays of the scene that was read back (the entries are in the same order)
    ASSETCONVERTER::CAssetBakedLighting baked;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadBakedLighting( *m_sidecar, baked ) )
        m_report.AddWarning( m_sourceName, sceneStem, "an entry of the baked lighting of the sidecar cannot be read: the entries that can be read are used" );
    if ( baked.IsEmpty() )
        return true;
    const ASSETCONVERTER::CAssetBakedLighting& arrays = m_scene.m_bakedLighting;
    for ( size_t b=0; b<baked.bindings.size() && b<arrays.bindings.size(); ++b )
    {
        baked.bindings[ b ].instanceBiases = arrays.bindings[ b ].instanceBiases;
        if ( arrays.bindings[ b ].node >= 0 || arrays.bindings[ b ].instanceBatch >= 0 )
        {
            baked.bindings[ b ].node = arrays.bindings[ b ].node;
            baked.bindings[ b ].instanceBatch = arrays.bindings[ b ].instanceBatch;
        }
    }
    for ( size_t f=0; f<baked.probeFields.size() && f<arrays.probeFields.size(); ++f )
    {
        ASSETCONVERTER::CAssetLightProbeField& field = baked.probeFields[ f ];
        const ASSETCONVERTER::CAssetLightProbeField& read = arrays.probeFields[ f ];
        field.positions = read.positions;
        field.sh = read.sh;
        field.tetrahedra = read.tetrahedra;
        field.tetraMatrices = read.tetraMatrices;
        field.hullRays = read.hullRays;
        field.sampleRadii = read.sampleRadii;
    }

    // what the model has no place for is part of the report
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = baked.notConverted.AttributeBegin(); a != baked.notConverted.AttributeEnd(); ++a )
        m_report.AddSkipped( m_sourceName, sceneStem, "baked lighting, not converted: " + (*a).first + ": " + (*a).second.AsString() );

    const CORE::CString axes = GetAxesOfSource( baked.source );
    TDefinition definition;
    if ( axes.IsNULLOrEmpty() || !GetAxesBasis( axes, definition.sourceBasis ) )
    {
        m_report.AddSkipped( m_sourceName, sceneStem, "the baked lighting of the source \"" + baked.source + "\" is not converted: the axes of its lightmap directions and probe coefficients are not known" );
        return true;
    }
    definition.source = baked.source;
    definition.sourceAxes = axes;
    definition.reflectionIntensity = baked.reflectionIntensity;

    // the node that holds each light, and the name of a node
    GUCEF::vector< Int32 > nodeOfLight( m_scene.m_lights.size(), -1 );
    for ( size_t n=0; n<m_scene.m_nodes.size(); ++n )
    {
        const Int32 light = m_scene.m_nodes[ n ].light;
        if ( light >= 0 && (size_t) light < nodeOfLight.size() && nodeOfLight[ light ] < 0 )
            nodeOfLight[ light ] = (Int32) n;
    }

    // the pages: the textures, with the size of the cooked file
    GUCEF::vector< Int32 > pageOf( baked.pages.size(), -1 );
    CIBakedLightingPageCook::TPageFilesVector pageFiles;
    for ( size_t p=0; p<baked.pages.size(); ++p )
    {
        const ASSETCONVERTER::CAssetLightmapPage& source = baked.pages[ p ];
        const CORE::CString label = "lightmap page " + CORE::UInt32ToString( (UInt32) p );
        TDefinition::CPage page;
        page.encoding = MapEncoding( source.m_encoding );
        if ( GUCEF_NULL != m_pageCook )
        {
            CIBakedLightingPageCook::SPageFiles files;
            files.light = source.m_file.IsNULLOrEmpty() ? CORE::CString::Empty : ResolveFile( source.m_file );
            if ( files.light.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( files.light ) )
            {
                m_report.AddWarning( m_sourceName, label, "the texture of the page cannot be cooked: the page and the bindings that sample it are left out" );
                continue;
            }
            if ( !source.m_directionFile.IsNULLOrEmpty() )
                files.direction = ResolveFile( source.m_directionFile );
            if ( !source.m_skyOcclusionFile.IsNULLOrEmpty() )
                files.skyOcclusion = ResolveFile( source.m_skyOcclusionFile );
            if ( !source.m_aoMaskFile.IsNULLOrEmpty() )
                files.aoMask = ResolveFile( source.m_aoMaskFile );
            pageFiles.push_back( files );
            pageOf[ p ] = (Int32) definition.pages.size();
            definition.pages.push_back( page );
            continue;
        }
        if ( source.m_file.IsNULLOrEmpty() || !CookPageFile( source.m_file, label, page.texture, page.width, page.height, addReference, context,
                                                                        TDefinition::LIGHTMAPENCODING_LINEAR == page.encoding || TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == page.encoding ) )
        {
            m_report.AddWarning( m_sourceName, label, "the texture of the page cannot be cooked: the page and the bindings that sample it are left out" );
            continue;
        }
        if ( !source.m_directionFile.IsNULLOrEmpty() )
        {
            UInt32 width = 0, height = 0;
            if ( CookPageFile( source.m_directionFile, label + " direction map", page.direction, width, height, addReference, context ) )
            {
                if ( width != page.width || height != page.height )
                    m_report.AddApproximation( m_sourceName, label, "the direction map is " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " texels, the lightmap " +
                                               CORE::UInt32ToString( page.width ) + "x" + CORE::UInt32ToString( page.height ) + ": the shader samples both with the same coordinates" );
            }
            else
            {
                if ( TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == page.encoding )
                    page.encoding = TDefinition::LIGHTMAPENCODING_LINEAR;
                m_report.AddApproximation( m_sourceName, label, "the direction map of the page cannot be cooked: the page is lit without direction" );
            }
        }
        if ( !source.m_skyOcclusionFile.IsNULLOrEmpty() )
        {
            UInt32 width = 0, height = 0;
            if ( !CookPageFile( source.m_skyOcclusionFile, label + " sky occlusion", page.skyOcclusion, width, height, addReference, context ) )
                m_report.AddApproximation( m_sourceName, label, "the sky occlusion map of the page cannot be cooked: the page has no sky light along its bent normal" );
        }
        if ( !source.m_aoMaskFile.IsNULLOrEmpty() )
        {
            UInt32 width = 0, height = 0;
            if ( !CookPageFile( source.m_aoMaskFile, label + " ambient occlusion mask", page.aoMask, width, height, addReference, context ) )
                m_report.AddApproximation( m_sourceName, label, "the ambient occlusion mask of the page cannot be cooked: the page has no ambient occlusion mask" );
        }
        pageOf[ p ] = (Int32) definition.pages.size();
        definition.pages.push_back( page );
    }

    // the bake mode and shadow mask channel of the lights, by the name of their node
    GUCEF::vector< ASSETCONVERTER::CAssetLight > lights( m_scene.m_lights );
    {
        GUCEF::vector< ASSETCONVERTER::CAssetLight > sidecarLights;
        if ( ASSETCONVERTER::CConversionSidecar::ReadLights( *m_sidecar, sidecarLights ) && sidecarLights.size() == lights.size() )
            lights = sidecarLights;
    }
    for ( size_t l=0; l<lights.size(); ++l )
    {
        if ( ASSETCONVERTER::CAssetLight::BAKEMODE_REALTIME == lights[ l ].bakeMode || nodeOfLight[ l ] < 0 )
            continue;
        CIScenePropertySink::TNameMap::const_iterator name = m_nodeNames.find( (UInt32) nodeOfLight[ l ] );
        if ( name == m_nodeNames.end() )
            continue;
        TDefinition::CLight light;
        light.node = (*name).second;
        light.bakeMode = ASSETCONVERTER::CAssetLight::BAKEMODE_BAKED == lights[ l ].bakeMode ? TDefinition::BAKEMODE_BAKED : TDefinition::BAKEMODE_MIXED;
        light.shadowChannel = lights[ l ].shadowChannel >= 0 && lights[ l ].shadowChannel < 4 ? lights[ l ].shadowChannel : -1;
        definition.lights.push_back( light );
    }

    // the names of the instance batches: those of the instance batch file
    ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector batchMetadata;
    ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( *m_sidecar, batchMetadata );

    // the bindings
    TData data;
    GUCEF::vector< UInt32 > biasBlockOfBinding;     // per binding of the definition: the index in data.instanceBiases + 1, 0 for none
    UInt32 leftOut = 0;
    for ( size_t b=0; b<baked.bindings.size(); ++b )
    {
        const ASSETCONVERTER::CAssetLightmapBinding& source = baked.bindings[ b ];
        const CORE::CString label = "lightmap binding " + CORE::UInt32ToString( (UInt32) b );
        TDefinition::CBinding binding;
        if ( source.node >= 0 )
        {
            CIScenePropertySink::TNameMap::const_iterator name = m_nodeNames.find( (UInt32) source.node );
            if ( name == m_nodeNames.end() )
            {
                m_report.AddWarning( m_sourceName, label, "the node of the binding is not in the scene file: the binding is left out" );
                ++leftOut;
                continue;
            }
            binding.node = (*name).second;
        }
        else
        if ( source.instanceBatch >= 0 && (size_t) source.instanceBatch < m_scene.m_instanceBatches.size() )
        {
            const ASSETCONVERTER::CAssetInstanceBatch& own = m_scene.m_instanceBatches[ source.instanceBatch ];
            const ASSETCONVERTER::CAssetInstanceBatch& metadata = (size_t) source.instanceBatch < batchMetadata.size() ? batchMetadata[ source.instanceBatch ] : own;
            binding.batch = metadata.name.IsNULLOrEmpty() ? ( own.node < m_scene.m_nodes.size() ? m_scene.m_nodes[ own.node ].name : CORE::CString::Empty ) : metadata.name;
            if ( binding.batch.IsNULLOrEmpty() )
            {
                m_report.AddWarning( m_sourceName, label, "the instance batch of the binding has no name: the binding is left out" );
                ++leftOut;
                continue;
            }
        }
        else
        {
            m_report.AddWarning( m_sourceName, label, "the binding names no node and no instance batch of the scene: the binding is left out" );
            ++leftOut;
            continue;
        }

        binding.lod = source.lod < 0 ? 0 : (UInt32) source.lod;
        binding.uvSet = source.uvSet;
        binding.usesProbes = source.usesProbes;
        binding.page = -1;
        if ( source.page >= 0 )
        {
            binding.page = (size_t) source.page < pageOf.size() ? pageOf[ source.page ] : -1;
            if ( binding.page < 0 && !binding.usesProbes )
            {
                m_report.AddWarning( m_sourceName, label, "the lightmap page of the binding is not there: the binding is left out" );
                ++leftOut;
                continue;
            }
        }
        CopyFloats( binding.scaleBias, source.scaleBias, 4 );
        for ( UInt32 i=0; i<4; ++i )
        {
            CopyFloats( binding.coefficientScale[ i ], source.coefficientScale[ i ], 4 );
            CopyFloats( binding.coefficientAdd[ i ], source.coefficientAdd[ i ], 4 );
        }

        binding.shadowPage = -1;
        if ( source.shadowPage >= 0 )
        {
            binding.shadowPage = (size_t) source.shadowPage < pageOf.size() ? pageOf[ source.shadowPage ] : -1;
            if ( binding.shadowPage < 0 )
                m_report.AddApproximation( m_sourceName, label, "the shadow map page of the binding is not there: the mixed lights of the binding are not masked by a shadow map" );
        }
        if ( binding.shadowPage >= 0 )
        {
            CopyFloats( binding.shadowScaleBias, source.shadowScaleBias, 4 );
            CopyFloats( binding.invPenumbra, source.invPenumbraSize, 4 );
            for ( UInt32 c=0; c<4; ++c )
            {
                const Int32 light = source.shadowChannelLight[ c ];
                if ( light < 0 )
                    continue;
                CIScenePropertySink::TNameMap::const_iterator name = (size_t) light < nodeOfLight.size() && nodeOfLight[ light ] >= 0 ? m_nodeNames.find( (UInt32) nodeOfLight[ light ] ) : m_nodeNames.end();
                if ( name == m_nodeNames.end() )
                    m_report.AddApproximation( m_sourceName, label, "the light of the shadow map channel " + CORE::UInt32ToString( c ) + " is not in the scene file: the channel is not used" );
                else
                    binding.channelLights[ c ] = (*name).second;
            }
        }

        UInt32 biasBlock = 0;
        if ( !source.instanceBiases.empty() && !binding.batch.IsNULLOrEmpty() )
        {
            data.instanceBiases.push_back( source.instanceBiases );
            biasBlock = (UInt32) data.instanceBiases.size();
            binding.instanceBiasesLength = (UInt32) source.instanceBiases.size() * 4;
        }
        definition.bindings.push_back( binding );
        m_hasBatchBindings = m_hasBatchBindings || !binding.batch.IsNULLOrEmpty();
        biasBlockOfBinding.push_back( biasBlock );
    }

    if ( GUCEF_NULL != m_pageCook && !definition.pages.empty() )
    {
        CORE::CString::StringVector written;
        if ( !m_pageCook->CookPages( pageFiles, sceneStem, definition, data.instanceBiases, biasBlockOfBinding, addFile, context, written ) )
            return false;
        for ( size_t w=0; w<written.size(); ++w )
            AddFileName( written[ w ] );
    }

    // the reflection probes: the cube of each, in the axes of the source
    for ( size_t r=0; r<baked.reflectionProbes.size(); ++r )
    {
        const ASSETCONVERTER::CAssetReflectionProbe& source = baked.reflectionProbes[ r ];
        const CORE::CString label = "reflection probe " + CORE::UInt32ToString( (UInt32) r );
        CIScenePropertySink::TNameMap::const_iterator name = source.node >= 0 ? m_nodeNames.find( (UInt32) source.node ) : m_nodeNames.end();
        if ( name == m_nodeNames.end() )
        {
            m_report.AddWarning( m_sourceName, label, "the node of the probe is not in the scene file: the probe is left out" );
            continue;
        }
        TDefinition::CReflectionProbe probe;
        probe.node = (*name).second;
        probe.shape = ASSETCONVERTER::CAssetReflectionProbe::SHAPE_BOX == source.shape ? TDefinition::REFLECTIONSHAPE_BOX : TDefinition::REFLECTIONSHAPE_SPHERE;
        probe.radius = source.influenceRadius;
        CopyFloats( probe.box, source.boxExtents, 3 );
        CopyFloats( probe.offset, source.boxOffset, 3 );
        probe.blend = source.blendDistance;
        probe.boxProjection = source.boxProjection;
        CopyFloats( probe.captureOffset, source.captureOffset, 3 );
        probe.intensity = source.intensity;
        probe.averageBrightness = source.averageBrightness;
        probe.priority = source.priority;
        switch ( source.mips )
        {
            case ASSETCONVERTER::CAssetReflectionProbe::MIPS_UNITY :    probe.mips = TDefinition::MIPCONVENTION_UNITY; break;
            case ASSETCONVERTER::CAssetReflectionProbe::MIPS_FILAMENT : probe.mips = TDefinition::MIPCONVENTION_FILAMENT; break;
            default :                                                   probe.mips = TDefinition::MIPCONVENTION_UNREAL; break;
        }
        if ( !CookProbeCube( source, (UInt32) r, definition.sourceBasis, sceneStem, addFile, context, probe.cube ) )
            continue;

        TDefinition check;
        check.reflectionProbes.push_back( probe );
        CORE::CString problem;
        if ( !check.Validate( problem ) )
        {
            m_report.AddWarning( m_sourceName, label, problem + ": the probe is left out" );
            continue;
        }
        definition.reflectionProbes.push_back( probe );
    }

    // the probe fields
    GUCEF::vector< Int32 > fieldOf( baked.probeFields.size(), -1 );
    for ( size_t f=0; f<baked.probeFields.size(); ++f )
    {
        TData::CProbeField field;
        CORE::CString problem;
        if ( !MapProbeField( baked.probeFields[ f ], axes, field, problem ) )
        {
            m_report.AddSkipped( m_sourceName, "light probe field " + CORE::UInt32ToString( (UInt32) f ), problem + ": the field is left out" );
            continue;
        }
        fieldOf[ f ] = (Int32) data.fields.size();
        data.fields.push_back( field );
    }

    // the probes file and the places of its blocks
    if ( !data.fields.empty() || !data.instanceBiases.empty() )
    {
        TData::TBlockLocationVector fieldBlocks, biasBlocks;
        data.GetBlockLocations( fieldBlocks, biasBlocks );
        const CORE::CString probesName = m_names.MakeFileName( sceneStem, TData::FileExtension, "bake" );
        CORE::CDynamicBuffer bytes( 4096, true );
        CORE::CDynamicBufferAccess access( &bytes, false );
        CORE::CString problem;
        if ( !data.Save( access, problem ) )
        {
            m_report.AddError( m_sourceName, probesName, "the probes file cannot be written: " + problem );
            return false;
        }
        if ( GUCEF_NULL == addFile || !addFile( context, probesName, bytes, CORE::CString::StringVector() ) )
            return false;
        AddFileName( probesName );
        definition.probesFile = probesName;
        for ( size_t f=0; f<fieldBlocks.size(); ++f )
        {
            TDefinition::CProbeField entry;
            switch ( data.fields[ f ].kind )
            {
                case TData::BLOCKKIND_SAMPLES : entry.kind = TDefinition::PROBEFIELDKIND_SAMPLES; break;
                case TData::BLOCKKIND_GRID :    entry.kind = TDefinition::PROBEFIELDKIND_GRID; break;
                case TData::BLOCKKIND_BRICKS :  entry.kind = TDefinition::PROBEFIELDKIND_BRICKS; break;
                default :                       entry.kind = TDefinition::PROBEFIELDKIND_TETRAHEDRA; break;
            }
            entry.offset = fieldBlocks[ f ].offset;
            entry.length = fieldBlocks[ f ].length;
            definition.probeFields.push_back( entry );
        }
        for ( size_t b=0; b<definition.bindings.size(); ++b )
        {
            if ( biasBlockOfBinding[ b ] > 0 && biasBlockOfBinding[ b ] <= biasBlocks.size() )
                definition.bindings[ b ].instanceBiasesOffset = biasBlocks[ biasBlockOfBinding[ b ] - 1 ].offset;
        }
    }

    if ( definition.IsEmpty() )
    {
        m_report.AddWarning( m_sourceName, sceneStem, "nothing of the baked lighting could be converted: no baked lighting file is written" );
        return true;
    }
    CORE::CString problem;
    if ( !definition.Validate( problem ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the baked lighting of the scene is not valid: " + problem + ": no baked lighting file is written" );
        return false;
    }
    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the baked lighting is not written" );
        return false;
    }

    const CORE::CString fileName = m_names.MakeFileName( sceneStem, CORE::CString( TDefinition::FileExtension ) + "." + m_codec, "bake" );
    CORE::CDataNode tree( TDefinition::FormatName, GUCEF_DATATYPE_OBJECT );
    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !definition.Serialize( tree, CORE::CDataNodeSerializableSettings() ) || !ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, fileName, bytes ) )
    {
        m_report.AddError( m_sourceName, fileName, "the baked lighting cannot be written with the codec \"" + m_codec + "\"" );
        return false;
    }
    CORE::CString::StringVector references( m_files );
    if ( GUCEF_NULL == addFile || !addFile( context, fileName, bytes, references ) )
        return false;
    m_file = fileName;
    AddFileName( fileName );
    sceneSink.SetSceneProperty( "str", ScenePropertyName, fileName );
    m_report.AddInfo( m_sourceName, sceneStem, "baked lighting written: " + CORE::UInt32ToString( (UInt32) definition.pages.size() ) + " page(s), " +
                      CORE::UInt32ToString( (UInt32) definition.bindings.size() ) + " binding(s) (" + CORE::UInt32ToString( leftOut ) + " left out), " +
                      CORE::UInt32ToString( (UInt32) definition.reflectionProbes.size() ) + " reflection probe(s), " + CORE::UInt32ToString( (UInt32) definition.probeFields.size() ) +
                      " probe field(s), " + CORE::UInt32ToString( (UInt32) definition.lights.size() ) + " light(s)" );
    return true;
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
