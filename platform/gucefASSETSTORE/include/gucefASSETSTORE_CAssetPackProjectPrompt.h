/*
 *  gucefASSETSTORE: the prompt that fills the open items of a pack project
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

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTPROMPT_H
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTPROMPT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#include "gucefASSETSTORE_CAssetToolPrompt.h"
#define GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H ? */

namespace GUCEF { namespace COM { class CMcpPromptDescriptor; } }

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

class CAssetToolContext;

/*-------------------------------------------------------------------------*/

/**
 *  The prompt "fill-pack-project": look at the open items of a pack project, look for candidates, link the chosen ones
 *  and look at the plan.
 *
 *  Arguments: project (the project as packproject_list gives it), target (optional, one variant).
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetPackProjectPrompt : public CAssetToolPrompt
{
    public:

    static const CORE::CString PromptName;

    explicit CAssetPackProjectPrompt( CAssetToolContext& context );

    virtual ~CAssetPackProjectPrompt() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void Describe( COM::CMcpPromptDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetRequiredTools( CORE::CString::StringVector& tools ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( const CORE::CValueList& arguments, const COffer& offer, CRecipe& recipe, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAssetPackProjectPrompt( const CAssetPackProjectPrompt& src );              /**< not implemented */
    CAssetPackProjectPrompt& operator=( const CAssetPackProjectPrompt& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTPROMPT_H ? */
