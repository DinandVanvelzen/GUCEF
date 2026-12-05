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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#define GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CIMCPPROMPT_H
#include "gucefCOM_CIMcpPrompt.h"
#define GUCEF_COM_CIMCPPROMPT_H
#endif /* GUCEF_COM_CIMCPPROMPT_H ? */

#ifndef GUCEF_COM_CMCPPROMPTREGISTRY_H
#include "gucefCOM_CMcpPromptRegistry.h"
#define GUCEF_COM_CMCPPROMPTREGISTRY_H
#endif /* GUCEF_COM_CMCPPROMPTREGISTRY_H ? */

#ifndef GUCEF_COM_CIMCPACCESSPOLICY_H
#include "gucefCOM_CIMcpAccessPolicy.h"
#define GUCEF_COM_CIMCPACCESSPOLICY_H
#endif /* GUCEF_COM_CIMCPACCESSPOLICY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM { class CMcpServer; }
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A prompt of the asset tools: a recipe that names the tools to call in order, with the arguments of each call, written
 *  for a small model that follows the text literally.
 *
 *  - A recipe names only tools the server offers the caller at the time it is got: it is built then, from the tool
 *    registry and the access policy of the server (profile, groups, exposure, availability). A step whose tool is not
 *    offered is left out. The tools the recipe cannot do without are named in the _meta of the descriptor
 *    (MetaTools); the access policies hide a prompt unless all of them are offered (AreRequiredToolsOffered()).
 *  - Every call is written on a line of its own, "Call <tool> <arguments>", the arguments a JSON object in which a text
 *    in angle brackets ("<storeAssetId of the hit>") is a value to fill in; "Call <tool> <...>" without braces takes the
 *    whole arguments from an earlier answer.
 *  - Prompt arguments are untrusted input. Arguments a prompt does not declare are refused. Identifiers are checked
 *    against the form they may have before they are written into a call; free text never enters the recipe: it is cleaned
 *    (control characters, line ends and text direction marks leave), bounded and given in a message of its own, marked as
 *    data, as a JSON object. Nothing from packs or stores enters the text.
 *
 *  Thread safe: Build() has no state of its own.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetToolPrompt : public COM::CIMcpPrompt
{
    public:

    static const CORE::CString MetaTools;           /**< "gucef/tools": the member of _meta that names the tools a recipe needs */
    static const UInt32 MaxStoreAssetIdLength = 128;

    /** The recipe as it is built */
    class GUCEF_ASSETSTORE_PUBLIC_CPP CRecipe
    {
        public:

        CRecipe( void );

        /** A line of the introduction, before the steps */
        void Introduce( const CORE::CString& line );

        /** Starts the next numbered step */
        void Step( const CORE::CString& text );

        /** A further line of the step */
        void Say( const CORE::CString& text );

        /** A call of the step; 'arguments' the text of the arguments */
        void Call( const CORE::CString& tool, const CORE::CString& arguments );

        /** A value of the data message, a JSON string */
        void AddData( const CORE::CString& name, const CORE::CString& value );

        const CORE::CString& GetText( void ) const;

        /** The JSON object of the data; empty when there is none */
        CORE::CString GetDataText( void ) const;

        private:

        CORE::CString m_text;
        CORE::CDataNode m_data;
        UInt32 m_steps;
    };

    /** The tools the server offers a caller, as the recipe sees them */
    class GUCEF_ASSETSTORE_PUBLIC_CPP COffer
    {
        public:

        COffer( COM::CMcpServer& server, const COM::CMcpPrincipal& principal );

        bool Has( const CORE::CString& tool ) const;

        private:

        COM::CMcpServer& m_server;
        const COM::CMcpPrincipal& m_principal;
        COM::CIMcpAccessPolicyPtr m_policy;
    };

    /**
     *  @param context  the context of the host: its call gate, redaction and server; it has to outlive the prompt
     */
    explicit CAssetToolPrompt( CAssetToolContext& context );

    virtual ~CAssetToolPrompt() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetDescriptor( COM::CMcpPromptDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COM::EMcpExecuteResult Get( COM::CMcpRequestContext& context          ,
                                        const CORE::CValueList& arguments         ,
                                        COM::CMcpPromptResult& result             ,
                                        COM::CMcpInputRequired& inputRequired     ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the server offers the caller every tool the prompt names as required in its _meta; true for a prompt that names none */
    static bool AreRequiredToolsOffered( const COM::CIMcpAccessPolicy& policy   ,
                                         COM::CMcpServer& server                ,
                                         const COM::CMcpPrincipal& principal    ,
                                         const COM::CMcpPromptEntry& prompt     );

    /** Whether the server has the tool and its policy lets the caller see it */
    static bool IsToolOffered( COM::CMcpServer& server, const COM::CMcpPrincipal& principal, const CORE::CString& tool );

    /** Whether the text can be an id of the store: letters, digits, '-', '_', '.' and ':', starting with a letter or digit */
    static bool IsStoreId( const CORE::CString& id );

    /**
     *  Free text of a caller made safe to be shown as data: control characters, line ends and tabs (made spaces), text
     *  direction marks and surrounding spaces leave. False when nothing is left or it has more than maxChars characters
     */
    static bool CleanText( const CORE::CString& text, UInt32 maxChars, CORE::CString& clean );

    protected:

    /** The name, title, description and arguments; _meta is added by GetDescriptor() */
    virtual void Describe( COM::CMcpPromptDescriptor& descriptor ) const = 0;

    /** The tools the recipe cannot do without */
    virtual void GetRequiredTools( CORE::CString::StringVector& tools ) const = 0;

    /**
     *  Writes the recipe. The arguments hold declared names only, and the required ones. False with the problem when a
     *  value is refused
     */
    virtual bool Build( const CORE::CValueList& arguments, const COffer& offer, CRecipe& recipe, CORE::CString& problem ) = 0;

    /** The text of an argument; empty when it is not given */
    static CORE::CString GetArgument( const CORE::CValueList& arguments, const CORE::CString& name );

    /** The store id of an argument, refused unless IsStoreId() */
    static bool ReadStoreId( const CORE::CValueList& arguments, const CORE::CString& name, CORE::CString& id, CORE::CString& problem );

    CAssetToolContext& m_context;

    private:

    CAssetToolPrompt( const CAssetToolPrompt& src );              /**< not implemented */
    CAssetToolPrompt& operator=( const CAssetToolPrompt& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H ? */
