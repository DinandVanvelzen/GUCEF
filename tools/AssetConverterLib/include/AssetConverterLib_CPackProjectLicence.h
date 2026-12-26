/*
 *  AssetConverterLib: the licence of the files that a pack project has in folders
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#define ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H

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

/**
 *  What the project says about the licence of the files of its folder mounts: "name" for people and "restrictions" with the
 *  flags of an asset store (gucefASSETSTORE CAssetLicence). The files of an asset store have the licence that the store knows.
 *
 *  A statement without the member "restrictions" states nothing: files of a licence that nobody stated are not passed on and
 *  not learned from. An empty list states that there are none.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectLicence
{
    public:

    static const CORE::CString MemberName;          /**< "licence", of a project and of a mount */
    static const CORE::CString NoMachineLearning;
    static const CORE::CString AttributionRequired;
    static const CORE::CString NoCommercialUse;
    static const CORE::CString NoRedistribution;
    static const CORE::CString EditorialOnly;

    CPackProjectLicence( void );

    ~CPackProjectLicence();

    /** Whether the restrictions are stated, if only that there are none */
    bool IsStated( void ) const { return m_isStated; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    const CORE::CString::StringVector& GetRestrictions( void ) const { return m_restrictions; }
    void SetRestrictions( const CORE::CString::StringVector& value ) { m_restrictions = value; m_isStated = true; }

    /** Every flag that a restriction can be */
    static void GetKnownRestrictions( CORE::CString::StringSet& flags );

    /** Whether every restriction is one that is known; the reason when one is not */
    bool IsValid( CORE::CString& reason ) const;

    /** Writes the member MemberName of the node; nothing when there is nothing in it */
    void WriteTo( CORE::CDataNode& node ) const;

    void ReadFrom( const CORE::CDataNode& node );

    private:

    CORE::CString m_name;
    CORE::CString::StringVector m_restrictions;
    bool m_isStated;
    CORE::CDataNode m_unknownMembers;   /**< written back as they were */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H ? */
