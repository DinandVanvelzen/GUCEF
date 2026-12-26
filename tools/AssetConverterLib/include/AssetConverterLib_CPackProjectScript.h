/*
 *  AssetConverterLib: runs a file with operations on pack projects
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCRIPT_H
#define ASSETCONVERTERLIB_CPACKPROJECTSCRIPT_H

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

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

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

class CPackProjectOperationRequest;
class CPackProjectOperations;

/*-------------------------------------------------------------------------*/

/**
 *  Runs the steps of a script document ("format": "gucef-pack-script"): parameters, results of earlier steps as
 *  "${id.member}", and the condition "unless". It stops at the first step that fails unless the step has
 *  "continueOnFailure".
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectScript
{
    public:

    static const CORE::CString FormatName;
    static const UInt32 FormatVersion = 1;

    CPackProjectScript( void );

    const CORE::CDataNode& GetDocument( void ) const { return m_document; }
    void SetDocument( const CORE::CDataNode& value ) { m_document = value; }

    /** An attribute per parameter, over those of the document */
    const CORE::CDataNode& GetParameters( void ) const { return m_parameters; }
    CORE::CDataNode& GetParameters( void ) { return m_parameters; }
    void SetParameters( const CORE::CDataNode& value ) { m_parameters = value; }

    bool Load( const CORE::CString& text, TPackProjectProblemVector& problems );

    /**
     *  'prototype' gives author, rights and observer; 'results' gets an array "steps" with an entry per step: "op", "id", "skipped" or
     *  the document of the result (CPackProjectOperationResult::Serialize()). False when a step failed that has no
     *  "continueOnFailure"
     */
    bool Run( CPackProjectOperations& operations, const CPackProjectOperationRequest& prototype, CORE::CDataNode& results ) const;

    /** A text that is one placeholder takes the type of its value */
    static bool Substitute( const CORE::CString& text, const CORE::CDataNode& values, CORE::CVariant& result, CORE::CString& reason );

    private:

    CORE::CDataNode m_document;
    CORE::CDataNode m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCRIPT_H ? */
