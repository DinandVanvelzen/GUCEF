/*
 *  AssetConverterLib: selects variants of the targets of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

/** Selects variants: "<target>/<variant>", where "*" stands for any name, several separated by a space. An empty selector selects every variant. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectVariantSelector
{
    public:

    /** The selector as it was written */
    const CORE::CString& GetText( void ) const { return m_text; }
    CORE::CString& GetText( void ) { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    explicit CPackProjectVariantSelector( const CORE::CString& selector = CORE::CString::Empty );

    bool Matches( const CORE::CString& target, const CORE::CString& variant ) const;

    /** How specific the selector is: 0 selects all, more is more specific; of two that match the more specific one applies */
    UInt32 GetSpecificity( void ) const;

    static bool IsValid( const CORE::CString& selector );

    static CORE::CString MakeVariantName( const CORE::CString& target, const CORE::CString& variant );

    static bool SplitVariantName( const CORE::CString& name, CORE::CString& target, CORE::CString& variant );

    private:

    CORE::CString m_text;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectVariantSelector > TPackProjectVariantSelectorVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */
