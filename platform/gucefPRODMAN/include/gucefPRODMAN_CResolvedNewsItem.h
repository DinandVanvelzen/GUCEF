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

#ifndef GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#define GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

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
 *  A news item as the content feed hands it to the GUI: chosen for the time, the store, the product and the language, with the texts of the wanted language (or the fallback), the image path (empty when
 *  the data saving mode left it out) and the action. The action is one of the fixed set of CNewsAction: the item carries no way to run anything.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CResolvedNewsItem : public CORE::CIDataNodeSerializable
{
    public:

    CResolvedNewsItem( void );

    CResolvedNewsItem( const CResolvedNewsItem& src );

    virtual ~CResolvedNewsItem();

    CResolvedNewsItem& operator=( const CResolvedNewsItem& src );

    bool operator==( const CResolvedNewsItem& other ) const;

    bool operator!=( const CResolvedNewsItem& other ) const;

    /** The id of the news item */
    void SetId( const CORE::CString& value );

    const CORE::CString& GetId( void ) const;

    /** The title in the wanted language */
    void SetTitle( const CORE::CString& value );

    const CORE::CString& GetTitle( void ) const;

    /** The text in the wanted language */
    void SetBody( const CORE::CString& value );

    const CORE::CString& GetBody( void ) const;

    /** The image below the art mount; empty for none */
    void SetImagePath( const CORE::CString& value );

    const CORE::CString& GetImagePath( void ) const;

    /** The higher the more prominent */
    void SetPriority( UInt32 value );

    UInt32 GetPriority( void ) const;

    /** From when the item is shown */
    void SetStartUtc( UInt64 value );

    UInt64 GetStartUtc( void ) const;

    /** Until when the item is shown, 0 for no end */
    void SetEndUtc( UInt64 value );

    UInt64 GetEndUtc( void ) const;

    /** The kind of action, see CNewsAction::KindToString(); empty for none */
    void SetActionKind( const CORE::CString& value );

    const CORE::CString& GetActionKind( void ) const;

    /** The product id or the link of the action */
    void SetActionTarget( const CORE::CString& value );

    const CORE::CString& GetActionTarget( void ) const;

    /** The store the link of an "open store page" action belongs to */
    void SetActionStore( const CORE::CString& value );

    const CORE::CString& GetActionStore( void ) const;

    typedef GUCEF::vector< CResolvedNewsItem > TVector;


    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString m_title;
    CORE::CString m_body;
    CORE::CString m_imagePath;
    UInt32 m_priority;
    UInt64 m_startUtc;
    UInt64 m_endUtc;
    CORE::CString m_actionKind;
    CORE::CString m_actionTarget;
    CORE::CString m_actionStore;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H ? */
