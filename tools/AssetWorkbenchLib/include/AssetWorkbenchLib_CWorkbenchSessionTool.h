/*
 *  AssetWorkbenchLib: the MCP tools of the session of the workbench: open asset, mode, selection, pictures of the view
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#include "AssetWorkbenchLib_CWorkbenchTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The family FAMILY_SESSION of CWorkbenchToolCatalogue: session_info, asset_open, mode_set, selection_get, selection_set and
 *  view_capture. asset_open asks the asset store service, local or remote, for the files and the current revision of the asset on
 *  the pool (Prepare()), then opens it over turns of the main thread (CWorkbenchStoreAssetOpen: converted first when needed, the
 *  files of a remote store fetched into the cache) and waits until it is shown. While the views change nothing counts as the
 *  open asset, so no picture is taken of one asset under the licence of another. view_capture pictures the open asset only when
 *  the content gate allows its pack.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionTool : public CWorkbenchTool
{
    public:

    /** The largest PNG a result carries */
    static const UInt32 MaxImageBytes = 1048576;

    CWorkbenchSessionTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name );

    virtual ~CWorkbenchSessionTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual EStep Run( CWorkbenchAutomation& automation          ,
                       const CORE::CDataNode& arguments          ,
                       SCall& call                               ,
                       bool lastTurn                             ,
                       COM::CMcpToolResult& result               ,
                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags ) GUCEF_VIRTUAL_OVERRIDE;

    /** The camera of a named view: yaw and pitch in degrees; false for an unknown name */
    static bool GetViewAngles( const CORE::CString& view, Float32& yaw, Float32& pitch );

    /**
     *  On the main thread: pictures of the 3D view as it is from cameras (yaw, pitch pairs in degrees), each 'size' square, put on one
     *  sheet in a grid; 'overlays' draws the line objects (the skeleton). 'views' gets one object per picture with its name, yaw
     *  and pitch. With 'framing' every camera frames the bounds that controller holds instead of the whole asset. False with the reason
     */
    static bool CaptureSheet( CWorkbenchAutomation& automation, const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& angles,
                              UInt32 size, bool overlays, IMAGE::TPixelMapPtr& sheet, CORE::CDataNode& views, CORE::CString& problem,
                              const COrbitController* framing = GUCEF_NULL );

    /** A sheet of 'count' square tiles of 'size' pixels in 'columns' columns, filled with the colour of the margins */
    static IMAGE::TPixelMapPtr MakeSheet( UInt32 count, UInt32 columns, UInt32 size );

    /** On the main thread: one picture of the 3D view as it is from a camera (yaw, pitch in degrees), 'size' square, as RGBA */
    static bool CaptureTile( CWorkbenchAutomation& automation, Float32 yaw, Float32 pitch, UInt32 size, bool overlays,
                             IMAGE::CPixelMap& tile, CORE::CString& problem, const COrbitController* framing = GUCEF_NULL );

    /** Copies a tile into its place of a sheet of MakeSheet() */
    static void PlaceTile( IMAGE::CPixelMap& sheet, UInt32 index, UInt32 columns, UInt32 size, const IMAGE::CPixelMap& tile );

    /** Adds a picture as a PNG image block tagged with the open asset; false (and an error result) when it is too large */
    bool AddPicture( const IMAGE::TPixelMapPtr& sheet, const SCall& call, COM::CMcpToolResult& result,
                     ASSETSTORE::CAssetToolContext::TContentTagVector& tags, CORE::CString& problem ) const;

    protected:

    virtual bool Validate( const CORE::CDataNode& arguments, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakesPictures( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** asset_open and mesh_reduce: loading and converting an asset may take long */
    virtual bool RunsAsJob( const CORE::CDataNode& arguments ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Prepare( const CORE::CDataNode& arguments, SCall& call, CORE::CString& code, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    /** asset_open: the conversion and the fetch it started are stopped; mesh_reduce: the reduction is */
    virtual void CancelRun( CWorkbenchAutomation& automation, SCall& call ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    EStep RunSessionInfo( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result );
    EStep RunAssetOpen( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result );
    EStep BeginAssetOpen( CWorkbenchAutomation& automation, SCall& call, COM::CMcpToolResult& result );
    void RestoreOpenAsset( CWorkbenchAutomation& automation, const SCall& call );
    EStep RunMeshReduce( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result );
    EStep RunSelection( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, bool set, COM::CMcpToolResult& result );
    EStep RunViewCapture( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result,
                          ASSETSTORE::CAssetToolContext::TContentTagVector& tags );

    /** The bounds the frame argument of view_capture names (a joint or its chain, a rig_check region, given bounds); false with the error */
    bool GetFramedBounds( CWorkbenchAutomation& automation, const CORE::CDataNode& frame, COrbitController::SVector3& minimum,
                          COrbitController::SVector3& maximum, CORE::CString& code, CORE::CString& problem );

    CWorkbenchSessionTool( const CWorkbenchSessionTool& src );
    CWorkbenchSessionTool& operator=( const CWorkbenchSessionTool& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H ? */
