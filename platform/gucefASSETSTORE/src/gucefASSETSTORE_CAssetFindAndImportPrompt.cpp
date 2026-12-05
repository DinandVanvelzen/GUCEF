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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefASSETSTORE_CAssetFindAndImportPrompt.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetFindAndImportPrompt::PromptName = "find-and-import";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A kind or the id of a store: lower case letters, digits, '-', '_' and '.' */
bool
IsPlainWord( const CORE::CString& word )
{GUCEF_TRACE;

    const char* bytes = word.C_String();
    const UInt32 size = word.ByteSize() > 0 ? word.ByteSize() - 1 : 0;
    if ( 0 == size || size > 64 )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = bytes[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c || '.' == c ) )
            return false;
    }
    return true;
}

CORE::CString
Joined( const CORE::CString::StringVector& words )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<words.size(); ++i )
        text += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + words[ i ];
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetFindAndImportPrompt::CAssetFindAndImportPrompt( CAssetToolContext& context )
    : CAssetToolPrompt( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetFindAndImportPrompt::~CAssetFindAndImportPrompt()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetFindAndImportPrompt::Describe( COM::CMcpPromptDescriptor& descriptor ) const
{GUCEF_TRACE;

    descriptor.name = PromptName;
    descriptor.title = "Find and import an asset";
    descriptor.description = "Finds assets for a need in the store (and the signed in online libraries), stops for your choice and imports it.";
    descriptor.AddArgument( "need", "What is looked for, in plain words (at most 200 characters)", true );
    descriptor.AddArgument( "kinds", "Only these kinds, separated by commas (store_vocabulary names them), for example static-model,texture", false );
}

/*-------------------------------------------------------------------------*/

void
CAssetFindAndImportPrompt::GetRequiredTools( CORE::CString::StringVector& tools ) const
{GUCEF_TRACE;

    tools.clear();
    tools.push_back( "store_search" );
    tools.push_back( "store_asset" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetFindAndImportPrompt::ReadKinds( const CORE::CString& text, CORE::CString& list, CORE::CString& problem ) const
{GUCEF_TRACE;

    list.Clear();
    if ( text.IsNULLOrEmpty() )
        return true;
    if ( text.ByteSize() > 1024 )
    {
        problem = "the argument kinds is too long";
        return false;
    }
    // a service that is not connected cannot name its kinds: the form of the words is checked then
    CAssetVocabularyInfo vocabulary;
    bool hasVocabulary = false;
    if ( m_context.GetService().IsInProcess() || m_context.GetService().IsCatalogueAvailable() )
        hasVocabulary = ASSETSTORE_STATUS_OK == m_context.GetService().GetVocabulary( vocabulary ) && !vocabulary.kinds.empty();

    const CORE::CString::StringVector words = text.ParseElements( ',', false );
    CORE::CString::StringVector kinds;
    for ( size_t i=0; i<words.size(); ++i )
    {
        const CORE::CString word = words[ i ].Trim( true ).Trim( false );
        if ( word.IsNULLOrEmpty() )
            continue;
        bool known = IsPlainWord( word ) && !hasVocabulary;
        for ( size_t k=0; k<vocabulary.kinds.size() && !known; ++k )
            known = vocabulary.kinds[ k ] == word;
        if ( !known )
        {
            problem = "the argument kinds names no kind of the store" + ( hasVocabulary ? "; the kinds are " + Joined( vocabulary.kinds ) : CORE::CString::Empty );
            return false;
        }
        kinds.push_back( word );
    }
    if ( kinds.size() > MaxKinds )
    {
        problem = "the argument kinds names more than " + CORE::ToString( (UInt32) MaxKinds ) + " kinds";
        return false;
    }
    for ( size_t i=0; i<kinds.size(); ++i )
        list += ( 0 == i ? CORE::CString( "[\"" ) : CORE::CString( "\",\"" ) ) + kinds[ i ];
    if ( !kinds.empty() )
        list += "\"]";
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetFindAndImportPrompt::GetSignedInStores( CORE::CString& list ) const
{GUCEF_TRACE;

    list.Clear();
    CAssetStoreInfoPage stores;
    if ( ASSETSTORE_STATUS_OK != m_context.GetService().ListStores( stores ) )
        return;
    CORE::CString::StringVector ids;
    for ( size_t i=0; i<stores.entries.size() && ids.size() < 8; ++i )
        if ( stores.entries[ i ].signedIn && IsPlainWord( stores.entries[ i ].storeId ) )
            ids.push_back( stores.entries[ i ].storeId );
    list = Joined( ids );
}

/*-------------------------------------------------------------------------*/

void
CAssetFindAndImportPrompt::GetUploadRoots( CORE::CString::StringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    const TAssetToolRootVector& roots = m_context.GetSettings().roots;
    for ( size_t i=0; i<roots.size(); ++i )
        if ( CAssetToolRoot::KindUpload == roots[ i ].kind )
            ids.push_back( roots[ i ].id );
}

/*-------------------------------------------------------------------------*/

bool
CAssetFindAndImportPrompt::Build( const CORE::CValueList& arguments, const COffer& offer, CRecipe& recipe, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString need;
    if ( !CleanText( GetArgument( arguments, "need" ), MaxNeedChars, need ) )
    {
        problem = "the argument need says what is looked for, in 1 to " + CORE::ToString( (UInt32) MaxNeedChars ) + " characters";
        return false;
    }
    CORE::CString kinds;
    if ( !ReadKinds( GetArgument( arguments, "kinds" ), kinds, problem ) )
        return false;

    CORE::CString stores;
    if ( offer.Has( "online_library" ) && offer.Has( "online_item" ) )
        GetSignedInStores( stores );
    CORE::CString::StringVector uploadRoots;
    if ( offer.Has( "local_upload" ) )
        GetUploadRoots( uploadRoots );
    const bool canFollowJobs = offer.Has( "job_status" );
    const bool onlineImport = canFollowJobs && !stores.IsNULLOrEmpty() && offer.Has( "online_import" );
    const bool upload = canFollowJobs && !uploadRoots.empty();
    const bool canOpen = offer.Has( "asset_open" );

    recipe.AddData( "need", need );
    recipe.Introduce( "Find an asset for the need given in the data of this prompt and, when the person agrees, bring it into the store." );

    recipe.Step( "Search the store with one or two words of the need." );
    recipe.Call( "store_search", "{\"text\":\"<one or two words of the need>\"" + ( kinds.IsNULLOrEmpty() ? CORE::CString::Empty : ",\"kinds\":" + kinds ) + ",\"limit\":10}" );
    recipe.Say( "If total is 0, search once or twice more with other words." );

    recipe.Step( "Read the records of at most 3 of the best hits." );
    recipe.Call( "store_asset", "{\"storeAssetId\":\"<storeAssetId of the hit>\"}" );

    if ( offer.Has( "render_sheet" ) )
    {
        recipe.Step( "Look at the hits whose contentExposure is not withheld." );
        recipe.Call( "render_sheet", "{\"targets\":[{\"storeAssetId\":\"<storeAssetId of the hit>\"}]}" );
        recipe.Say( "If it answers that it is unsupported, or a target is withheld or failed, go on without that picture. Never try to get the picture another way." );
    }

    if ( !stores.IsNULLOrEmpty() )
    {
        recipe.Step( "Only if nothing in the store fits: look in the online libraries. The stores that are signed in: " + stores + "." );
        recipe.Call( "online_library", "{\"storeId\":\"<one of the stores>\",\"text\":\"<one word of the need>\"}" );
        recipe.Call( "online_item", "{\"storeId\":\"<the store>\",\"itemId\":\"<itemId of a fitting item>\"}" );
    }

    recipe.Step( "Stop here. Tell the person the candidates (name, id, licence, why each fits) and ask which one to take. Do not import anything before the person answered." );
    if ( !onlineImport && !upload )
        recipe.Say( "Importing is not available here: a person has to bring an asset into the store." );

    if ( onlineImport )
    {
        recipe.Step( "Only if the person chose an item of an online store: import it. formatId is one of the formats of online_item." );
        recipe.Call( "online_import", "{\"storeId\":\"<the store>\",\"itemId\":\"<the item>\",\"formatId\":\"<formatId of the format>\"}" );
    }
    if ( upload )
    {
        recipe.Step( "Only if the person names a file or folder of an upload folder (" + Joined( uploadRoots ) + "): upload it. path is the folder id, a colon and the name." );
        if ( offer.Has( "upload_list" ) )
        {
            recipe.Say( "If you do not know the exact name, list the folder first:" );
            recipe.Call( "upload_list", "{\"path\":\"" + uploadRoots[ 0 ] + ":\"}" );
        }
        recipe.Call( "local_upload", "{\"path\":\"" + uploadRoots[ 0 ] + ":<name of the file or folder>\",\"name\":\"<title of the new pack>\"}" );
    }
    if ( onlineImport || upload )
    {
        recipe.Step( "Wait for the import: repeat until state is completed, failed, cancelled or interrupted. If it is not completed, report the message and stop." );
        recipe.Call( "job_status", "{\"jobId\":\"<jobId of the import>\"}" );
        if ( offer.Has( "job_result" ) )
            recipe.Call( "job_result", "{\"jobId\":\"<jobId of the import>\"}" );
        recipe.Step( "Find the assets of the new pack (packId of job_status)." );
        recipe.Call( "store_search", "{\"storePackIds\":[\"<packId of job_status>\"],\"limit\":10}" );
    }

    if ( canOpen )
    {
        recipe.Step( "Open the asset the person chose." );
        recipe.Call( "asset_open", "{\"storeAssetId\":\"<storeAssetId of the chosen asset>\"}" );
        recipe.Say( "If it fails, report the storeAssetId and why instead: the person opens the asset." );
        if ( canFollowJobs )
        {
            recipe.Say( "If the answer holds a jobId whose state is not completed, repeat until it is:" );
            recipe.Call( "job_status", "{\"jobId\":\"<jobId of asset_open>\"}" );
        }
    }

    recipe.Step( "Report what you found or imported: storeAssetId, name, licence and anything that did not work." );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
