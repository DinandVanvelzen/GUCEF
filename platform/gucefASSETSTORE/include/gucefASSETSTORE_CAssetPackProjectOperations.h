/*
 *  gucefASSETSTORE: the names of the operations on pack projects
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

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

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
 *  The names of the operations on pack projects, which the tools, the service and the converter hook use, and what kind
 *  each is. They are the names of CPackProjectOperations of the converter library.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetPackProjectOperations
{
    public:

    static const CORE::CString List;
    static const CORE::CString Get;
    static const CORE::CString Create;   /**< a write */
    static const CORE::CString Edit;   /**< a write */
    static const CORE::CString Items;
    static const CORE::CString ItemsEdit;   /**< a write */
    static const CORE::CString CsvImport;   /**< a write */
    static const CORE::CString CsvExport;
    static const CORE::CString IndexImport;   /**< a write */
    static const CORE::CString References;
    static const CORE::CString SuggestSources;
    static const CORE::CString Saved;   /**< a write when it adds or removes */
    static const CORE::CString WorkflowUpdate;   /**< a write */
    static const CORE::CString KeyCreate;   /**< a write */
    static const CORE::CString ProfileList;
    static const CORE::CString ProfileGet;
    static const CORE::CString Plan;
    static const CORE::CString Flow;
    static const CORE::CString Tree;
    static const CORE::CString Build;   /**< a job */
    static const CORE::CString Verify;   /**< a job */
    static const CORE::CString Publish;   /**< a job */
    static const CORE::CString Records;
    static const CORE::CString Compare;
    static const CORE::CString Receive;             /**< "packproject_receive": the store side of a publication of a client whose project is on another machine. A job without a tool: not in GetNames() */

    /** In a fixed order */
    static void GetNames( CORE::CString::StringVector& names );

    static bool IsKnown( const CORE::CString& operation );

    static bool IsWrite( const CORE::CString& operation );

    static bool IsJob( const CORE::CString& operation );

    /** Whether a call with these arguments writes a file or changes a project; for a job false */
    static bool WritesFiles( const CORE::CString& operation, const CORE::CDataNode& arguments );

    private:

    CAssetPackProjectOperations( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */
