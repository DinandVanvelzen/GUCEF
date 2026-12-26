/*
 *  AssetConverterLib: the operations on pack projects, for scripts, tools and the workbench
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPackProjectHost;
class CPackProjectOperationRequest;
class CPackProjectOperationResult;

/*-------------------------------------------------------------------------*/

/**
 *  Carries out an operation on pack projects by name. Arguments and results are data trees with a JSON schema each
 *  (CPackProjectOperationSchemas). The workspace of the workbench, the command line, script files and tools use the same
 *  operations. A write gives a preview unless the argument "apply" is true, and is refused when "revision" is given and
 *  is not that of the project.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectOperations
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

    /** The host is not owned and outlives the object */
    explicit CPackProjectOperations( CIPackProjectHost& host );

    ~CPackProjectOperations();

    /** Checks the arguments against the input schema and carries the operation out on the calling thread */
    bool Run( const CPackProjectOperationRequest& request, CPackProjectOperationResult& result );

    /** In a fixed order */
    static void GetNames( CORE::CString::StringVector& names );

    static bool IsKnown( const CORE::CString& operation );

    static bool IsWrite( const CORE::CString& operation );

    static bool IsJob( const CORE::CString& operation );

    /** Whether a call with these arguments writes a file or changes a project; for a job false */
    static bool WritesFiles( const CORE::CString& operation, const CORE::CDataNode& arguments );

    private:

    CPackProjectOperations( const CPackProjectOperations& src );              /**< not implemented */
    CPackProjectOperations& operator=( const CPackProjectOperations& src );   /**< not implemented */

    CIPackProjectHost* m_host;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */
