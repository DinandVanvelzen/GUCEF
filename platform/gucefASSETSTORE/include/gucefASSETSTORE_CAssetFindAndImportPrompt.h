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

#ifndef GUCEF_ASSETSTORE_CASSETFINDANDIMPORTPROMPT_H
#define GUCEF_ASSETSTORE_CASSETFINDANDIMPORTPROMPT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#include "gucefASSETSTORE_CAssetToolPrompt.h"
#define GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H ? */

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
 *  The prompt "find-and-import": find assets for a need in the primary store, look at the candidates, look at the online
 *  libraries, stop for the choice of the person, import the choice and (in a workbench) open it.
 *
 *  Arguments: need (what is looked for, at most MaxNeedChars characters; given as data), kinds (optional, kinds of the
 *  vocabulary of the store separated by commas). The online steps name the stores that are signed in, the upload step
 *  the upload roots of the server; a step without a tool, a store or a root is left out.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetFindAndImportPrompt : public CAssetToolPrompt
{
    public:

    static const CORE::CString PromptName;          /**< "find-and-import" */
    static const UInt32 MaxNeedChars = 200;
    static const UInt32 MaxKinds = 16;

    explicit CAssetFindAndImportPrompt( CAssetToolContext& context );

    virtual ~CAssetFindAndImportPrompt() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void Describe( COM::CMcpPromptDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetRequiredTools( CORE::CString::StringVector& tools ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( const CORE::CValueList& arguments, const COffer& offer, CRecipe& recipe, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The kinds argument as a JSON list; empty without kinds */
    bool ReadKinds( const CORE::CString& text, CORE::CString& list, CORE::CString& problem ) const;

    /** The ids of the online stores that are signed in */
    void GetSignedInStores( CORE::CString& list ) const;

    /** The ids of the upload roots */
    void GetUploadRoots( CORE::CString::StringVector& ids ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETFINDANDIMPORTPROMPT_H ? */
