/*
 *  AssetWorkbenchLib: an edit of the open pack project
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

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTEDIT_H
#define ASSETWORKBENCHLIB_CPACKPROJECTEDIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** an edit of the open pack project */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackProjectEdit
{
    public:

    CPackProjectEdit( void );

    /** "user", or the name of the client of a tool */
    const CORE::CString& GetAuthor( void ) const { return m_author; }
    void SetAuthor( const CORE::CString& value ) { m_author = value; }

    const CORE::CString& GetDescription( void ) const { return m_description; }
    void SetDescription( const CORE::CString& value ) { m_description = value; }

    const ASSETCONVERTER::CPackProject& GetBefore( void ) const { return m_before; }
    ASSETCONVERTER::CPackProject& GetBefore( void ) { return m_before; }
    void SetBefore( const ASSETCONVERTER::CPackProject& value ) { m_before = value; }

    const ASSETCONVERTER::CPackProject& GetAfter( void ) const { return m_after; }
    ASSETCONVERTER::CPackProject& GetAfter( void ) { return m_after; }
    void SetAfter( const ASSETCONVERTER::CPackProject& value ) { m_after = value; }

    private:

    CORE::CString m_author;
    CORE::CString m_description;
    ASSETCONVERTER::CPackProject m_before;
    ASSETCONVERTER::CPackProject m_after;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectEdit > TPackProjectEditVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKPROJECTEDIT_H ? */
