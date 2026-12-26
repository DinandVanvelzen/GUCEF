/*
 *  AssetConverterLib: compresses a picture for the GPU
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#include "AssetConverterLib_CTextureEncodeSettings.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetConverterLib_CPackBuildTextureStepExecutor.h"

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

/** Whether blocks of the family go into a file of the container; an empty container takes every family */
bool
IsFamilyOfContainer( const CORE::CString& family, const CORE::CString& container )
{GUCEF_TRACE;

    if ( container.IsNULLOrEmpty() )
        return true;
    const bool isDds = "s3tc" == family || "bptc" == family;
    return "dds" == container ? isDds : !isDds;
}

/*-------------------------------------------------------------------------*/

/** The block format of the encoder and the container; false with the reason when the settings give none */
bool
ChooseFormat( const CORE::CDataNode& settings, bool withAlpha, CORE::CString& container, CORE::CString& encoding, CORE::CString& problem )
{GUCEF_TRACE;

    const bool isNormalMap = "normalmap" == CPackProject::ReadText( settings, "usage" );
    CORE::CString format = CPackProject::ReadText( settings, "format" ).Lowercase();
    if ( format.IsNULLOrEmpty() || "auto" == format || "dds" == format || "ktx" == format )
    {
        const CORE::CString wantedContainer = "dds" == format || "ktx" == format ? format : CORE::CString::Empty;
        CORE::CString::StringVector listed;
        CPackProject::ReadTextList( settings, "textureFamilies", listed );
        CORE::CString::StringVector families;
        for ( size_t i=0; i<listed.size(); ++i )
            if ( IsFamilyOfContainer( listed[ i ], wantedContainer ) )
                families.push_back( listed[ i ] );
        const Float64 rate = settings.GetAttributeValueOrChildValueByName( "bitsPerPixel" ).AsFloat64( 0.0 );
        format = CPlatformProfileResolver::SelectTextureFormat( rate, families, withAlpha, isNormalMap );
        if ( format.IsNULLOrEmpty() )
        {
            problem = "No block format fits: the settings need \"bitsPerPixel\" and \"textureFamilies\" of the profile, or an explicit \"format\"";
            return false;
        }
    }
    const CORE::CString::StringVector parts = format.ParseElements( ':', false );
    container = parts.empty() ? CORE::CString::Empty : parts.front();
    encoding = 2 == parts.size() ? parts.back().Uppercase() : CORE::CString::Empty;
    if ( 0 == encoding.HasSubstr( "ASTC_", true ) )
        encoding = "ASTC_" + parts.back().Lowercase().ReplaceSubstr( "astc_", "" );      // the compressors write "ASTC_6x6"
    if ( "ETC2" == encoding )
        encoding = withAlpha ? "ETC2_RGBA" : "ETC2_RGB";
    if ( !CTextureEncoder::IsBlockFormat( encoding ) )
    {
        problem = "The format \"" + format + "\" is no block format in a container, such as \"dds:bc7\" or \"ktx:astc_6x6\"";
        return false;
    }
    if ( CTextureEncoder::GetContainer( encoding, container ) != container )
    {
        problem = "The format " + encoding + " does not go into a ." + container + " file";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The texels of a picture with its mipmaps */
UInt64
CountTexels( UInt32 width, UInt32 height, bool withMips )
{GUCEF_TRACE;

    UInt64 texels = (UInt64) width * height;
    while ( withMips && ( width > 1 || height > 1 ) )
    {
        width = width > 1 ? width / 2 : 1;
        height = height > 1 ? height / 2 : 1;
        texels += (UInt64) width * height;
    }
    return texels;
}

/*-------------------------------------------------------------------------*/

bool
LoadBlocks( const CORE::CString& path, IMAGE::CDdsFile& blocks )
{GUCEF_TRACE;

    if ( "dds" != CVfsPaths::ExtensionOf( path ).Lowercase() )
        return false;
    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path, "rb" ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    return blocks.Load( access ) && IMAGE::CDdsFile::IsBlockCompressed( blocks.GetFormat() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildTextureStepExecutor::CPackBuildTextureStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildTextureStepExecutor::~CPackBuildTextureStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildTextureStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationTexture;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildTextureStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildTextureStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    // whether the picture has alpha is only known when it is decoded: both formats have to be there
    reason.Clear();
    for ( UInt32 withAlpha=0; withAlpha<2; ++withAlpha )
    {
        CORE::CString container;
        CORE::CString encoding;
        CORE::CString problem;
        if ( ChooseFormat( GetSettings( context ), 1 == withAlpha, container, encoding, problem ) && !CTextureEncoder::IsAvailable( encoding ) )
        {
            reason = "No compressor for " + encoding + " textures is loaded, plugin " + CTextureEncoder::GetPluginName( encoding );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildTextureStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    versions.Clear();
    versions.SetAttribute( "textureEncoder", (UInt32) CTextureEncoder::Version );
    for ( UInt32 withAlpha=0; withAlpha<2; ++withAlpha )
    {
        CORE::CString container;
        CORE::CString encoding;
        CORE::CString problem;
        if ( ChooseFormat( GetSettings( context ), 1 == withAlpha, container, encoding, problem ) )
            versions.SetAttribute( encoding, CTextureEncoder::GetPluginName( encoding ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildTextureStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    CORE::CString reason;
    if ( IsBlocked( context, reason ) )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, reason, result );
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );

    const CORE::CDataNode& settings = GetSettings( context );
    const CORE::CString input = GetInputPath( context );
    const CORE::CString usage = CPackProject::ReadText( settings, "usage" );
    const bool isNormalMap = "normalmap" == usage;
    result.SetContentClass( isNormalMap ? "normal" : "colour" );

    CORE::CString problem;
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( input, picture, problem ) || picture.IsNULL() )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The picture cannot be read: " + problem, result );
    const bool isOpaque = CTextureEncoder::IsOpaque( *picture );

    CTextureEncodeSettings encode;
    if ( !ChooseFormat( settings, !isOpaque, encode.container, encode.format, problem ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, problem, result );
    const bool isLinear = isNormalMap || "linear" == CPackProject::ReadText( settings, "colourSpace" );
    encode.quality = (Float32) ReadReal( settings, "quality", encode.quality );
    encode.colourSpace = isLinear ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
    encode.content = isNormalMap ? IMAGE::IMAGECONTENT_NORMALMAP : ( isLinear ? IMAGE::IMAGECONTENT_DATA : IMAGE::IMAGECONTENT_COLOUR );
    const CORE::CString wrap = CPackProject::ReadText( settings, "wrap" );
    encode.wrapMode = "clamp" == wrap || ( wrap.IsNULLOrEmpty() && "ui" == usage ) ? IMAGE::WRAPMODE_CLAMP : IMAGE::WRAPMODE_REPEAT;
    encode.generateMips = CPackProject::ReadFlag( settings, "mipmaps", true );
    encode.isAlphaOpacity = !isLinear && !isOpaque && CPackProject::ReadFlag( settings, "alphaIsOpacity", true );
    encode.isNormalInAlpha = isNormalMap && CTextureEncoder::HasAlphaBlocks( encode.format ) && CPackProject::ReadFlag( settings, "normalInAlpha", true );
    const UInt32 maxSize = (UInt32) CPackProject::ReadNumber( settings, "maxSize", 0 );

    CORE::CDynamicBuffer file;
    IMAGE::CDdsFile blocks;
    UInt32 width = 0;
    UInt32 height = 0;
    if ( LoadBlocks( input, blocks ) && CTextureEncoder::CopyBlocks( blocks, encode, maxSize, isOpaque, file ) )
    {
        // blocks that fit are not decoded and encoded again
        result.GetDetails().SetAttribute( "copied", true );
        encode.format = CTextureEncoder::GetCopyFormat( blocks, encode, maxSize, isOpaque );
        CORE::CDynamicBufferAccess access( &file, false );
        IMAGE::CDdsFile copied;
        if ( !copied.Load( access ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The blocks of the texture cannot be taken over", result );
        width = copied.GetWidth();
        height = copied.GetHeight();
    }
    else
    {
        // the size that fits, and for BC a multiple of its blocks: a texture of another size cannot be made on every renderer
        width = picture->GetWidthInPixels();
        height = picture->GetHeightInPixels();
        const UInt32 largest = width > height ? width : height;
        if ( maxSize > 0 && largest > maxSize )
        {
            width = (UInt32) ( (UInt64) width * maxSize / largest );
            height = (UInt32) ( (UInt64) height * maxSize / largest );
        }
        if ( "dds" == encode.container )
        {
            width = ( ( width + 3 ) / 4 ) * 4;
            height = ( ( height + 3 ) / 4 ) * 4;
        }
        width = width > 0 ? width : 1;
        height = height > 0 ? height : 1;
        if ( width != picture->GetWidthInPixels() || height != picture->GetHeightInPixels() )
        {
            IMAGE::TPixelMapPtr scaled;
            if ( !IMAGE::CPixelMapResampler::Resample( *picture, width, height, IMAGE::RESAMPLEFILTER_KAISER, encode.colourSpace, encode.wrapMode, scaled ) || scaled.IsNULL() )
                return Fail( context, CPackProjectProblem::CodeStepFailed, "The picture cannot be scaled", result );
            result.GetDetails().SetAttribute( "scaledFrom", CORE::ToString( picture->GetWidthInPixels() ) + "x" + CORE::ToString( picture->GetHeightInPixels() ) );
            picture = scaled;
        }
        if ( !CTextureEncoder::Encode( *picture, encode, file, problem ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The texture cannot be encoded as " + encode.format + ": " + problem, result );
    }

    result.GetDetails().SetAttribute( "width", width );
    result.GetDetails().SetAttribute( "height", height );
    result.GetDetails().SetAttribute( "format", encode.container + ":" + encode.format.Lowercase() );
    result.GetDetails().SetAttribute( "mipmaps", encode.generateMips );
    if ( encode.isNormalInAlpha )
        result.GetDetails().SetAttribute( "normalInAlpha", true );
    result.SetReachedRate( ( (Float64) file.GetDataSize() * 8.0 ) / (Float64) CountTexels( width, height, encode.generateMips ) );
    return StoreResult( context, MakeResultName( context, encode.container ), file, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
