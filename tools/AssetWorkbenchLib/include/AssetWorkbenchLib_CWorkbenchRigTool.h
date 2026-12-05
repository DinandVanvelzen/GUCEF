/*
 *  AssetWorkbenchLib: the MCP tools of the rig of the open asset: inspect, check, edit, pose test, undo, redo, save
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHRIGTOOL_H
#define ASSETWORKBENCHLIB_CWORKBENCHRIGTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H
#include "AssetConverterLib_CRigQualityAnalyzer.h"
#define ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H
#endif /* ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#include "AssetWorkbenchLib_CRigEditHistory.h"
#define ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITHISTORY_H ? */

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
 *  The family FAMILY_RIG of CWorkbenchToolCatalogue: rig_inspect, rig_check, rig_edit, rig_pose_test, rig_undo, rig_redo and
 *  rig_save. They work on the scene of the rig edit session (CRigEditSession) of the open asset; a tool that finds none starts
 *  one in Bind mode and waits until the rig is read. rig_check and rig_pose_test analyse with ASSETCONVERTER::CRigQualityAnalyzer;
 *  the regions of rig_check get ids that rig_edit (add_chain to a region) and selection_set take for the revision they were found
 *  in. rig_edit applies its operations (CRigEditOperations) as one step of the history and then the automatic weights it asks
 *  for, one after the other, waiting for each.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchRigTool : public CWorkbenchTool
{
    public:

    CWorkbenchRigTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name );

    virtual ~CWorkbenchRigTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual EStep Run( CWorkbenchAutomation& automation          ,
                       const CORE::CDataNode& arguments          ,
                       SCall& call                               ,
                       bool lastTurn                             ,
                       COM::CMcpToolResult& result               ,
                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags ) GUCEF_VIRTUAL_OVERRIDE;

    /** The joints a pose test turns: 'joint', and with 'wholeChain' its main chain (the child with the deepest joints, down to a leaf) */
    static void GetPoseChain( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, bool wholeChain, CORE::CString::StringVector& chain );

    /** The rotation of a bind transform as angles about x, y and z in degrees (applied x first) */
    static void GetEulerDegrees( const MATH::TFloat32Matrix4D& bind, Float64* degrees );

    /** A rig_edit job that is cancelled asks no more automatic weights and stops those that run */
    virtual void CancelRun( CWorkbenchAutomation& automation, SCall& call ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes back the automatic weights of a cancelled rig_edit job that ended before the cancel was seen */
    virtual void RevertRun( CWorkbenchAutomation& automation, SCall& call ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool MakesPictures( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** rig_edit that asks automatic weights (auto_weights, add_chain with autoWeights) and is no dry run */
    virtual bool RunsAsJob( const CORE::CDataNode& arguments ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    EStep EnsureRigSession( CWorkbenchAutomation& automation, SCall& call, bool lastTurn, COM::CMcpToolResult& result, bool& ready );

    EStep RunInspect( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunCheck( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );
    EStep RunEdit( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result );
    EStep RunPoseTest( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result,
                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags );
    EStep RunHistory( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result );

    /** Builds the document operations of one operation of rig_edit; false with the reason */
    bool BuildOperation( CWorkbenchAutomation& automation, const CORE::CDataNode& operation, CORE::CDataNode& outcome,
                         CRigEditHistory::TOperationVector& operations, CORE::CDataNode& weights, CORE::CString& problem );

    void WriteFinding( const ASSETCONVERTER::CRigQualityAnalyzer::SFinding& finding, const CORE::CString& detail, UInt32 revision,
                       GUCEF::vector< CWorkbenchToolRuntime::SRegion >* regions, CORE::CDataNode& findings ) const;

    /** Whether the host offers the tool, for the suggestions that name one */
    bool IsToolOffered( const CORE::CString& name ) const;

    CWorkbenchRigTool( const CWorkbenchRigTool& src );
    CWorkbenchRigTool& operator=( const CWorkbenchRigTool& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHRIGTOOL_H ? */
