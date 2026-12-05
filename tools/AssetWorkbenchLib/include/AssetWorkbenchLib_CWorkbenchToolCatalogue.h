/*
 *  AssetWorkbenchLib: the MCP tools of the session of the workbench: names, groups, families and schemas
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPTOOLDESCRIPTOR_H
#include "gucefCOM_CMcpToolDescriptor.h"
#define GUCEF_COM_CMCPTOOLDESCRIPTOR_H
#endif /* GUCEF_COM_CMCPTOOLDESCRIPTOR_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  The tools of the session of the workbench (CWorkbenchToolSet): for every tool its name, the group that enables it ("read"
 *  always on; "session", "rig" and "anim" for the tools that change the session), its family, its effect, the description for the model
 *  and the input and output schemas (COM::CMcpSchemaBuilder: inputs refuse undeclared members and carry their bounds). The order of
 *  the table is the order of tools/list.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchToolCatalogue
{
    public:

    static const CORE::CString GroupRead;       /**< "read" */
    static const CORE::CString GroupSession;    /**< "session" */
    static const CORE::CString GroupRig;        /**< "rig" */
    static const CORE::CString GroupAnim;       /**< "anim" */
    static const CORE::CString GroupPublish;    /**< "publish": the working copies and their publication, off unless enabled */

    enum EFamily
    {
        FAMILY_SESSION = 0  ,   /**< the open asset, the mode, the selection, pictures of the view */
        FAMILY_RIG          ,   /**< the skeleton, the checks of the skin and the rig edits */
        FAMILY_ANIM         ,   /**< the rig mapping and the clips: search, preview, retarget, generate, edit, check, save */
        FAMILY_PUBLISH          /**< the working copies: list, discard, publish */
    };

    struct ASSETWORKBENCHLIB_PUBLIC_CPP SEntry
    {
        const char* name;
        const char* group;
        EFamily family;
        COM::EMcpToolEffect effect;
        bool idempotent;
        const char* title;
        const char* description;
    };

    static UInt32 GetCount( void );

    static const SEntry* GetEntry( UInt32 index );

    /** GUCEF_NULL when the name is not a tool of the workbench */
    static const SEntry* Find( const CORE::CString& name );

    /** The group of a tool; empty when the name is not a tool of the workbench */
    static CORE::CString GetGroup( const CORE::CString& name );

    static bool IsWriteTool( const CORE::CString& name );

    static bool BuildDescriptor( const CORE::CString& name, COM::CMcpToolDescriptor& descriptor );

    static CORE::CDataNode BuildInputSchema( const CORE::CString& name );

    static CORE::CDataNode BuildOutputSchema( const CORE::CString& name );

    /** The names of the views of view_capture and rig_pose_test: front, back, side, otherSide, top, threeQuarter */
    static void GetViewNames( CORE::CString::StringVector& names );

    /** The ids of the modes of mode_set and asset_open */
    static void GetModeNames( CORE::CString::StringVector& names );

    /** The overlays of view_capture and clip_preview: skeleton, boneNames, weights, wireframe, unweighted, farFromBone */
    static void GetOverlayNames( CORE::CString::StringVector& names );

    /** The checks of rig_check: those of ASSETCONVERTER::CRigQualityAnalyzer and unmapped-roles */
    static void GetRigCheckNames( CORE::CString::StringVector& names );

    private:

    CWorkbenchToolCatalogue( void );    /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */
