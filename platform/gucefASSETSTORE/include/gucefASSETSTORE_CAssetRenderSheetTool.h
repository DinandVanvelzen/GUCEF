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

#ifndef GUCEF_ASSETSTORE_CASSETRENDERSHEETTOOL_H
#define GUCEF_ASSETSTORE_CASSETRENDERSHEETTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#include "gucefASSETSTORE_CAssetToolBase.h"
#define GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLBASE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  render_sheet, and the renders of compare_routes and material_map_suggest: every target passes the
 *  content gate on its own BEFORE anything is asked of the service, so nothing of a withheld pack is even rendered;
 *  the targets that may be shown go to CIAssetStoreService::RenderSheet() (the render hook of the service). A service
 *  without a renderer answers UNSUPPORTED, which the result says per target ("supported": false). The pictures that
 *  come back are PNG image content, each tagged with the pack of its target for the final filter.
 *
 *  A call that renders takes one capture of the quota per minute of its principal. The request is one of a machine
 *  caller, and a cancellation of the MCP request is passed on to the renderer.
 *
 *  A renderer may answer a document { "targets": [ ... ] } with an entry per target it was given, in their order:
 *  { withheld, reason }, { failed, reason } or { stage, captureId, views[], bounds, statistics, cached }. What it says
 *  is part of the outcome of the target, and the stage it names is the one the content gate is asked for again.
 *
 *  A picture larger than MaxImageBytes is scaled down (ShrinkSheet(), "scaled": true with its width and height). Where
 *  this process cannot decode PNG (no image codec plugin), the renderer is asked for the target again with smaller tiles.
 *  The outcome of a sheet with a captureId names its resource ("sheetUri", assettools://sheets/{captureId}), which
 *  ReadSheet() serves.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRenderSheetTool : public CAssetToolBase
{
    public:

    static const UInt32 MaxImageBytes = 1048576;
    static const UInt32 MaxTargets = 4;                 /**< of one call */
    static const UInt32 MinTile = 128;                  /**< the smallest tile a renderer is asked for */

    /** What reading a sheet again answered */
    enum ESheetRead
    {
        SHEET_READ = 0  ,
        SHEET_WITHHELD  ,       /**< the licence does not let the content be shown (now) */
        SHEET_UNKNOWN   ,       /**< no sheet of this id was given out */
        SHEET_GONE              /**< the renderer no longer has this picture: render the target again */
    };

    /** A target of a render */
    class GUCEF_ASSETSTORE_PUBLIC_CPP STarget
    {
        public:

        CORE::CString label;
        CORE::CString packId;
        CORE::CString assetPath;
        CORE::CString stage;
        CORE::CString profile;
        CORE::CString storeAssetId;

        STarget( void );
    };
    typedef GUCEF::vector< STarget > TTargetVector;

    CAssetRenderSheetTool( CAssetToolContext& context, const CORE::CString& name );

    virtual ~CAssetRenderSheetTool() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Renders the targets: 'outcomes' gets an array entry per target ({ withheld, reason } or { failed, reason } or
     *  { sheet: n, ... }), the pictures go into the result with their tags; 'supported' false when the service has no
     *  renderer. 'request' is the MCP request the render is part of: its principal and its cancellation.
     *  'cookTarget' is the cook target whose engine draws the sheets; empty: the renderer's choice for each stage
     */
    static void RenderTargets( CAssetToolContext& context                  ,
                               COM::CMcpRequestContext& request            ,
                               const TTargetVector& targets                ,
                               UInt32 tile                                 ,
                               COM::CMcpToolResult& result                 ,
                               CAssetToolContext::TContentTagVector& tags  ,
                               CORE::CDataNode& outcomes                   ,
                               bool& supported                             ,
                               const CORE::CString& cookTarget = CORE::CString::Empty );

    /**
     *  The picture of a sheet that was given out before. The content gate is asked for every target that gave the sheet, and
     *  then the renderer for its own: the renderer is asked for the picture it has ("cacheOnly") and answers it only when its
     *  licence checks pass now and the picture is still the one of the id. The picture is bounded as that of the tool is
     */
    static ESheetRead ReadSheet( CAssetToolContext& context          ,
                                 COM::CMcpRequestContext& request    ,
                                 const CORE::CString& captureId      ,
                                 CORE::CDynamicBuffer& png           ,
                                 CORE::CString& reason               );

    /** The content gate of the tools for every target of a sheet; false with the reason of the first that is withheld */
    static bool MayShowSheet( CAssetToolContext& context, const CAssetToolContext::TSheetTargetVector& targets, CORE::CString& reason );

    /**
     *  A smaller picture of a PNG larger than maxBytes, with its size in pixels. False when the PNG cannot be decoded in this
     *  process or no smaller picture fits
     */
    static bool ShrinkSheet( const CORE::CDynamicBuffer& png, UInt32 maxBytes, CORE::CDynamicBuffer& shrunk, UInt32& width, UInt32& height );

    protected:

    /** The words of the text block of a sheet, from the entry of the renderer: stage, views, size and counts */
    static CORE::CString DescribeSheet( const CORE::CDataNode& entry, UInt32 tile );

    virtual COM::EMcpExecuteResult Compute( COM::CMcpRequestContext& context      ,
                                            const CORE::CDataNode& arguments      ,
                                            COM::CMcpToolResult& result           ,
                                            COM::CMcpInputRequired& inputRequired ,
                                            SCallState& state                     ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETRENDERSHEETTOOL_H ? */
