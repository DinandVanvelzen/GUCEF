/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#include "gucefASSETSTORE_CAssetToolUris.h"
#define GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLURIS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#include "gucefASSETSTORE_CIAssetConversionObserver.h"
#define GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H ? */

#include "gucefASSETSTORE_CAssetRenderSheetTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The cancellation of the MCP request, as the renderer asks for it */
class CRenderCancellation : public CIAssetConversionObserver
{
    public:

    explicit CRenderCancellation( COM::CMcpRequestContext& request )
        : CIAssetConversionObserver()
        , m_request( request )
    {
    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_request.IsCancellationRequested();
    }

    virtual void OnConversionProgress( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_request.ReportProgress( (Float64) done, (Float64) total );
    }

    private:

    COM::CMcpRequestContext& m_request;
};

/** Copies the member of a name of the entry of the renderer into the outcome */
void
TakeMember( const CORE::CDataNode& entry, const CORE::CString& name, CORE::CDataNode& outcome )
{GUCEF_TRACE;

    const CORE::CDataNode* child = entry.FindChild( name );
    if ( GUCEF_NULL != child )
    {
        outcome.AddChild( *child );
        return;
    }
    const CORE::CDataNode::TKeyValuePair* attribute = entry.GetAttribute( name );
    if ( GUCEF_NULL != attribute )
        outcome.SetAttribute( name, (*attribute).second );
}

/** A picture of a target on its way into the result */
struct SSheetPicture
{
    CORE::CDataNode entry;          /**< what the renderer said of it */
    bool hasEntry;
    CORE::CDynamicBuffer png;
    UInt32 tile;                    /**< the tile it was rendered with */
    UInt32 width;                   /**< 0: not scaled */
    UInt32 height;

    SSheetPicture( void ) : entry(), hasEntry( false ), png(), tile( 0 ), width( 0 ), height( 0 ) {}
};

/** The targets of a render as the request of the service has them */
void
AddRequestTarget( CORE::CDataNode& list, const CORE::CString& packId, const CORE::CString& assetPath, const CORE::CString& stage,
                  const CORE::CString& profile, const CORE::CString& storeAssetId )
{GUCEF_TRACE;

    CORE::CDataNode* target = list.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    if ( !packId.IsNULLOrEmpty() )
        target->SetAttribute( "packId", packId );
    if ( !assetPath.IsNULLOrEmpty() )
        target->SetAttribute( "assetPath", assetPath );
    if ( !stage.IsNULLOrEmpty() )
        target->SetAttribute( "stage", stage );
    if ( !profile.IsNULLOrEmpty() )
        target->SetAttribute( "profile", profile );
    if ( !storeAssetId.IsNULLOrEmpty() )
        target->SetAttribute( "storeAssetId", storeAssetId );
}

/** One target rendered on its own; the picture when the renderer gave one, else the reason */
TAssetStoreStatus
RenderOne( CAssetToolContext& context, CRenderCancellation& cancellation, const CAssetToolContext::SSheetTarget& target, bool cacheOnly,
           SSheetPicture& picture, bool& withheld, CORE::CString& reason )
{GUCEF_TRACE;

    picture = SSheetPicture();
    withheld = false;
    reason.Clear();
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::RenderSheet;
    request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.arguments.SetAttribute( "tile", target.tile );
    if ( !target.cookTarget.IsNULLOrEmpty() )
        request.arguments.SetAttribute( "cookTarget", target.cookTarget );
    if ( cacheOnly )
        request.arguments.SetAttribute( "cacheOnly", true );
    AddRequestTarget( *request.arguments.AddChild( "targets", GUCEF_DATATYPE_ARRAY ), target.packId, target.assetPath, target.stage, target.profile, target.storeAssetId );
    request.machineCaller = true;
    request.observer = &cancellation;
    CAssetServiceDocument answer;
    const TAssetStoreStatus status = context.GetService().RenderSheet( request, answer );
    request.observer = GUCEF_NULL;
    if ( ASSETSTORE_STATUS_OK != status )
    {
        reason = answer.message.IsNULLOrEmpty() ? CORE::CString( "the service cannot render" ) : answer.message;
        return status;
    }
    const CORE::CDataNode* entries = answer.document.FindChild( "targets" );
    const CORE::CDataNode* entry = GUCEF_NULL != entries ? entries->GetChildAtIndex( 0 ) : GUCEF_NULL;
    if ( GUCEF_NULL != entry )
    {
        picture.entry.Copy( *entry );
        picture.hasEntry = true;
        withheld = entry->GetAttributeValueOrChildValueByName( "withheld" ).AsBool( false, true );
        if ( withheld || entry->GetAttributeValueOrChildValueByName( "failed" ).AsBool( false, true ) )
        {
            reason = entry->GetAttributeValueOrChildValueByName( "reason" ).AsString( CORE::CString::Empty, true );
            return withheld ? ASSETSTORE_STATUS_REFUSED : ASSETSTORE_STATUS_FAILED;
        }
    }
    if ( answer.images.empty() || 0 == answer.images[ 0 ].encoded.GetDataSize() )
    {
        reason = "the renderer gave no PNG for the target";
        return ASSETSTORE_STATUS_FAILED;
    }
    picture.png.CopyFrom( 0, answer.images[ 0 ].encoded.GetDataSize(), answer.images[ 0 ].encoded.GetConstBufferPtr() );
    picture.tile = target.tile;
    return ASSETSTORE_STATUS_OK;
}

/**
 *  Brings a picture within the bound of an image: scaled down, or where it cannot be decoded here, rendered again with smaller
 *  tiles (which also changes what the renderer says of it). False with the reason when neither works
 */
bool
BoundPicture( CAssetToolContext& context, CRenderCancellation& cancellation, const CAssetToolContext::SSheetTarget& target,
              SSheetPicture& picture, bool& withheld, CORE::CString& reason )
{GUCEF_TRACE;

    withheld = false;
    if ( picture.png.GetDataSize() <= CAssetRenderSheetTool::MaxImageBytes )
        return true;
    CORE::CDynamicBuffer shrunk;
    UInt32 width = 0;
    UInt32 height = 0;
    if ( CAssetRenderSheetTool::ShrinkSheet( picture.png, CAssetRenderSheetTool::MaxImageBytes, shrunk, width, height ) )
    {
        picture.png.Clear( true );
        picture.png.CopyFrom( 0, shrunk.GetDataSize(), shrunk.GetConstBufferPtr() );
        picture.width = width;
        picture.height = height;
        return true;
    }

    CAssetToolContext::SSheetTarget smaller = target;
    if ( !picture.entry.GetAttributeValueOrChildValueByName( "stage" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
        smaller.stage = picture.entry.GetAttributeValueOrChildValueByName( "stage" ).AsString( smaller.stage, true );
    UInt32 size = picture.png.GetDataSize();
    while ( smaller.tile > CAssetRenderSheetTool::MinTile )
    {
        // the bytes of a picture grow with its area: aim below the bound
        const Float64 factor = sqrt( (Float64) CAssetRenderSheetTool::MaxImageBytes / (Float64) size ) * 0.9;
        UInt32 tile = (UInt32) ( smaller.tile * ( factor < 0.85 ? factor : 0.85 ) ) & ~( (UInt32) 3 );
        smaller.tile = tile > CAssetRenderSheetTool::MinTile ? tile : (UInt32) CAssetRenderSheetTool::MinTile;
        SSheetPicture again;
        if ( ASSETSTORE_STATUS_OK != RenderOne( context, cancellation, smaller, false, again, withheld, reason ) )
            return false;
        size = again.png.GetDataSize();
        if ( size <= CAssetRenderSheetTool::MaxImageBytes )
        {
            picture = again;
            return true;
        }
    }
    reason = "the sheet stays larger than 1 MiB, also with tiles of " + CORE::ToString( smaller.tile ) + " pixels";
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetRenderSheetTool::STarget::STarget( void )
    : label()
    , packId()
    , assetPath()
    , stage()
    , profile()
    , storeAssetId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRenderSheetTool::CAssetRenderSheetTool( CAssetToolContext& context, const CORE::CString& name )
    : CAssetToolBase( context, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRenderSheetTool::~CAssetRenderSheetTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRenderSheetTool::RenderTargets( CAssetToolContext& context                  ,
                                      COM::CMcpRequestContext& mcpRequest         ,
                                      const TTargetVector& targets                ,
                                      UInt32 tile                                 ,
                                      COM::CMcpToolResult& result                 ,
                                      CAssetToolContext::TContentTagVector& tags  ,
                                      CORE::CDataNode& outcomes                   ,
                                      bool& supported                             ,
                                      const CORE::CString& cookTarget             )
{GUCEF_TRACE;

    outcomes.Clear();
    outcomes.SetNodeType( GUCEF_DATATYPE_ARRAY );
    supported = true;

    // the gate first: a withheld target is never handed to the renderer
    GUCEF::vector< Int32 > allowedIndex;
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::RenderSheet;
    request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.arguments.SetAttribute( "tile", tile );
    if ( !cookTarget.IsNULLOrEmpty() )
        request.arguments.SetAttribute( "cookTarget", cookTarget );
    CORE::CDataNode* requestTargets = request.arguments.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CORE::CDataNode* outcome = outcomes.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        // what names the target for the reader: its label, else its asset path, else the id of its store asset
        outcome->SetAttribute( "label", !targets[ i ].label.IsNULLOrEmpty() ? targets[ i ].label :
                                        ( !targets[ i ].assetPath.IsNULLOrEmpty() ? targets[ i ].assetPath : targets[ i ].storeAssetId ) );
        CORE::CString reason;
        if ( !context.GetGate().IsAllowed( targets[ i ].packId, CORE::CString::Empty, targets[ i ].storeAssetId, targets[ i ].stage, reason ) )
        {
            outcome->SetAttribute( "withheld", true );
            outcome->SetAttribute( "reason", reason );
            continue;
        }
        CORE::CDataNode* target = requestTargets->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( !targets[ i ].packId.IsNULLOrEmpty() )
            target->SetAttribute( "packId", targets[ i ].packId );
        if ( !targets[ i ].assetPath.IsNULLOrEmpty() )
            target->SetAttribute( "assetPath", targets[ i ].assetPath );
        if ( !targets[ i ].stage.IsNULLOrEmpty() )
            target->SetAttribute( "stage", targets[ i ].stage );
        if ( !targets[ i ].profile.IsNULLOrEmpty() )
            target->SetAttribute( "profile", targets[ i ].profile );
        if ( !targets[ i ].storeAssetId.IsNULLOrEmpty() )
            target->SetAttribute( "storeAssetId", targets[ i ].storeAssetId );
        allowedIndex.push_back( (Int32) i );
    }
    if ( allowedIndex.empty() )
        return;

    // one capture of the quota of the minute per call that renders
    CORE::CString nextAllowed;
    if ( !context.TakeCaptureQuota( mcpRequest.GetPrincipal().subject, nextAllowed ) )
    {
        for ( size_t a=0; a<allowedIndex.size(); ++a )
        {
            CORE::CDataNode* outcome = outcomes.GetChildAtIndex( (UInt32) allowedIndex[ a ] );
            if ( GUCEF_NULL != outcome )
            {
                outcome->SetAttribute( "failed", true );
                outcome->SetAttribute( "reason", "busy: the captures of this minute are used up; the next one is allowed at " + nextAllowed );
            }
        }
        return;
    }

    CRenderCancellation cancellation( mcpRequest );
    request.machineCaller = true;      // the tools act for a machine, never for the owner
    request.observer = &cancellation;
    CAssetServiceDocument answer;
    const TAssetStoreStatus status = context.GetService().RenderSheet( request, answer );
    request.observer = GUCEF_NULL;
    if ( ASSETSTORE_STATUS_OK != status )
    {
        if ( ASSETSTORE_STATUS_UNSUPPORTED == status )
            supported = false;
        const CORE::CString reason = ( ASSETSTORE_STATUS_UNSUPPORTED == status ? CORE::CString( "unsupported: " ) :
                                       ASSETSTORE_STATUS_CANCELLED == status ? CORE::CString( "cancelled: " ) : CORE::CString( "failed: " ) ) +
            ( answer.message.IsNULLOrEmpty() ? CORE::CString( "the service cannot render" ) : answer.message );
        for ( size_t a=0; a<allowedIndex.size(); ++a )
        {
            CORE::CDataNode* outcome = outcomes.GetChildAtIndex( (UInt32) allowedIndex[ a ] );
            if ( GUCEF_NULL != outcome )
            {
                outcome->SetAttribute( "failed", true );
                outcome->SetAttribute( "reason", reason );
            }
        }
        return;
    }

    // a picture per allowed target, in their order
    const CORE::CDataNode* entries = answer.document.FindChild( "targets" );
    UInt32 sheetCount = 0;
    for ( size_t a=0; a<allowedIndex.size(); ++a )
    {
        const UInt32 index = (UInt32) allowedIndex[ a ];
        CORE::CDataNode* outcome = outcomes.GetChildAtIndex( index );
        if ( GUCEF_NULL == outcome )
            continue;
        const CORE::CDataNode* entry = GUCEF_NULL != entries ? entries->GetChildAtIndex( (UInt32) a ) : GUCEF_NULL;
        if ( GUCEF_NULL != entry )
        {
            const bool withheld = entry->GetAttributeValueOrChildValueByName( "withheld" ).AsBool( false, true );
            if ( withheld || entry->GetAttributeValueOrChildValueByName( "failed" ).AsBool( false, true ) )
            {
                outcome->SetAttribute( withheld ? "withheld" : "failed", true );
                outcome->SetAttribute( "reason", entry->GetAttributeValueOrChildValueByName( "reason" ).AsString( CORE::CString::Empty, true ) );
                continue;
            }
        }
        if ( a >= answer.images.size() || answer.images[ a ].encoded.GetDataSize() == 0 )
        {
            outcome->SetAttribute( "failed", true );
            outcome->SetAttribute( "reason", "the renderer gave no PNG for the target" );
            continue;
        }

        CAssetToolContext::SSheetTarget sheet;
        sheet.packId = targets[ index ].packId;
        sheet.assetPath = targets[ index ].assetPath;
        sheet.stage = targets[ index ].stage;
        sheet.profile = targets[ index ].profile;
        sheet.storeAssetId = targets[ index ].storeAssetId;
        sheet.cookTarget = cookTarget;
        sheet.tile = tile;

        SSheetPicture picture;
        picture.tile = tile;
        if ( GUCEF_NULL != entry )
        {
            picture.entry.Copy( *entry );
            picture.hasEntry = true;
        }
        picture.png.CopyFrom( 0, answer.images[ a ].encoded.GetDataSize(), answer.images[ a ].encoded.GetConstBufferPtr() );
        bool withheld = false;
        CORE::CString why;
        if ( !BoundPicture( context, cancellation, sheet, picture, withheld, why ) )
        {
            outcome->SetAttribute( withheld ? "withheld" : "failed", true );
            outcome->SetAttribute( "reason", why );
            continue;
        }
        sheet.tile = picture.tile;
        if ( picture.hasEntry )
            sheet.stage = picture.entry.GetAttributeValueOrChildValueByName( "stage" ).AsString( sheet.stage, true );

        CORE::CString text = outcome->GetAttributeValueOrChildValueByName( "label" ).AsString();
        if ( picture.hasEntry )
        {
            TakeMember( picture.entry, "stage", *outcome );
            TakeMember( picture.entry, "captureId", *outcome );
            TakeMember( picture.entry, "views", *outcome );
            TakeMember( picture.entry, "bounds", *outcome );
            TakeMember( picture.entry, "statistics", *outcome );
            TakeMember( picture.entry, "cached", *outcome );
            text += DescribeSheet( picture.entry, picture.tile );
        }
        outcome->SetAttribute( "tile", picture.tile );
        if ( picture.width > 0 )
        {
            outcome->SetAttribute( "scaled", true );
            outcome->SetAttribute( "width", picture.width );
            outcome->SetAttribute( "height", picture.height );
            text += " scaled down to " + CORE::ToString( picture.width ) + " x " + CORE::ToString( picture.height ) + " pixels";
        }
        const CORE::CString captureId = picture.entry.GetAttributeValueOrChildValueByName( "captureId" ).AsString( CORE::CString::Empty, true );
        if ( CAssetToolContext::IsValidSheetId( captureId ) )
        {
            context.RememberSheet( captureId, sheet );
            outcome->SetAttribute( "sheetUri", CAssetToolUris::ForSheet( captureId ) );
        }
        result.AddText( text );
        CAssetToolContext::SContentTag tag;
        tag.contentIndex = (UInt32) result.content.size();
        tag.converterPackId = sheet.packId;
        tag.storeAssetId = sheet.storeAssetId;
        tag.stage = sheet.stage;
        tags.push_back( tag );
        result.AddContent( COM::CMcpContent::Image( picture.png, "image/png" ).SetAudience( true, true ) );
        // the place of the picture among the pictures of the result: targets without one take no place
        outcome->SetAttribute( "sheet", sheetCount++ );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetRenderSheetTool::ShrinkSheet( const CORE::CDynamicBuffer& png, UInt32 maxBytes, CORE::CDynamicBuffer& shrunk, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    shrunk.Clear( true );
    width = 0;
    height = 0;
    if ( 0 == png.GetDataSize() || 0 == maxBytes )
        return false;
    try
    {
        CORE::CDynamicBufferAccess access( png );
        IMAGE::CImage image;
        IMAGE::TPixelMapPtr pixels;
        if ( !image.Load( access, "png", true, false ) || 0 == image.GetFrameCount() || !image.TryGetPixelMap( 0, 0, pixels ) || pixels.IsNULL() )
            return false;
        if ( IMAGE::PSF_PALETTE_INDICES == pixels->GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != pixels->GetPixelComponentDataType() )
        {
            IMAGE::TPixelMapPtr converted;
            if ( !pixels->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8, converted ) || converted.IsNULL() )
                return false;
            pixels = converted;
        }
        const UInt32 sourceWidth = pixels->GetWidthInPixels();
        const UInt32 sourceHeight = pixels->GetHeightInPixels();
        Float64 factor = sqrt( (Float64) maxBytes / (Float64) png.GetDataSize() ) * 0.95;
        if ( factor > 0.9 )
            factor = 0.9;
        // a few tries: how well a picture compresses changes with its size
        for ( UInt32 attempt=0; attempt<8; ++attempt, factor *= 0.8 )
        {
            const UInt32 targetWidth = (UInt32) ( sourceWidth * factor );
            const UInt32 targetHeight = (UInt32) ( sourceHeight * factor );
            if ( targetWidth < 64 || targetHeight < 64 )
                break;
            IMAGE::TPixelMapPtr scaled;
            if ( !IMAGE::CPixelMapResampler::Resample( *pixels, targetWidth, targetHeight, IMAGE::RESAMPLEFILTER_TRIANGLE, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, scaled ) ||
                 scaled.IsNULL() )
                return false;
            CORE::CString problem;
            if ( !IMAGE::CPngImageCodec::EncodePixelMap( *scaled, shrunk, problem ) )
            {
                IMAGE::TPixelMapPtr converted;
                if ( !scaled->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8, converted ) || converted.IsNULL() ||
                     !IMAGE::CPngImageCodec::EncodePixelMap( *converted, shrunk, problem ) )
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetRenderSheetTool: A scaled sheet cannot be written: " << problem );
                    return false;
                }
            }
            if ( shrunk.GetDataSize() > 0 && shrunk.GetDataSize() <= maxBytes )
            {
                width = targetWidth;
                height = targetHeight;
                return true;
            }
        }
    }
    catch ( ... )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetRenderSheetTool: A sheet could not be scaled down" );
    }
    shrunk.Clear( true );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRenderSheetTool::MayShowSheet( CAssetToolContext& context, const CAssetToolContext::TSheetTargetVector& targets, CORE::CString& reason )
{GUCEF_TRACE;

    if ( targets.empty() )
    {
        reason = "the content names no pack, so its licence cannot be checked";
        return false;
    }
    for ( size_t i=0; i<targets.size(); ++i )
    {
        if ( !context.GetGate().IsAllowed( targets[ i ].packId, CORE::CString::Empty, targets[ i ].storeAssetId, targets[ i ].stage, reason ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CAssetRenderSheetTool::ESheetRead
CAssetRenderSheetTool::ReadSheet( CAssetToolContext& context          ,
                                  COM::CMcpRequestContext& request    ,
                                  const CORE::CString& captureId      ,
                                  CORE::CDynamicBuffer& png           ,
                                  CORE::CString& reason               )
{GUCEF_TRACE;

    png.Clear( true );
    reason.Clear();
    CAssetToolContext::TSheetTargetVector targets;
    if ( !CAssetToolContext::IsValidSheetId( captureId ) || !context.GetSheetTargets( captureId, targets ) )
    {
        reason = "no sheet of this id was given out: render_sheet gives the sheetUri of a sheet";
        return SHEET_UNKNOWN;
    }
    if ( !MayShowSheet( context, targets, reason ) )
        return SHEET_WITHHELD;

    // the renderer has checks of its own (the files of the asset, other packs they belong to): every target passes them now
    CRenderCancellation cancellation( request );
    bool found = false;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        SSheetPicture picture;
        bool withheld = false;
        CORE::CString why;
        const TAssetStoreStatus status = RenderOne( context, cancellation, targets[ i ], true, picture, withheld, why );
        if ( withheld )
        {
            reason = why;
            return SHEET_WITHHELD;
        }
        if ( found || ASSETSTORE_STATUS_OK != status || captureId != picture.entry.GetAttributeValueOrChildValueByName( "captureId" ).AsString( CORE::CString::Empty, true ) )
        {
            if ( !why.IsNULLOrEmpty() )
                reason = why;
            continue;
        }
        if ( !BoundPicture( context, cancellation, targets[ i ], picture, withheld, why ) || picture.tile != targets[ i ].tile )
        {
            reason = why;
            continue;
        }
        png.CopyFrom( 0, picture.png.GetDataSize(), picture.png.GetConstBufferPtr() );
        found = true;
    }
    if ( found )
    {
        reason.Clear();
        return SHEET_READ;
    }
    if ( reason.IsNULLOrEmpty() )
        reason = "the picture of this id is not there any more: render the target again";
    return SHEET_GONE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRenderSheetTool::DescribeSheet( const CORE::CDataNode& entry, UInt32 tile )
{GUCEF_TRACE;

    CORE::CString text = " (stage " + entry.GetAttributeValueOrChildValueByName( "stage" ).AsString( CORE::CString::Empty, true ) +
                         ", tiles of " + CORE::ToString( tile ) + " pixels";
    CORE::CString::StringVector views;
    entry.GetValuesOfChildByName( "views", views );
    if ( !views.empty() )
    {
        text += ", views in reading order: ";
        for ( size_t i=0; i<views.size(); ++i )
            text += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + views[ i ];
    }
    const CORE::CDataNode* bounds = entry.FindChild( "bounds" );
    if ( GUCEF_NULL != bounds )
    {
        const CORE::CDataNode* lowest = bounds->FindChild( "min" );
        const CORE::CDataNode* highest = bounds->FindChild( "max" );
        if ( GUCEF_NULL != lowest && GUCEF_NULL != highest && lowest->GetNrOfDirectChildNodes() >= 3 && highest->GetNrOfDirectChildNodes() >= 3 )
        {
            text += "; size";
            for ( UInt32 i=0; i<3; ++i )
            {
                const Float64 size = highest->GetChildAtIndex( i )->GetValue().AsFloat64( 0.0, true ) - lowest->GetChildAtIndex( i )->GetValue().AsFloat64( 0.0, true );
                text += ( 0 == i ? CORE::CString( " " ) : CORE::CString( " x " ) ) + CORE::ToString( (Float32) size );
            }
        }
    }
    const CORE::CDataNode* statistics = entry.FindChild( "statistics" );
    if ( GUCEF_NULL != statistics )
    {
        static const char* const members[] = { "vertices", "triangles", "materials", "textures", "bones", "animations", "width", "height" };
        for ( UInt32 i=0; i<sizeof( members ) / sizeof( members[ 0 ] ); ++i )
        {
            const CORE::CString value = statistics->GetAttributeValueOrChildValueByName( members[ i ] ).AsString( CORE::CString::Empty, true );
            if ( !value.IsNULLOrEmpty() )
                text += CORE::CString( "; " ) + members[ i ] + " " + value;
        }
    }
    return text + ")";
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetRenderSheetTool::Compute( COM::CMcpRequestContext& context      ,
                                const CORE::CDataNode& arguments      ,
                                COM::CMcpToolResult& result           ,
                                COM::CMcpInputRequired& inputRequired ,
                                SCallState& state                     )
{GUCEF_TRACE;

    TTargetVector targets;
    const CORE::CDataNode* list = arguments.FindChild( "targets" );
    if ( GUCEF_NULL != list )
    {
        CORE::CDataNode::const_iterator i = list->ConstBegin();
        while ( i != list->ConstEnd() )
        {
            STarget target;
            target.packId = GetStringArgument( *(*i), "packId" );
            target.assetPath = GetStringArgument( *(*i), "assetPath" );
            target.stage = GetStringArgument( *(*i), "stage" );
            target.profile = GetStringArgument( *(*i), "profile" );
            target.storeAssetId = GetStringArgument( *(*i), "storeAssetId" );
            CORE::CString problem;
            if ( target.storeAssetId.IsNULLOrEmpty() && ( target.packId.IsNULLOrEmpty() || target.assetPath.IsNULLOrEmpty() ) )
            {
                m_context.SetError( result, "invalid-arguments", "A target needs packId and assetPath, or storeAssetId", false );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            if ( !target.assetPath.IsNULLOrEmpty() && !CAssetRootedPath::IsSafeRelativePath( target.assetPath, false, true, problem ) )
            {
                m_context.SetError( result, "path-refused", "The asset path is refused: " + problem, false );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            targets.push_back( target );
            ++i;
        }
    }
    const UInt32 tile = GetUInt32Argument( arguments, "tile", 256 );
    CORE::CDataNode outcomes;
    bool supported = true;
    const CORE::CString cookTarget = GetStringArgument( arguments, "cookTarget" ).Lowercase();
    RenderTargets( m_context, context, targets, tile, result, state.tags, outcomes, supported, cookTarget );
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "supported", supported );
    document.SetAttribute( "tile", tile );
    CORE::CDataNode* targetList = document.AddChild( outcomes );
    targetList->SetName( "targets" );
    if ( !supported )
        document.SetAttribute( "message", "unsupported: this service has no renderer for contact sheets; the targets that may be shown are listed as failed" );
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
