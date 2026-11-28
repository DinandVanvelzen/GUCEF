/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CPRODUCTCONTENTREF_H
#define GUCEF_PRODMAN_CPRODUCTCONTENTREF_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the art and news of a product are (gucefPRODMAN design section 5): the product that carries the content pack as a launcher-owned component (empty: the product itself), the path of the pack inside
 *  it, and the VFS mount the pack is mounted at once installed (the art mount the GUI loads images from).
 *
 *  The configuration form: { "packProduct": "mygame-launcher-content", "packPath": "launcher-content.json", "artMount": "art/launcher" }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductContentRef : public CORE::CIDataNodeSerializable
{
    public:

    CProductContentRef( void );

    CProductContentRef( const CProductContentRef& src );

    virtual ~CProductContentRef();

    CProductContentRef& operator=( const CProductContentRef& src );

    bool operator==( const CProductContentRef& other ) const;

    bool operator!=( const CProductContentRef& other ) const;

    /** The id of the product that carries the pack; empty for this product */
    void SetPackProduct( const CORE::CString& value );

    const CORE::CString& GetPackProduct( void ) const;

    /** The path of the pack file below the art mount */
    void SetPackPath( const CORE::CString& value );

    const CORE::CString& GetPackPath( void ) const;

    /** The VFS path the pack is mounted at */
    void SetArtMount( const CORE::CString& value );

    const CORE::CString& GetArtMount( void ) const;

    /** Whether the product names no content pack: no pack product and no art mount */
    bool IsEmpty( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_packProduct;
    CORE::CString m_packPath;
    CORE::CString m_artMount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTCONTENTREF_H ? */
