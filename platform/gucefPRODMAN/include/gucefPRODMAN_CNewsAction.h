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

#ifndef GUCEF_PRODMAN_CNEWSACTION_H
#define GUCEF_PRODMAN_CNEWSACTION_H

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
 *  What a news item does when it is chosen (gucefPRODMAN design section 6.3): one of a fixed set, so a news item can never run anything. SELECT_PRODUCT shows a product, INSTALL_PRODUCT starts its install,
 *  OPEN_URL opens a web page in the system browser, OPEN_STORE_PAGE opens the page of a product in a store (the store it belongs to is named, so the store filter can judge it), OPEN_RELEASE_NOTES opens the
 *  release notes of a product. The target is a product id for the first two and a web link for the others (a product id also for the release notes of a product).
 *
 *  The configuration form: { "kind": "open-store-page", "target": "https://shop.example/app/12345", "store": "somestore" }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CNewsAction : public CORE::CIDataNodeSerializable
{
    public:

    CNewsAction( void );

    CNewsAction( const CNewsAction& src );

    virtual ~CNewsAction();

    CNewsAction& operator=( const CNewsAction& src );

    bool operator==( const CNewsAction& other ) const;

    bool operator!=( const CNewsAction& other ) const;

    /** One of "select-product", "install-product", "open-url", "open-store-page", "open-release-notes"; empty for no action */
    void SetKind( const CORE::CString& value );

    const CORE::CString& GetKind( void ) const;

    /** The product id or the web link */
    void SetTarget( const CORE::CString& value );

    const CORE::CString& GetTarget( void ) const;

    /** OPEN_STORE_PAGE: the id of the store the page belongs to */
    void SetStore( const CORE::CString& value );

    const CORE::CString& GetStore( void ) const;

    enum EActionKind
    {
        ACTION_NONE = 0         ,
        ACTION_SELECT_PRODUCT   ,
        ACTION_INSTALL_PRODUCT  ,
        ACTION_OPEN_URL         ,
        ACTION_OPEN_STORE_PAGE  ,
        ACTION_OPEN_RELEASE_NOTES
    };
    typedef enum EActionKind TActionKind;

    static const char* ActionKindToString( TActionKind kind );

    /** The kind of the text; false for text that is none of them (the empty text is ACTION_NONE) */
    static bool TryParseActionKind( const CORE::CString& text, TActionKind& kind );

    /** The kind of the action, ACTION_NONE for none or for a kind that is not known (see Validate()) */
    TActionKind GetActionKind( void ) const;

    void SetActionKind( TActionKind kind );

    /** Whether the action opens a link: the target is then a web link (or a product id for the release notes) */
    bool OpensLink( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_kind;
    CORE::CString m_target;
    CORE::CString m_store;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CNEWSACTION_H ? */
