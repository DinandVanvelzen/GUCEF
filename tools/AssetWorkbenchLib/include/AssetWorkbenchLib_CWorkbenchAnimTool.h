/*
 *  AssetWorkbenchLib: the MCP tools of the animation of the open model: rig mapping and clips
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMTOOL_H
#define ASSETWORKBENCHLIB_CWORKBENCHANIMTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#include "AssetWorkbenchLib_CWorkbenchTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOL_H ? */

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
 *  The family FAMILY_ANIM of CWorkbenchToolCatalogue: rig_mapping_get, rig_mapping_propose, rig_mapping_set, clip_search,
 *  clip_preview, clip_retarget, clip_generate, clip_edit, clip_check and clip_save. They work through the animation part of
 *  CWorkbenchAutomation on the model that is shown: the rig mapping of its animator, the clips of its time line and of the clip
 *  library, and the draft clip being authored ("authored"), which clip_retarget and clip_generate make and clip_edit changes as
 *  one undo step per call. clip_preview pictures the model posed by a clip; what the model showed is put back afterwards.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAnimTool : public CWorkbenchTool
{
    public:

    CWorkbenchAnimTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name );

    virtual ~CWorkbenchAnimTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual EStep Run( CWorkbenchAutomation& automation          ,
                       const CORE::CDataNode& arguments          ,
                       SCall& call                               ,
                       bool lastTurn                             ,
                       COM::CMcpToolResult& result               ,
                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags ) GUCEF_VIRTUAL_OVERRIDE;

    /** The typed edits of the commands of clip_edit (undo and redo excluded); false with the reason */
    static bool ParseClipCommands( const CORE::CDataNode& commands, CWorkbenchAutomation::TClipEditVector& edits, CORE::CString& problem );

    protected:

    virtual bool Validate( const CORE::CDataNode& arguments, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakesPictures( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** clip_retarget and clip_generate */
    virtual bool RunsAsJob( const CORE::CDataNode& arguments ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    EStep RunMappingGet( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunMappingPropose( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunMappingSet( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result );
    EStep RunSearch( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunPreview( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result,
                      ASSETSTORE::CAssetToolContext::TContentTagVector& tags );
    EStep RunRetarget( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunGenerate( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunEdit( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunCheck( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunSave( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );

    /** The draft clip as "clip", with the revision and the undo state of its history */
    void AddDraft( CWorkbenchAutomation& automation, CORE::CDataNode& document ) const;

    CWorkbenchAnimTool( const CWorkbenchAnimTool& src );
    CWorkbenchAnimTool& operator=( const CWorkbenchAnimTool& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMTOOL_H ? */
