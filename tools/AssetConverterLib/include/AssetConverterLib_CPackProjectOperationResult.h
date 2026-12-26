/*
 *  AssetConverterLib: the result of an operation on pack projects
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H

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

/** The result of an operation. 'document' fits the output schema of the operation; 'code' is a code of CPackProjectProblem or one of the constants. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectOperationResult
{
    public:

    static const CORE::CString CodeUnknownOperation;
    static const CORE::CString CodeArguments;
    static const CORE::CString CodeRefused;
    static const CORE::CString CodeNotAvailable;
    static const CORE::CString CodeCancelled;
    static const CORE::CString CodeBusy;     /**< another run uses what the operation needs */
    static const CORE::CString CodeExists;   /**< other files are where the operation writes, and it was not told to replace them */

    CPackProjectOperationResult( void );

    bool IsSuccess( void ) const { return m_success; }
    void SetIsSuccess( bool value ) { m_success = value; }

    /** Empty on success */
    const CORE::CString& GetCode( void ) const { return m_code; }
    void SetCode( const CORE::CString& value ) { m_code = value; }

    const CORE::CString& GetMessage( void ) const { return m_message; }
    void SetMessage( const CORE::CString& value ) { m_message = value; }

    const CORE::CDataNode& GetDocument( void ) const { return m_document; }
    CORE::CDataNode& GetDocument( void ) { return m_document; }
    void SetDocument( const CORE::CDataNode& value ) { m_document = value; }

    const TPackProjectProblemVector& GetProblems( void ) const { return m_problems; }
    TPackProjectProblemVector& GetProblems( void ) { return m_problems; }
    void SetProblems( const TPackProjectProblemVector& value ) { m_problems = value; }

    /** Fails with the problems and the code and text of the first error of them; 'fallbackCode' and 'fallbackMessage' when there is none */
    void SetProblems( const TPackProjectProblemVector& found, const CORE::CString& fallbackCode, const CORE::CString& fallbackMessage );

    void SetError( const CORE::CString& errorCode, const CORE::CString& errorMessage );

    /** "success", "code" and "message" of a failure, "result" with the document and "problems" of a failure without one */
    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    bool m_success;
    CORE::CString m_code;
    CORE::CString m_message;
    CORE::CDataNode m_document;
    TPackProjectProblemVector m_problems;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */
