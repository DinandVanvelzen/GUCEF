/*
 *  AssetConverterLib: what an import of a mapping table changes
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#define ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** The preview of an import, and its result once applied. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectTableImport
{
    public:

    CPackProjectTableImport( void );

    const CORE::CString::StringVector& GetAddedItems( void ) const { return m_addedItems; }
    CORE::CString::StringVector& GetAddedItems( void ) { return m_addedItems; }

    const CORE::CString::StringVector& GetChangedItems( void ) const { return m_changedItems; }
    CORE::CString::StringVector& GetChangedItems( void ) { return m_changedItems; }

    const CORE::CString::StringVector& GetRemovedItems( void ) const { return m_removedItems; }
    CORE::CString::StringVector& GetRemovedItems( void ) { return m_removedItems; }

    /** Items that the table does not have and that stay */
    const CORE::CString::StringVector& GetMissingItems( void ) const { return m_missingItems; }
    CORE::CString::StringVector& GetMissingItems( void ) { return m_missingItems; }

    const CORE::CString::StringVector& GetUnknownColumns( void ) const { return m_unknownColumns; }
    CORE::CString::StringVector& GetUnknownColumns( void ) { return m_unknownColumns; }

    /** With the line in 'place' */
    const TPackProjectProblemVector& GetProblems( void ) const { return m_problems; }
    TPackProjectProblemVector& GetProblems( void ) { return m_problems; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString::StringVector m_addedItems;
    CORE::CString::StringVector m_changedItems;
    CORE::CString::StringVector m_removedItems;
    CORE::CString::StringVector m_missingItems;
    CORE::CString::StringVector m_unknownColumns;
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

#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H ? */
