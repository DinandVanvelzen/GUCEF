/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */


#include "gucefBEHAVETREE_CBehaveDocumentFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CBehaveDocumentFile::GetCodecForFileName( const CString& path, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    CString extension = CORE::ExtractFileExtention( path ).Lowercase();
    if ( !extension.IsNULLOrEmpty() && '.' == extension[ 0 ] )
        extension = extension.CutChars( 1, true );
    if ( extension.IsNULLOrEmpty() )
        return false;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( extension, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

CString
CBehaveDocumentFile::MakeFileName( const CString& name, const CString& kindExtension, const CString& codecName )
{GUCEF_TRACE;

    return name + kindExtension + '.' + codecName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveDocumentFile::LoadTree( const CString& path, CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetCodecForFileName( path, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveDocumentFile: no data store codec is registered for the extension of \"" << path << "\"" );
        return false;
    }
    if ( !codec->BuildDataTree( &tree, path ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveDocumentFile: cannot read the document \"" << path << "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveDocumentFile::StoreTree( const CString& path, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetCodecForFileName( path, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveDocumentFile: no data store codec is registered for the extension of \"" << path << "\"" );
        return false;
    }
    return codec->StoreDataTree( &tree, path );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CBehaveDocumentFile::FindDocument( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    if ( !tree.IsAttribute( "format" ) && 1 == tree.GetNrOfDirectChildNodes() && GUCEF_NULL != tree.GetFirstChild() )
        return *tree.GetFirstChild();
    return tree;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
