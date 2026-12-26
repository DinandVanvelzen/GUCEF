/*
 *  AssetConverterLib: converts a picture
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

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#include "AssetConverterLib_CPackBuildMediaInput.h"
#define ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H ? */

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

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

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

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CIMAGECONVERSIONRESULT_H
#include "gucefIMAGE_CImageConversionResult.h"
#define GUCEF_IMAGE_CIMAGECONVERSIONRESULT_H
#endif /* GUCEF_IMAGE_CIMAGECONVERSIONRESULT_H ? */

#ifndef GUCEF_IMAGE_CIMAGECONVERSIONSETTINGS_H
#include "gucefIMAGE_CImageConversionSettings.h"
#define GUCEF_IMAGE_CIMAGECONVERSIONSETTINGS_H
#endif /* GUCEF_IMAGE_CIMAGECONVERSIONSETTINGS_H ? */

#ifndef GUCEF_IMAGE_CIMAGECONVERTER_H
#include "gucefIMAGE_CImageConverter.h"
#define GUCEF_IMAGE_CIMAGECONVERTER_H
#endif /* GUCEF_IMAGE_CIMAGECONVERTER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetConverterLib_CPackBuildImageStepExecutor.h"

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

const char* const BuiltInTypes[] = { "png", "gupimg", "dds", "ktx", "ktx2" };

/*-------------------------------------------------------------------------*/

/** The name of the module with the codec of a file type */
CORE::CString
GetCodecModule( const CORE::CString& type )
{GUCEF_TRACE;

    for ( size_t i=0; i<sizeof( BuiltInTypes ) / sizeof( BuiltInTypes[ 0 ] ); ++i )
        if ( type == BuiltInTypes[ i ] )
            return "gucefIMAGE";
    if ( "webp" == type )
        return "imgpluginWEBP";
    if ( "jpg" == type || "jpeg" == type || "jpe" == type )
        return "imgpluginJPEG";
    return "imgpluginFreeImage";
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetTargetType( const CORE::CDataNode& settings, const CORE::CString& input )
{GUCEF_TRACE;

    const CORE::CString format = CPackProject::ReadText( settings, "format" ).Lowercase();
    return format.IsNULLOrEmpty() ? CVfsPaths::ExtensionOf( input ).Lowercase() : format;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildImageStepExecutor::CPackBuildImageStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildImageStepExecutor::~CPackBuildImageStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildImageStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationImage;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildImageStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildImageStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    const CORE::CString input = CPackBuildMediaInput::IsConverted( context ) ? CORE::CString::Empty : GetInputPath( context );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    const CORE::CString targetType = GetTargetType( GetSettings( context ), input );
    IMAGE::CImageCodecCapabilities::SImageCodecInfo info;
    if ( !targetType.IsNULLOrEmpty() && targetType != sourceType && ( !IMAGE::CImageCodecCapabilities::TryGetCodec( targetType, info ) || !info.canEncode ) )
        reason = "No codec that writes ." + targetType + " pictures is loaded, plugin " + GetCodecModule( targetType );
    else
    if ( !sourceType.IsNULLOrEmpty() && ( targetType != sourceType || CPackProject::ReadNumber( GetSettings( context ), "maxSize", 0 ) > 0 ) &&
         ( !IMAGE::CImageCodecCapabilities::TryGetCodec( sourceType, info ) || !info.canDecode ) )
        reason = "No codec that reads ." + sourceType + " pictures is loaded, plugin " + GetCodecModule( sourceType );
    return !reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildImageStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    // the picture of an intermediate has no loss: what it is made of tells all there is to its codec
    versions.Clear();
    const CORE::CString input = CPackBuildMediaInput::IsConverted( context ) ? CORE::CString::Empty : GetInputPath( context );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    if ( !sourceType.IsNULLOrEmpty() )
        versions.SetAttribute( "read." + sourceType, GetCodecModule( sourceType ) );
    const CORE::CString targetType = GetTargetType( GetSettings( context ), input );
    if ( !targetType.IsNULLOrEmpty() )
        versions.SetAttribute( "write." + targetType, GetCodecModule( targetType ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildImageStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    CORE::CString reason;
    if ( IsBlocked( context, reason ) )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, reason, result );
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );

    const CORE::CDataNode& settings = GetSettings( context );
    CORE::CString input = GetInputPath( context );
    CAssetTexture converted;
    if ( CPackBuildMediaInput::IsConverted( context ) && !CPackBuildMediaInput::FindPicture( context, converted, input, reason ) )
        return Fail( context, CPackProjectProblem::CodeUnreadable, reason, result );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    const CORE::CString targetType = GetTargetType( settings, input );
    const UInt32 maxSize = (UInt32) CPackProject::ReadNumber( settings, "maxSize", 0 );
    const bool isNormalMap = "normalmap" == CPackProject::ReadText( settings, "usage" );
    result.SetContentClass( isNormalMap ? "normal" : "colour" );
    if ( targetType.IsNULLOrEmpty() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step names no format and the input has no extension", result );

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, input, "rb" ) )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The picture cannot be read", result );

    const bool hasOptimizationSettings =
        settings.GetAttributeValueOrChildValueByName( "quality" ).IsInitialized() ||
        settings.GetAttributeValueOrChildValueByName( "lossless" ).IsInitialized() ||
        settings.GetAttributeValueOrChildValueByName( "compression" ).IsInitialized() ||
        settings.GetAttributeValueOrChildValueByName( "stripOpaqueAlpha" ).IsInitialized() ||
        settings.GetAttributeValueOrChildValueByName( "pngFilter" ).IsInitialized() ||
        settings.GetAttributeValueOrChildValueByName( "optimizeCoding" ).IsInitialized() ||
        settings.GetAttributeValueOrChildValueByName( "progressive" ).IsInitialized();

    IMAGE::CImage picture;
    if ( sourceType == targetType && !hasOptimizationSettings )
    {
        bool isFitting = 0 == maxSize;
        if ( !isFitting )
        {
            CORE::CDynamicBufferAccess access( &bytes, false );
            IMAGE::TPixelMapPtr first;
            if ( !picture.Load( access, sourceType, true, false ) || !picture.HasFrames() || !picture.TryGetPixelMap( 0, 0, first ) || first.IsNULL() )
                return Fail( context, CPackProjectProblem::CodeUnreadable, "The picture cannot be decoded", result );
            isFitting = first->GetWidthInPixels() <= maxSize && first->GetHeightInPixels() <= maxSize;
        }
        if ( isFitting )
        {
            result.GetDetails().SetAttribute( "copied", true );
            return StoreResult( context, MakeResultName( context, targetType ), bytes, result );
        }
    }

    IMAGE::CImageConversionSettings conversion;
    conversion.SetMaxSize( maxSize );
    conversion.SetColourSpace( isNormalMap || CPackBuildMediaInput::IsLinear( settings, converted ) ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB );
    const CORE::CVariant& quality = settings.GetAttributeValueOrChildValueByName( "quality" );
    if ( quality.IsInitialized() )
    {
        const Float64 rawQuality = quality.AsFloat64( 0.85 );
        Int32 qualityInt = rawQuality <= 1.0 ? (Int32) ( rawQuality * 100.0 + 0.5 ) : (Int32) ( rawQuality + 0.5 );
        if ( qualityInt < 0 )
            qualityInt = 0;
        if ( qualityInt > 100 )
            qualityInt = 100;
        conversion.GetEncoderParams().Set( "quality", CORE::ToString( qualityInt ) );
    }
    if ( settings.GetAttributeValueOrChildValueByName( "stripOpaqueAlpha" ).IsInitialized() )
        conversion.SetStripOpaqueAlpha( CPackProject::ReadFlag( settings, "stripOpaqueAlpha", false ) );
    if ( settings.GetAttributeValueOrChildValueByName( "lossless" ).IsInitialized() )
        conversion.GetEncoderParams().Set( "lossless", CPackProject::ReadFlag( settings, "lossless", false ) ? CORE::CString( "true" ) : CORE::CString( "false" ) );
    const CORE::CString compression = CPackProject::ReadText( settings, "compression" );
    if ( !compression.IsNULLOrEmpty() )
        conversion.GetEncoderParams().Set( "compression", compression );
    const CORE::CString pngFilter = CPackProject::ReadText( settings, "pngFilter" ).Lowercase();
    if ( !pngFilter.IsNULLOrEmpty() )
        conversion.GetEncoderParams().Set( "filter", pngFilter );
    if ( settings.GetAttributeValueOrChildValueByName( "optimizeCoding" ).IsInitialized() )
        conversion.GetEncoderParams().Set( "optimizeCoding", CPackProject::ReadFlag( settings, "optimizeCoding", false ) ? CORE::CString( "true" ) : CORE::CString( "false" ) );
    if ( settings.GetAttributeValueOrChildValueByName( "progressive" ).IsInitialized() )
        conversion.GetEncoderParams().Set( "progressive", CPackProject::ReadFlag( settings, "progressive", false ) ? CORE::CString( "true" ) : CORE::CString( "false" ) );
    CORE::CDynamicBuffer file;
    IMAGE::CImageConversionResult outcome;
    {
        CORE::CDynamicBufferAccess from( &bytes, false );
        CORE::CDynamicBufferAccess to( &file, false );
        if ( !IMAGE::CImageConverter().Convert( from, sourceType, to, targetType, conversion, outcome ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The picture cannot be converted to ." + targetType + ": " + outcome.GetProblem(), result );
    }
    const CORE::CString::StringVector& notes = outcome.GetNotes();
    for ( size_t i=0; i<notes.size(); ++i )
    {
        CPackProjectProblem note = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_NOTE, CPackProjectProblem::CodeStepFailed, notes[ i ], context.GetStep()->GetItemId() );
        note.SetPath( input );
        result.GetProblems().push_back( note );
    }

    // the result is read back: what the application cannot decode is no result
    CORE::CDynamicBufferAccess access( &file, false );
    IMAGE::CImage written;
    IMAGE::TPixelMapPtr first;
    if ( !written.Load( access, targetType, true, false ) || !written.HasFrames() || !written.TryGetPixelMap( 0, 0, first ) || first.IsNULL() || 0 == first->GetPixelCount() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The ." + targetType + " picture that was written cannot be read back", result );
    result.GetDetails().SetAttribute( "width", first->GetWidthInPixels() );
    result.GetDetails().SetAttribute( "height", first->GetHeightInPixels() );
    result.GetDetails().SetAttribute( "frames", written.GetFrameCount() );
    result.SetReachedRate( ( (Float64) file.GetDataSize() * 8.0 ) / ( (Float64) first->GetPixelCount() * written.GetFrameCount() ) );
    return StoreResult( context, MakeResultName( context, targetType ), file, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
