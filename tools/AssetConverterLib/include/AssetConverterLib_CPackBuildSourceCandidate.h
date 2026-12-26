/*
 *  AssetConverterLib: a suggested source for an item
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#define ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#include "AssetConverterLib_CPackProjectLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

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

/** a suggested source for an item */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildSourceCandidate
{
    public:

    CPackBuildSourceCandidate( void );

    const CPackProjectLink& GetLink( void ) const { return m_link; }
    CPackProjectLink& GetLink( void ) { return m_link; }
    void SetLink( const CPackProjectLink& value ) { m_link = value; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    const CORE::CString& GetKind( void ) const { return m_kind; }
    void SetKind( const CORE::CString& value ) { m_kind = value; }

    /** 0 to 1 */
    Float64 GetScore( void ) const { return m_score; }
    void SetScore( Float64 value ) { m_score = value; }

    /** Untrusted text of the store */
    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CPackProjectLink m_link;
    CORE::CString m_name;
    CORE::CString m_kind;
    Float64 m_score;
    CORE::CString m_text;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildSourceCandidate > TPackBuildSourceCandidateVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H ? */
