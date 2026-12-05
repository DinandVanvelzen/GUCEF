/*
 *  AssetWorkbenchLib: the MCP prompts of the workbench: recipes that name the tools of the session in order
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPROMPT_H
#define ASSETWORKBENCHLIB_CWORKBENCHPROMPT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#include "gucefASSETSTORE_CAssetToolPrompt.h"
#define GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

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
 *  The prompts a workbench host serves beside find-and-import of the asset tools (see ASSETSTORE::CAssetToolPrompt for what
 *  a recipe holds and how its arguments are treated):
 *
 *  - check-and-fix-rig (storeAssetId): open the asset, check the rig, apply the suggested rig_edit of one finding at a
 *    time and check again, at most MaxRigEdits edits, test the pose of what was added, save, report. Profile rig;
 *  - animate-model (storeAssetId, motion): open the asset, map the rig, take a library clip that fits the motion or
 *    generate one, check it, close a loop pop, look at it, save it. The motion is given as data. Profile anim;
 *  - publish-revision: list the changes, read the history, write notes, preview, stop for the person, apply, follow the
 *    publication. Profile publish.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchPrompt : public ASSETSTORE::CAssetToolPrompt
{
    public:

    static const CORE::CString PromptCheckAndFixRig;    /**< "check-and-fix-rig" */
    static const CORE::CString PromptAnimateModel;      /**< "animate-model" */
    static const CORE::CString PromptPublishRevision;   /**< "publish-revision" */
    static const UInt32 MaxMotionChars = 100;
    static const UInt32 MaxRigEdits = 3;

    /** The names of the prompts, in the order a host registers them */
    static void GetPromptNames( CORE::CString::StringVector& names );

    CWorkbenchPrompt( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name );

    virtual ~CWorkbenchPrompt() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void Describe( COM::CMcpPromptDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetRequiredTools( CORE::CString::StringVector& tools ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( const CORE::CValueList& arguments, const COffer& offer, CRecipe& recipe, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The step that opens the asset in a mode, and how a job of it is followed */
    static void OpenAsset( const CORE::CString& storeAssetId, const CORE::CString& mode, const COffer& offer, CRecipe& recipe );

    static void BuildRig( const CORE::CString& storeAssetId, const COffer& offer, CRecipe& recipe );

    static void BuildAnimation( const CORE::CString& storeAssetId, const COffer& offer, CRecipe& recipe );

    static void BuildPublish( const COffer& offer, CRecipe& recipe );

    CWorkbenchToolRuntimePtr m_runtime;         /**< keeps the context of the base class alive */
    CORE::CString m_name;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHPROMPT_H ? */
