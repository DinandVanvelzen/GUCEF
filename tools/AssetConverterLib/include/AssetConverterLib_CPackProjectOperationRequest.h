/*
 *  AssetConverterLib: an operation on pack projects with what it works with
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H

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

class CIPackBuildObserver;

/*-------------------------------------------------------------------------*/

/** an operation on pack projects with what it works with */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectOperationRequest
{
    public:

    CPackProjectOperationRequest( void );

    /** A name of CPackProjectOperations */
    const CORE::CString& GetOperation( void ) const { return m_operation; }
    void SetOperation( const CORE::CString& value ) { m_operation = value; }

    const CORE::CDataNode& GetArguments( void ) const { return m_arguments; }
    CORE::CDataNode& GetArguments( void ) { return m_arguments; }
    void SetArguments( const CORE::CDataNode& value ) { m_arguments = value; }

    /** Who asks, for the history of an open project */
    const CORE::CString& GetAuthor( void ) const { return m_author; }
    void SetAuthor( const CORE::CString& value ) { m_author = value; }

    /** False refuses writes and builds */
    bool MayWrite( void ) const { return m_mayWrite; }
    void SetMayWrite( bool value ) { m_mayWrite = value; }

    /** Not owned, may be NULL */
    CIPackBuildObserver* GetObserver( void ) const { return m_observer; }
    void SetObserver( CIPackBuildObserver* value ) { m_observer = value; }

    private:

    CORE::CString m_operation;
    CORE::CDataNode m_arguments;
    CORE::CString m_author;
    bool m_mayWrite;
    CIPackBuildObserver* m_observer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H ? */
